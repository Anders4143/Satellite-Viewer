#include <my_libraries/omm.h>

#include <libsgp4/Util.h>

#include <cctype>
#include <cstdio>
#include <stdexcept>

using nlohmann::json;
using libsgp4::DateTime;

namespace
{

// Reads `count` decimal digits starting at `pos`.
int read_digits(const std::string& s, size_t pos, size_t count, const std::string& what)
{
    if(pos + count > s.size())
    {
        throw std::invalid_argument("OMM epoch \"" + s + "\" is too short (" + what + ")");
    }
    int value = 0;
    for(size_t i = pos; i < pos + count; i++)
    {
        if(!std::isdigit(static_cast<unsigned char>(s[i])))
        {
            throw std::invalid_argument("OMM epoch \"" + s + "\" has a bad " + what);
        }
        value = value * 10 + (s[i] - '0');
    }
    return value;
}

void expect_char(const std::string& s, size_t pos, const char* allowed)
{
    if(pos >= s.size() || std::string(allowed).find(s[pos]) == std::string::npos)
    {
        throw std::invalid_argument("OMM epoch \"" + s + "\" is not in YYYY-MM-DDTHH:MM:SS form");
    }
}

// A required OMM number, given either as a JSON number or a numeric string.
double get_number(const json& j, const char* key)
{
    if(!j.contains(key) || j.at(key).is_null())
    {
        throw std::invalid_argument(std::string("OMM record is missing ") + key);
    }
    const json& v = j.at(key);
    if(v.is_number())
    {
        return v.get<double>();
    }
    if(v.is_string())
    {
        const std::string text = v.get<std::string>();
        size_t used = 0;
        double value = 0.0;
        try
        {
            value = std::stod(text, &used);
        }
        catch(const std::exception&)
        {
            used = 0;
        }
        if(used == 0 || used != text.size())
        {
            throw std::invalid_argument(std::string("OMM ") + key + " is not a number: \"" + text + "\"");
        }
        return value;
    }
    throw std::invalid_argument(std::string("OMM ") + key + " is not a number");
}

// An optional OMM number; 0 if absent or null.
double get_optional_number(const json& j, const char* key)
{
    if(!j.contains(key) || j.at(key).is_null())
    {
        return 0.0;
    }
    return get_number(j, key);
}

std::int64_t get_catalog_number(const json& j)
{
    if(!j.contains("NORAD_CAT_ID") || j.at("NORAD_CAT_ID").is_null())
    {
        throw std::invalid_argument("OMM record is missing NORAD_CAT_ID");
    }
    const json& v = j.at("NORAD_CAT_ID");
    if(v.is_number_integer())
    {
        return v.get<std::int64_t>();
    }
    if(v.is_string())
    {
        const std::string text = v.get<std::string>();
        size_t used = 0;
        long long value = 0;
        try
        {
            value = std::stoll(text, &used);
        }
        catch(const std::exception&)
        {
            used = 0;
        }
        if(used == 0 || used != text.size() || value <= 0)
        {
            throw std::invalid_argument("OMM NORAD_CAT_ID is not a catalog number: \"" + text + "\"");
        }
        return value;
    }
    throw std::invalid_argument("OMM NORAD_CAT_ID is not a catalog number");
}

} // namespace

DateTime parse_omm_epoch(const std::string& iso)
{
    // YYYY-MM-DDTHH:MM:SS[.fraction][Z]
    const int year   = read_digits(iso, 0, 4, "year");
    expect_char(iso, 4, "-");
    const int month  = read_digits(iso, 5, 2, "month");
    expect_char(iso, 7, "-");
    const int day    = read_digits(iso, 8, 2, "day");
    expect_char(iso, 10, "T ");
    const int hour   = read_digits(iso, 11, 2, "hour");
    expect_char(iso, 13, ":");
    const int minute = read_digits(iso, 14, 2, "minute");
    expect_char(iso, 16, ":");
    const int second = read_digits(iso, 17, 2, "second");

    // Fractional seconds, rounded to the microsecond.
    size_t pos = 19;
    long long microseconds = 0;
    if(pos < iso.size() && iso[pos] == '.')
    {
        pos++;
        int digits = 0;
        while(pos < iso.size() && std::isdigit(static_cast<unsigned char>(iso[pos])))
        {
            const int digit = iso[pos] - '0';
            if(digits < 6)
            {
                microseconds = microseconds * 10 + digit;
            }
            else if(digits == 6 && digit >= 5)
            {
                microseconds++;  // round on the 7th digit
            }
            digits++;
            pos++;
        }
        if(digits == 0)
        {
            throw std::invalid_argument("OMM epoch \"" + iso + "\" has an empty fraction");
        }
        for(int i = digits; i < 6; i++)
        {
            microseconds *= 10;
        }
    }
    if(pos < iso.size() && iso[pos] == 'Z')
    {
        pos++;
    }
    if(pos != iso.size())
    {
        throw std::invalid_argument("OMM epoch \"" + iso + "\" has unexpected text at the end");
    }

    if(!DateTime::IsValidYearMonthDay(year, month, day) || hour > 23 || minute > 59 || second > 59)
    {
        throw std::invalid_argument("OMM epoch \"" + iso + "\" is not a valid date and time");
    }

    // AddMicroseconds carries into the next second/day if rounding reached 1 s.
    return DateTime(year, month, day, hour, minute, second)
        .AddMicroseconds(static_cast<double>(microseconds));
}

