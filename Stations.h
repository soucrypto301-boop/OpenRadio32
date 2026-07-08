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
        "http://stream.zeno.fm/5crw3unwdf8uv"
    },
    {
        "Comercial",
        "https://stream-icy.bauermedia.pt/comercial.aac"
    },
{
        "Linn Jazz",
        "http://radio.linn.co.uk:8000/autodj"
    },
    {
        "Groove Salad",
        "https://ice2.somafm.com/groovesalad-128-mp3"
    },

    {
    "Radio Paradise",
    "https://stream.radioparadise.com/mp3-128"
}
};


const int stationCount =
sizeof(stations)/sizeof(stations[0]);

#endif