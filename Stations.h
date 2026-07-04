#ifndef STATIONS_H
#define STATIONS_H

struct Station
{
    const char *name;
    const char *url;
};

Station stations[] =
{
    {
        "TSF",
        "https://tsfdirecto.tsf.pt/tsfdirecto.mp3"
    },

    {
        "FIP HiFi",
        "https://icecast.radiofrance.fr/fip-hifi.aac"
    },

    {
        "OC.PACIFICO",
        "http://playerservices.streamtheworld.com/api/livestream-redirect/OCEANPACIFIC_SC"
    }
};


const int stationCount =
sizeof(stations)/sizeof(stations[0]);

#endif