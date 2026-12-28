// omm_check: checks the OMM code path against libsgp4's TLE code path.
//
//   cmake --build --preset <preset> --target omm_check
//   build/<preset>/omm_check <path to SGP4-VER.TLE>
//
// SGP4-VER.TLE is Vallado's set of SGP4 verification cases, shipped with
// libsgp4 (the build passes its path in, so no argument is needed). For each
// case the satellite is propagated over the case's own time range twice:
//   A. straight from the TLE, as the app used to do;
//   B. TLE -> OMM record -> JSON with every number as a string (the way
//      Space-Track sends it) -> OMM record -> OrbitalElements -> SGP4.
// Both describe the same elements, so the positions must be identical.
//
// It also checks 6-digit catalog numbers, old (TLE) scene saves, epoch
// parsing, and that bad OMM input is rejected. Exits non-zero on failure.

#include <my_libraries/omm.h>

#include <libsgp4/SGP4.h>
#include <libsgp4/Tle.h>
#include <libsgp4/TleException.h>

#include <nlohmann/json.hpp>

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using nlohmann::json;
using namespace libsgp4;

namespace
{

int failures = 0;

void check(bool ok, const std::string& what)
{
    if(!ok)
    {
        std::cout << "  FAIL: " << what << "\n";
        failures++;
    }
}

// Rewrites every OMM number as a string, as Space-Track's JSON does.
json as_space_track_strings(const json& j)
{
    json out = j;
    for(auto& item : out.items())
    {
        if(item.value().is_number())
        {
            item.value() = item.value().dump();
        }
    }
    return out;
}

// TLE -> OMM -> Space-Track-style JSON text -> OMM.
OmmRecord omm_round_trip(const Tle& tle)
{
    json j = omm_from_tle(tle);
    std::string text = as_space_track_strings(j).dump();
    return json::parse(text).get<OmmRecord>();
}

struct Propagation
{
    bool threw = false;
    std::string error;
    Eci eci{DateTime(), Vector()};
};

Propagation propagate(const SGP4& sgp4, double tsince)
{
    Propagation p;
    try
    {
        p.eci = sgp4.FindPosition(tsince);
    }
    catch(const std::exception& e)
    {
        p.threw = true;
        p.error = e.what();
    }
    return p;
}

void check_verification_cases(const std::string& path)
{
    std::ifstream file(path);
    if(!file)
    {
        std::cout << "FAIL: cannot open " << path << "\n";
        failures++;
        return;
    }

    int cases = 0, points = 0, skipped = 0;
    double max_pos_km = 0.0, max_vel_kms = 0.0;
    std::string line, line1;
    while(std::getline(file, line))
    {
        if(!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if(line.rfind("1 ", 0) == 0)
        {
            line1 = line.substr(0, Tle::LineLength());
            continue;
        }
        if(line.rfind("2 ", 0) != 0 || line1.empty() || line.size() < Tle::LineLength())
        {
            continue;
        }
        const std::string line2 = line.substr(0, Tle::LineLength());
        double start = 0.0, stop = 1440.0, step = 120.0;
        std::istringstream(line.substr(Tle::LineLength())) >> start >> stop >> step;
        if(step <= 0.0)
        {
            step = 120.0;
        }

        std::unique_ptr<Tle> tle;
        try
        {
            tle = std::make_unique<Tle>("", line1, line2);
        }
        catch(const TleException&)
        {
            skipped++;  // a deliberately malformed case; nothing to compare
            line1.clear();
            continue;
        }
        cases++;
        const std::string id = std::to_string(tle->NoradNumber());

        std::unique_ptr<SGP4> a, b;
        std::string a_err, b_err;
        try { a = std::make_unique<SGP4>(*tle); } catch(const std::exception& e) { a_err = e.what(); }
        try
        {
            OmmRecord omm = omm_round_trip(*tle);
            OrbitalElements elements = to_orbital_elements(omm);
            check(elements.Epoch() == tle->Epoch(), "case " + id + ": epoch changed in OMM round trip");
            b = std::make_unique<SGP4>(elements);
        }
        catch(const std::exception& e) { b_err = e.what(); }

        check((a == nullptr) == (b == nullptr),
            "case " + id + ": only one path failed to initialise (TLE: \"" + a_err + "\", OMM: \"" + b_err + "\")");
        if(!a || !b)
        {
            line1.clear();
            continue;
        }

        for(double t = start; ; t += step)
        {
            if(t > stop)
            {
                t = stop;
            }
            Propagation pa = propagate(*a, t);
            Propagation pb = propagate(*b, t);
            check(pa.threw == pb.threw, "case " + id + " t=" + std::to_string(t) + ": only one path threw");
            if(pa.threw || pb.threw)
            {
                break;  // e.g. the satellite decays; both paths stop here
            }
            const double dp = (pa.eci.Position() - pb.eci.Position()).Magnitude();
            const double dv = (pa.eci.Velocity() - pb.eci.Velocity()).Magnitude();
            max_pos_km = std::max(max_pos_km, dp);
            max_vel_kms = std::max(max_vel_kms, dv);
            points++;
            if(t >= stop)
            {
                break;
            }
        }
        line1.clear();
    }

    std::cout << "Verification cases: " << cases << " compared, " << skipped << " malformed skipped, "
              << points << " positions\n";
    std::cout << "  largest position difference: " << max_pos_km << " km\n";
    std::cout << "  largest velocity difference: " << max_vel_kms << " km/s\n";
    check(cases > 20, "expected the verification file to hold more than 20 cases");
    check(max_pos_km == 0.0 && max_vel_kms == 0.0, "TLE and OMM paths gave different results");
}

// ISS, 2008 (the example in the libsgp4 README / CelesTrak docs).
const char* kIssLine1 = "1 25544U 98067A   08264.51782528 -.00002182  00000-0 -11606-4 0  2927";
const char* kIssLine2 = "2 25544  51.6416 247.4627 0006703 130.5360 325.0288 15.72125391563537";

void check_six_digit_catalog_number()
{
    std::cout << "6-digit catalog number\n";
    Tle tle("ISS (ZARYA)", kIssLine1, kIssLine2);
    json j = as_space_track_strings(json(omm_from_tle(tle)));
    j["NORAD_CAT_ID"] = "100000";
    j["OBJECT_NAME"] = "NEW SAT";
    OmmRecord omm = j.get<OmmRecord>();
    check(omm.noradCatId == 100000, "NORAD_CAT_ID 100000 was not read as 100000");

    j["NORAD_CAT_ID"] = 270000000;  // 9 digits, as a JSON number
    check(j.get<OmmRecord>().noradCatId == 270000000, "9-digit NORAD_CAT_ID was not read");

    SGP4 a(tle);
    SGP4 b(to_orbital_elements(omm));
    const double dp = (a.FindPosition(90.0).Position() - b.FindPosition(90.0).Position()).Magnitude();
    check(dp == 0.0, "6-digit record propagated differently");
}

void check_old_save_format()
{
    std::cout << "Old (TLE) scene save\n";
    json old_save = {{"satName", "0 ISS (ZARYA)"}, {"tleLine1", kIssLine1}, {"tleLine2", kIssLine2}};
    satelliteData s = old_save.get<satelliteData>();
    check(s.name == "ISS (ZARYA)", "old save name should drop the \"0 \" prefix, got \"" + s.name + "\"");
    check(s.omm.noradCatId == 25544, "old save NORAD ID");

    // A save written now must read back the same.
    json new_save = s;
    check(new_save.contains("omm") && !new_save.contains("tleLine1"), "new saves should hold OMM, not TLE lines");
    satelliteData back = json::parse(new_save.dump()).get<satelliteData>();
    SGP4 a(Tle("", kIssLine1, kIssLine2));
    SGP4 b(to_orbital_elements(back.omm));
    const double dp = (a.FindPosition(600.0).Position() - b.FindPosition(600.0).Position()).Magnitude();
    check(dp == 0.0, "save round trip changed the orbit");
}

void check_epoch_parsing()
{
    std::cout << "Epoch parsing\n";
    auto same = [](const DateTime& t, int y, int mo, int d, int h, int mi, int s, int us) {
        return t.Year() == y && t.Month() == mo && t.Day() == d && t.Hour() == h &&
               t.Minute() == mi && t.Second() == s && t.Microsecond() == us;
    };
    check(same(parse_omm_epoch("2026-12-28T12:34:56.123456"), 2026, 12, 28, 12, 34, 56, 123456), "plain epoch");
    check(same(parse_omm_epoch("2026-12-28T12:34:56Z"), 2026, 12, 28, 12, 34, 56, 0), "epoch with Z, no fraction");
    check(same(parse_omm_epoch("2026-12-28T12:34:56.5"), 2026, 12, 28, 12, 34, 56, 500000), "short fraction");
    check(same(parse_omm_epoch("2026-12-28T12:34:56.1234565"), 2026, 12, 28, 12, 34, 56, 123457), "7th digit rounds up");
    check(same(parse_omm_epoch("2026-12-31T23:59:59.9999996"), 2027, 1, 1, 0, 0, 0, 0), "rounding carries into next year");
    check(format_omm_epoch(parse_omm_epoch("2024-02-29T00:00:01.000001")) == "2024-02-29T00:00:01.000001", "format round trip");

    for(const char* bad : {"", "2026-12-28", "2026/12/28T00:00:00", "2026-13-01T00:00:00",
                           "2026-02-30T00:00:00", "2026-12-28T24:00:00", "2026-12-28T00:00:00.", "2026-12-28T00:00:00+01:00"})
    {
        bool threw = false;
        try { parse_omm_epoch(bad); } catch(const std::invalid_argument&) { threw = true; }
        check(threw, std::string("bad epoch accepted: \"") + bad + "\"");
    }
}

void check_bad_records()
{
    std::cout << "Bad OMM records\n";
    Tle tle("ISS (ZARYA)", kIssLine1, kIssLine2);
    const json good = as_space_track_strings(json(omm_from_tle(tle)));

    auto rejected = [&](json j, const std::string& what) {
        bool threw = false;
        try { j.get<OmmRecord>(); } catch(const std::invalid_argument&) { threw = true; }
        check(threw, "accepted a record with " + what);
    };
    json j = good; j.erase("MEAN_MOTION");   rejected(j, "no MEAN_MOTION");
    j = good; j["ECCENTRICITY"] = "abc";     rejected(j, "a non-numeric ECCENTRICITY");
    j = good; j["INCLINATION"] = "51.6x";    rejected(j, "trailing junk in INCLINATION");
    j = good; j["NORAD_CAT_ID"] = "-5";      rejected(j, "a negative NORAD_CAT_ID");
    j = good; j["EPOCH"] = "yesterday";      rejected(j, "a bad EPOCH");
    j = good; j.erase("NORAD_CAT_ID");       rejected(j, "no NORAD_CAT_ID");
    rejected(json::array(), "an array instead of an object");

    // Optional fields may be missing or null.
    j = good; j.erase("MEAN_MOTION_DOT"); j["MEAN_MOTION_DDOT"] = nullptr;
    bool ok = true;
    try { j.get<OmmRecord>(); } catch(const std::exception&) { ok = false; }
    check(ok, "a record without MEAN_MOTION_DOT/DDOT should be accepted");
}

} // namespace

int main(int argc, char** argv)
{
#ifdef SGP4_VER_TLE
    std::string path = SGP4_VER_TLE;
#else
    std::string path;
#endif
    if(argc > 1)
    {
        path = argv[1];
    }
    if(path.empty())
    {
        std::cout << "usage: omm_check <path to SGP4-VER.TLE>\n";
        return 2;
    }

    check_verification_cases(path);
    check_six_digit_catalog_number();
    check_old_save_format();
    check_epoch_parsing();
    check_bad_records();

    if(failures == 0)
    {
        std::cout << "All OMM checks passed.\n";
        return 0;
    }
    std::cout << failures << " check(s) failed.\n";
    return 1;
}