std::string format_omm_epoch(const DateTime& time)
{
    char buf[40];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02dT%02d:%02d:%02d.%06d",
        time.Year(), time.Month(), time.Day(),
        time.Hour(), time.Minute(), time.Second(), time.Microsecond());
    return buf;
}

libsgp4::OrbitalElements to_orbital_elements(const OmmRecord& omm)
{
    using libsgp4::Util::DegreesToRadians;
    return libsgp4::OrbitalElements(
        DegreesToRadians(omm.meanAnomaly),
        DegreesToRadians(omm.raOfAscNode),
        DegreesToRadians(omm.argOfPericenter),
        omm.eccentricity,
        DegreesToRadians(omm.inclination),
        omm.meanMotion,
        omm.bstar,
        parse_omm_epoch(omm.epoch));
}

OmmRecord omm_from_tle(const libsgp4::Tle& tle)
{
    OmmRecord omm;
    omm.objectName = tle.Name();
    // Space-Track's TLE_LINE0 starts with "0 " (the 3-line TLE convention).
    if(omm.objectName.rfind("0 ", 0) == 0)
    {
        omm.objectName = omm.objectName.substr(2);
    }
    omm.noradCatId      = tle.NoradNumber();
    omm.epoch           = format_omm_epoch(tle.Epoch());
    omm.meanMotion      = tle.MeanMotion();
    omm.eccentricity    = tle.Eccentricity();
    omm.inclination     = tle.Inclination(true);
    omm.raOfAscNode     = tle.RightAscendingNode(true);
    omm.argOfPericenter = tle.ArgumentPerigee(true);
    omm.meanAnomaly     = tle.MeanAnomaly(true);
    omm.bstar           = tle.BStar();
    omm.meanMotionDot   = tle.MeanMotionDt2();
    omm.meanMotionDdot  = tle.MeanMotionDdt6();
    return omm;
}

void to_json(json& j, const OmmRecord& omm)
{
    j = json{
        {"OBJECT_NAME",       omm.objectName},
        {"NORAD_CAT_ID",      omm.noradCatId},
        {"EPOCH",             omm.epoch},
        {"MEAN_MOTION",       omm.meanMotion},
        {"ECCENTRICITY",      omm.eccentricity},
        {"INCLINATION",       omm.inclination},
        {"RA_OF_ASC_NODE",    omm.raOfAscNode},
        {"ARG_OF_PERICENTER", omm.argOfPericenter},
        {"MEAN_ANOMALY",      omm.meanAnomaly},
        {"BSTAR",             omm.bstar},
        {"MEAN_MOTION_DOT",   omm.meanMotionDot},
        {"MEAN_MOTION_DDOT",  omm.meanMotionDdot}
    };
}

void from_json(const json& j, OmmRecord& omm)
{
    if(!j.is_object())
    {
        throw std::invalid_argument("OMM record is not a JSON object");
    }
    omm.noradCatId = get_catalog_number(j);

    if(j.contains("OBJECT_NAME") && j.at("OBJECT_NAME").is_string())
    {
        omm.objectName = j.at("OBJECT_NAME").get<std::string>();
    }
    else
    {
        omm.objectName = std::to_string(omm.noradCatId);
    }

    if(!j.contains("EPOCH") || !j.at("EPOCH").is_string())
    {
        throw std::invalid_argument("OMM record is missing EPOCH");
    }
    omm.epoch = j.at("EPOCH").get<std::string>();
    parse_omm_epoch(omm.epoch);  // reject a bad epoch now, not at first draw

    omm.meanMotion      = get_number(j, "MEAN_MOTION");
    omm.eccentricity    = get_number(j, "ECCENTRICITY");
    omm.inclination     = get_number(j, "INCLINATION");
    omm.raOfAscNode     = get_number(j, "RA_OF_ASC_NODE");
    omm.argOfPericenter = get_number(j, "ARG_OF_PERICENTER");
    omm.meanAnomaly     = get_number(j, "MEAN_ANOMALY");
    omm.bstar           = get_number(j, "BSTAR");
    omm.meanMotionDot   = get_optional_number(j, "MEAN_MOTION_DOT");
    omm.meanMotionDdot  = get_optional_number(j, "MEAN_MOTION_DDOT");
}

void to_json(json& j, const satelliteData& s)
{
    j = json{
        {"satName", s.name},
        {"omm", s.omm}
    };
}

void from_json(const json& j, satelliteData& s)
{
    if(j.contains("omm"))
    {
        s.omm = j.at("omm").get<OmmRecord>();
        s.name = (j.contains("satName") && j.at("satName").is_string())
            ? j.at("satName").get<std::string>()
            : s.omm.objectName;
    }
    else
    {
        // Saves from before OMM support store the TLE lines.
        const std::string line1 = j.at("tleLine1").get<std::string>();
        const std::string line2 = j.at("tleLine2").get<std::string>();
        const std::string name  = (j.contains("satName") && j.at("satName").is_string())
            ? j.at("satName").get<std::string>() : "";
        s.omm = omm_from_tle(libsgp4::Tle(name, line1, line2));
        s.name = s.omm.objectName;  // without the old "0 " prefix
    }
}
