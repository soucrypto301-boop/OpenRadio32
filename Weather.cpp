#include "Weather.h"


#include <WiFi.h>
#include <HTTPClient.h>

#include <ArduinoJson.h>

#include "WeatherIcons.h"

#include <Preferences.h>

Preferences weatherPrefs;

// -----------------------------------------------------------------
// Weather Settings
// -----------------------------------------------------------------

static float latitude  = 38.7223f;
static float longitude = -9.1393f;

static uint32_t updateIntervalMinutes = 30;

static String city = "Lisboa";

// -----------------------------------------------------------------
// Weather Data
// -----------------------------------------------------------------

static String temperature;
static String feelsLike;
static String humidity;
static String wind;
static String condition;
static int weatherCode = 0;

// -----------------------------------------------------------------
// Forecast
// -----------------------------------------------------------------

static String forecastDay[3];

static int forecastCode[3];

static float forecastMin[3];

static float forecastMax[3];

bool beginWeather()
{
    weatherPrefs.begin("weather", false);

    city = weatherPrefs.getString("city", "Lisboa");

    latitude = weatherPrefs.getFloat("lat", 38.7223f);

    longitude = weatherPrefs.getFloat("lon", -9.1393f);

    updateIntervalMinutes =
    weatherPrefs.getUInt("interval", 30);

    return true;
}

// ======================================================
// Set City
// ======================================================

bool setCity(const String& cityName)
{
    HTTPClient http;

    String encodedCity = cityName;

encodedCity.replace(" ", "%20");
encodedCity.replace("á", "%C3%A1");
encodedCity.replace("à", "%C3%A0");
encodedCity.replace("â", "%C3%A2");
encodedCity.replace("ã", "%C3%A3");

encodedCity.replace("é", "%C3%A9");
encodedCity.replace("ê", "%C3%AA");

encodedCity.replace("í", "%C3%AD");

encodedCity.replace("ó", "%C3%B3");
encodedCity.replace("ô", "%C3%B4");
encodedCity.replace("õ", "%C3%B5");

encodedCity.replace("ú", "%C3%BA");

encodedCity.replace("ç", "%C3%A7");

encodedCity.replace("Á", "%C3%81");
encodedCity.replace("À", "%C3%80");
encodedCity.replace("Â", "%C3%82");
encodedCity.replace("Ã", "%C3%83");

encodedCity.replace("É", "%C3%89");
encodedCity.replace("Ê", "%C3%8A");

encodedCity.replace("Í", "%C3%8D");

encodedCity.replace("Ó", "%C3%93");
encodedCity.replace("Ô", "%C3%94");
encodedCity.replace("Õ", "%C3%95");

encodedCity.replace("Ú", "%C3%9A");

encodedCity.replace("Ç", "%C3%87");
    
    String url =
        "https://geocoding-api.open-meteo.com/v1/search?name=" +
        encodedCity +
        "&count=1&language=en&format=json";

    Serial.println("[Weather] Searching city...");
    Serial.println(url);

    http.begin(url);

    int httpCode = http.GET();

    if (httpCode != HTTP_CODE_OK)
    {
        http.end();
        return false;
    }

    String payload = http.getString();

    http.end();

    DynamicJsonDocument doc(4096);

    if (deserializeJson(doc, payload))
    {
        return false;
    }

    if (!doc["results"][0])
    {
        return false;
    }

    city = doc["results"][0]["name"].as<String>();

    latitude = doc["results"][0]["latitude"].as<float>();

    longitude = doc["results"][0]["longitude"].as<float>();

    weatherPrefs.putString("city", city);

    weatherPrefs.putFloat("lat", latitude);

    weatherPrefs.putFloat("lon", longitude);

    Serial.println("[Weather] City updated:");
    Serial.println(city);

    return updateWeather();
}

