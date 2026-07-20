#include "Weather.h"

#include <WiFi.h>
#include <HTTPClient.h>

#include <ArduinoJson.h>

#include "WeatherIcons.h"

constexpr float WEATHER_LAT = 38.7223;
constexpr float WEATHER_LON = -9.1393;
constexpr char WEATHER_CITY[] = "Lisboa";

// -----------------------------------------------------------------
// Dados da meteorologia
// -----------------------------------------------------------------

static String city = WEATHER_CITY;
static String temperature;
static String humidity;
static String wind;
static String condition;
static int weatherCode = 0;

bool beginWeather()
{
    return true;
}

bool updateWeather()
{
    HTTPClient http;

    String url =
    "https://api.open-meteo.com/v1/forecast?latitude=" +
    String(WEATHER_LAT, 4) +
    "&longitude=" +
    String(WEATHER_LON, 4) +
    "&current=temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code";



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

    /*Serial.print("Temperature: ");
    Serial.println(temperature);*/

    humidity = String(doc["current"]["relative_humidity_2m"].as<int>());

    /*Serial.print("Humidity: ");
    Serial.println(humidity);*/

    wind = String(doc["current"]["wind_speed_10m"].as<float>(), 1);

    /*Serial.print("Wind: ");
    Serial.println(wind);*/

    weatherCode = doc["current"]["weather_code"].as<int>();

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

const uint8_t* getWeatherIcon()
{
    switch (weatherCode)
    {
        // Céu limpo
        case 0:
            return icon_sunny_24x24;

        // Parcialmente nublado / nublado
        case 1:
        case 2:
        case 3:
            return icon_partly_cloudy_24x24;

        // Nevoeiro
        case 45:
        case 48:
            return icon_fog_24x24;

        // Trovoada
        case 95:
        case 96:
        case 99:
            return icon_thunder_24x24;

        default:

            // Chuva
            if ((weatherCode >= 51 && weatherCode <= 67) ||
                (weatherCode >= 80 && weatherCode <= 82))
            {
                return icon_rain_24x24;
            }

            // Neve
            if ((weatherCode >= 71 && weatherCode <= 77) ||
                (weatherCode >= 85 && weatherCode <= 86))
            {
                return icon_snow_24x24;
            }

            // Fallback
            return icon_partly_cloudy_24x24;
    }
}