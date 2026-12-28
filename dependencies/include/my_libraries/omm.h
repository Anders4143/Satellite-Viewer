#pragma once

// OMM (Orbit Mean-Elements Message) support.
//
// A satellite's SGP4 mean elements, in the CCSDS OMM form that Space-Track's
// and CelesTrak's "gp" queries return. OMM carries the same elements as a TLE,
// but has no fixed-width fields, so it can hold catalog numbers above 99999
// (TLEs cannot) and keeps full precision.
//
// This file has no OpenGL dependency, so command-line tools can use it.

#include <libsgp4/DateTime.h>
#include <libsgp4/OrbitalElements.h>
#include <libsgp4/Tle.h>

#include <nlohmann/json.hpp>

#include <cstdint>
#include <string>

struct OmmRecord
{
    std::string objectName;         // OBJECT_NAME, e.g. "ISS (ZARYA)"
    std::int64_t noradCatId = 0;    // NORAD_CAT_ID; may have 6 or more digits
    std::string epoch;              // EPOCH, UTC, e.g. "2026-12-28T12:00:00.000000"
    double meanMotion = 0.0;        // MEAN_MOTION, revolutions per day
    double eccentricity = 0.0;      // ECCENTRICITY
    double inclination = 0.0;       // INCLINATION, degrees
    double raOfAscNode = 0.0;       // RA_OF_ASC_NODE, degrees
    double argOfPericenter = 0.0;   // ARG_OF_PERICENTER, degrees
    double meanAnomaly = 0.0;       // MEAN_ANOMALY, degrees
    double bstar = 0.0;             // BSTAR, 1 / earth radii
    double meanMotionDot = 0.0;     // MEAN_MOTION_DOT (kept for display; SGP4 doesn't use it)
    double meanMotionDdot = 0.0;    // MEAN_MOTION_DDOT (kept for display; SGP4 doesn't use it)
};

// Parses an OMM epoch such as "2026-12-28T12:34:56.123456" (an optional
// trailing "Z" is accepted) to the microsecond. Throws std::invalid_argument.
libsgp4::DateTime parse_omm_epoch(const std::string& iso);

// Formats a DateTime as an OMM epoch: "YYYY-MM-DDTHH:MM:SS.ffffff".
std::string format_omm_epoch(const libsgp4::DateTime& time);

// Converts to the elements libsgp4's SGP4 propagator takes.
libsgp4::OrbitalElements to_orbital_elements(const OmmRecord& omm);

// Converts a TLE to an OMM record holding the same elements. Used to read
// scene saves written before OMM support.
OmmRecord omm_from_tle(const libsgp4::Tle& tle);

// JSON uses the OMM keyword names. Reading accepts numbers either as JSON
// numbers (CelesTrak) or as numeric strings (Space-Track), and throws
// std::invalid_argument naming the field if a required one is missing or bad.
void to_json(nlohmann::json& j, const OmmRecord& omm);
void from_json(const nlohmann::json& j, OmmRecord& omm);

// One satellite in a scene save file.
struct satelliteData
{
    std::string name;
    OmmRecord omm;
};

// Saves are written as {"satName", "omm"}. Older saves that hold
// {"satName", "tleLine1", "tleLine2"} are still read, by converting the TLE.
void to_json(nlohmann::json& j, const satelliteData& s);
void from_json(const nlohmann::json& j, satelliteData& s);
