#ifndef STATIONS_H
#define STATIONS_H



struct Station
{
    const char *name;
    const char *url;
};

extern Station stations[];
extern const int stationCount;

#endif