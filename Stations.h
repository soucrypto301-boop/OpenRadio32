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
        "https://edge.iono.fm/xice/392_medium.mp3"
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
        "Antena 1",
        "http://radiocast.rtp.pt/antena180a.mp3"
    },
    {
        "Antena 2",
        "http://radiocast.rtp.pt/antena280a.mp3"
    },
    {
        "Antena 3",
        "http://radiocast.rtp.pt/antena380a.mp3"
    },
    {
        "RDPi",
        "https://radiocast.rtp.pt/rdpint80a.mp3"
    },
    {
        "Smooth FM",
        "https://stream-icy.bauermedia.pt/smooth.aac"
    },
    {
        "RFM",
        "https://20073.live.streamtheworld.com/RFM_SC"
    },
    {
        "RFM Teste",
        "https://23603.live.streamtheworld.com/RFMAAC.aac"
    },
    {
        "Oxigénio",
        "https://centova.radios.pt/proxy/500?mp=/stream"
    },

    {
        "Radio Paradise",
        "https://stream.radioparadise.com/mp3-128"
}
};


const int stationCount =
sizeof(stations)/sizeof(stations[0]);

#endif