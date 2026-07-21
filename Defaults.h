#ifndef DEFAULTS_H
#define DEFAULTS_H

// =====================================================
// OpenRadio32 - Default User Settings
// Used only when Preferences are empty
// =====================================================

// ---------- Weather ----------
#define DEFAULT_CITY             "Lisbon"

// ---------- Markets ----------
#define DEFAULT_MARKET1          "bitcoin"
#define DEFAULT_MARKET2          "ethereum"
#define DEFAULT_MARKET3          "solana"

// ---------- Audio ----------
#define DEFAULT_VOLUME           12

// ---------- Visual Mode ----------
enum VisualMode
{
    VISUAL_VU = 0,
    VISUAL_VALVES = 1
};

#define DEFAULT_VISUAL_MODE      VISUAL_VALVES

// ---------- Screen Timings (seconds) ----------
#define DEFAULT_RADIO_TIME       120000UL
#define DEFAULT_WEATHER_TIME     5000UL
#define DEFAULT_MARKET_TIME      3000UL

#endif