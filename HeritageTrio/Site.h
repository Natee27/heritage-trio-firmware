#pragma once
// This sketch runs without Wi-Fi. To enable the optional sunset timer,
// enter approximate city coordinates, set your POSIX time-zone rule,
// change USE_SUNSET to true and rebuild. West and south are negative.
// The default values below do not enable a timer. Do not share an edited copy.
constexpr bool USE_SUNSET = false;
constexpr double LATITUDE = 0.0;
constexpr double LONGITUDE = 0.0;
constexpr char TZ_RULE[] = "UTC0";
static_assert(!USE_SUNSET || (LATITUDE > -89 && LATITUDE < 89 &&
              LONGITUDE >= -180 && LONGITUDE <= 180), "Check city coordinates");
