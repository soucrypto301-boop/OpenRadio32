#ifndef STATIONS_H
#define STATIONS_H

struct Station
{
    const char *name;
    const char *url;
};

#define MAX_STATIONS 50

extern Station stations[MAX_STATIONS];
extern int stationCount;

#endif