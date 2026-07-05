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
        "http://directo.tsf.pt:8181/tsfdirecto.mp3"
    },

    {
        "FIP HiFi",
        "https://icecast.radiofrance.fr/fip-hifi.aac"
    },

    {
        "Oceano FM",
        "http://playerservices.streamtheworld.com/api/livestream-redirect/OCEANPACIFIC_SC"
    },
    
    {
        "LM Radio",
        "http://edge.iono.fm/xice/392_medium.aac"
    }
};


const int stationCount =
sizeof(stations)/sizeof(stations[0]);

#endif