bool updateWeather()
{
    HTTPClient http;

String url =
"https://api.open-meteo.com/v1/forecast?latitude=" +
String(latitude, 4) +
"&longitude=" +
String(longitude, 4) +
"&current=temperature_2m,apparent_temperature,relative_humidity_2m,wind_speed_10m,weather_code"
"&daily=weather_code,temperature_2m_max,temperature_2m_min"
"&forecast_days=4"
"&timezone=auto";



http.begin(url);



    int httpCode = http.GET();
    
    /*Serial.print("HTTP Code = ");
    Serial.println(httpCode);*/

    if (httpCode == HTTP_CODE_OK)
{
    String payload = http.getString();

    DynamicJsonDocument doc(1024);

    deserializeJson(doc, payload);

    temperature = String(doc["current"]["temperature_2m"].as<float>(), 1);

    feelsLike = String(
        doc["current"]["apparent_temperature"].as<float>(),
        1
);

    /*Serial.print("Temperature: ");
    Serial.println(temperature);*/

    humidity = String(doc["current"]["relative_humidity_2m"].as<int>());

    /*Serial.print("Humidity: ");
    Serial.println(humidity);*/

    wind = String(doc["current"]["wind_speed_10m"].as<float>(), 1);

    /*Serial.print("Wind: ");
    Serial.println(wind);*/

    weatherCode = doc["current"]["weather_code"].as<int>();

    // -------------------------------------------------
    // Forecast
    // -------------------------------------------------

    JsonArray maxTemps = doc["daily"]["temperature_2m_max"];
    JsonArray minTemps = doc["daily"]["temperature_2m_min"];
    JsonArray codes    = doc["daily"]["weather_code"];

    static const char* weekDays[] =
    {
    "DOM",
    "SEG",
    "TER",
    "QUA",
    "QUI",
    "SEX",
    "SÁB"
    };
    
    for (int i = 0; i < 3; i++)
    {
    forecastMax[i] = maxTemps[i + 1].as<float>();

    forecastMin[i] = minTemps[i + 1].as<float>();

    forecastCode[i] = codes[i + 1].as<int>();

    time_t now = time(nullptr);

    now += (86400 * (i + 1));

    struct tm* tmInfo = localtime(&now);

    forecastDay[i] = weekDays[tmInfo->tm_wday];
    }

    

    /*Serial.print("Weather Code: ");
    Serial.println(weatherCode);*/
}

    http.end();

    return true;
}

String getTemperature()
{
    return temperature;
}

String getFeelsLike()
{
    return feelsLike;
}

String getHumidity()
{
    return humidity;
}

String getWind()
{
    return wind;
}

String getCondition()
{
    return condition;
}

String getCity()
{
    return city;
}

int getWeatherCode()
{
    return weatherCode;
}

// -------------------------------------------------
// Forecast Getters
// -------------------------------------------------

String getForecastDay(uint8_t index)
{
    if (index >= 3)
        return "";

    return forecastDay[index];
}

int getForecastCode(uint8_t index)
{
    if (index >= 3)
        return 0;

    return forecastCode[index];
}

float getForecastMin(uint8_t index)
{
    if (index >= 3)
        return 0;

    return forecastMin[index];
}

float getForecastMax(uint8_t index)
{
    if (index >= 3)
        return 0;

    return forecastMax[index];
}

// ======================================================
// Update Interval
// ======================================================

bool setWeatherUpdateInterval(uint32_t minutes)
{
    updateIntervalMinutes = minutes;

    weatherPrefs.putUInt("interval", minutes);

    return true;
}

uint32_t getWeatherUpdateIntervalMinutes()
{
    return updateIntervalMinutes;
}

unsigned long getWeatherUpdateInterval()
{
    return (unsigned long)updateIntervalMinutes *
           60UL *
           1000UL;
}

const uint8_t* getWeatherIcon()
{
    switch (weatherCode)
    {
        // Céu limpo
        case 0:
            return icon_sunny_24x24;

        // Parcialmente nublado
        case 1:
        case 2:
        case 3:
            return icon_partly_cloudy_24x24;

        // Nevoeiro
        case 45:
        case 48:
            return icon_fog_24x24;

        // Chuva
        case 51:
        case 53:
        case 55:
        case 61:
        case 63:
        case 65:
        case 80:
        case 81:
        case 82:
            return icon_rain_24x24;

        // Neve
        case 71:
        case 73:
        case 75:
        case 77:
        case 85:
        case 86:
            return icon_snow_24x24;

        // Trovoada
        case 95:
        case 96:
        case 99:
            return icon_thunder_24x24;

        // Restantes códigos
        default:
            return icon_partly_cloudy_24x24;
    }
}