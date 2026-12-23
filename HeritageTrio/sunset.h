#pragma once
#include <math.h>
// Approximate NOAA sunset at the optional location in Site.h.
// UTC offset in minutes, including daylight savings, for that evening.
inline int sunsetMinute(int day0, int year, int offsetMin) {
  const double lat=LATITUDE*M_PI/180.0, lon=LONGITUDE;
  const bool leap=year%4==0 && (year%100!=0 || year%400==0);
  const double g=2*M_PI*(day0+0.25)/(leap?366:365);
  const double eq=229.18*(.000075+.001868*cos(g)-.032077*sin(g)-.014615*cos(2*g)-.040849*sin(2*g));
  const double dec=.006918-.399912*cos(g)+.070257*sin(g)-.006758*cos(2*g)+.000907*sin(2*g)-.002697*cos(3*g)+.00148*sin(3*g);
  const double ha=acos(cos(90.833*M_PI/180)/(cos(lat)*cos(dec))-tan(lat)*tan(dec))*180/M_PI;
  if(!isfinite(ha))return -1;
  return ((int)lround(720-4*(lon-ha)-eq+offsetMin)+1440)%1440;
}
inline bool inEvening(int now,int sunset,int end) {
  if(end<720) return now>=sunset || now<end;
  return now>=sunset && now<end;
}
