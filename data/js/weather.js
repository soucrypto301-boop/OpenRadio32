
// Weather Module v2.3 Stable TEST

// ======================================================
// OpenRadio32 Control Center
// Weather Module v2.3 Stable
// ======================================================

"use strict";

// ======================================================
// Weather Settings
// ======================================================

const weatherSettings =
{
    city: "Lisboa",
    updateInterval: 30
};

// ======================================================
// Weather Data
// ======================================================

const weatherData =
{
    icon: "☀️",

    temperature: "--°C",

    condition: "--",

    city: "--",

    feelsLike: "--°C",

    humidity: "--%",

    wind: "-- km/h",

    updated: "--:--",

    forecast:
    [
        {
            day: "---",
            code: 0,
            max: 0,
            min: 0
        },
        {
            day: "---",
            code: 0,
            max: 0,
            min: 0
        },
        {
            day: "---",
            code: 0,
            max: 0,
            min: 0
        }
    ]
};

///======================================================
// Helpers
//======================================================

function setText(id, value)
{
    const element = document.getElementById(id);

    if (element)
    {
        element.textContent = value;
    }
}

//======================================================
// Current Weather
//======================================================

function renderCurrentWeather()
{
    setText("weatherIcon", weatherData.icon);

    setText("weatherTemp", weatherData.temperature);

    setText("weatherCondition", weatherData.condition);

    setText("weatherCity", weatherData.city);

    setText("weatherFeelsLike", weatherData.feelsLike);

    setText("weatherHumidity", weatherData.humidity);

    setText("weatherWind", weatherData.wind);

    setText("weatherUpdated", weatherData.updated);
}

//======================================================
// Forecast
//======================================================

function renderForecast()
{
    weatherData.forecast.forEach((day, index) =>
    {
        const item = index + 1;

        setText(`forecastDay${item}`, day.day);

        let icon = "☁️";

        switch (day.code)
        {
            case 0:
                icon = "☀️";
                break;

            case 1:
            case 2:
            case 3:
                icon = "🌤️";
                break;

            case 45:
            case 48:
                icon = "🌫️";
                break;

            case 51:
            case 53:
            case 55:
            case 61:
            case 63:
            case 65:
            case 80:
            case 81:
            case 82:
                icon = "🌧️";
                break;

            case 71:
            case 73:
            case 75:
            case 77:
            case 85:
            case 86:
                icon = "❄️";
                break;

            case 95:
            case 96:
            case 99:
                icon = "⛈️";
                break;
        }

        setText(`forecastIcon${item}`, icon);

        setText(
            `forecastTemp${item}`,
            `${day.max.toFixed(0)}° / ${day.min.toFixed(0)}°`
        );
    });
}

//======================================================
// Load Weather Settings
//======================================================

async function loadWeatherSettings()
{
    try
    {
        const response =
            await fetch("/api/weather/settings");

        if (!response.ok)
        {
            throw new Error(
                "Unable to load weather settings."
            );
        }

        const settings =
            await response.json();

        weatherSettings.city =
            settings.city;

        weatherSettings.updateInterval =
            settings.updateInterval;

        const cityInput =
            document.getElementById("weatherCityInput");

        if (cityInput)
        {
            cityInput.value =
                weatherSettings.city;
        }

        const interval =
            document.getElementById("weatherInterval");

        if (interval)
        {
            interval.value =
                weatherSettings.updateInterval;
        }

        console.log(
            "Weather settings loaded:",
            settings
        );
    }
    catch (err)
    {
        console.error(err);
    }
}

//======================================================
// Save Weather Settings
//======================================================

async function saveSettings()
{
    const cityInput =
        document.getElementById("weatherCityInput");

    const interval =
        document.getElementById("weatherInterval");

    weatherSettings.city =
        cityInput ? cityInput.value.trim() : "";

    weatherSettings.updateInterval =
        interval ? parseInt(interval.value, 10) : 30;

    try
    {
        const response =
            await fetch("/api/weather/settings",
            {
                method: "POST",

                headers:
                {
                    "Content-Type":
                        "application/x-www-form-urlencoded"
                },

                body:
                    "city=" +
                    encodeURIComponent(weatherSettings.city) +
                    "&interval=" +
                    weatherSettings.updateInterval
            });

        if (!response.ok)
        {
            throw new Error(
                "Unable to save weather settings."
            );
        }

        console.log(
            "Weather settings saved."
        );

        await loadWeatherSettings();

        await refreshWeather();
    }
    catch (err)
    {
        console.error(err);

        alert(
            "Unable to save weather settings."
        );
    }
}

//======================================================
// Load Weather
//======================================================

async function loadWeather()
{
    try
    {
        const response =
            await fetch("/api/weather");

        if (!response.ok)
        {
            throw new Error(
                "Unable to load weather."
            );
        }

        const weather =
            await response.json();

        console.log(
            "Weather API:",
            weather
        );

        weatherData.temperature =
            weather.temperature + "°C";

        weatherData.feelsLike =
            weather.feelsLike + "°C";

        weatherData.city =
            weather.city;

        weatherData.humidity =
            weather.humidity + "%";

        weatherData.wind =
            weather.wind + " km/h";

        weatherData.forecast =
            weather.forecast || [];

        weatherData.updated =
            new Date().toLocaleTimeString(
                "pt-PT",
                {
                    hour: "2-digit",
                    minute: "2-digit"
                }
            );

        switch (weather.weatherCode)
        {
            case 0:
                weatherData.icon = "☀️";
                weatherData.condition = "Céu limpo";
                break;

            case 1:
            case 2:
            case 3:
                weatherData.icon = "🌤️";
                weatherData.condition = "Parcialmente nublado";
                break;

            case 45:
            case 48:
                weatherData.icon = "🌫️";
                weatherData.condition = "Nevoeiro";
                break;

            case 51:
            case 53:
            case 55:
            case 61:
            case 63:
            case 65:
            case 80:
            case 81:
            case 82:
                weatherData.icon = "🌧️";
                weatherData.condition = "Chuva";
                break;

            case 71:
            case 73:
            case 75:
            case 77:
            case 85:
            case 86:
                weatherData.icon = "❄️";
                weatherData.condition = "Neve";
                break;

            case 95:
            case 96:
            case 99:
                weatherData.icon = "⛈️";
                weatherData.condition = "Trovoada";
                break;

            default:
                weatherData.icon = "☁️";
                weatherData.condition = "Nublado";
                break;
        }

        renderCurrentWeather();

        renderForecast();
    }
    catch (err)
    {
        console.error(err);
    }
}

//======================================================
// Refresh Weather
//======================================================

async function refreshWeather()
{
    try
    {
        const response =
            await fetch("/api/weather/update",
            {
                method: "POST"
            });

        if (!response.ok)
        {
            throw new Error(
                "Weather update failed."
            );
        }

        await loadWeather();

        console.log(
            "Weather updated."
        );
    }
    catch (err)
    {
        console.error(err);
    }
}

//======================================================
// Search City
//======================================================

function searchCity()
{
    const cityInput =
        document.getElementById("weatherCityInput");

    if (cityInput)
    {
        cityInput.focus();
        cityInput.select();
    }
}

//======================================================
// Events
//======================================================

function registerEvents()
{
    document
        .getElementById("weatherSaveBtn")
        ?.addEventListener("click", saveSettings);

    document
        .getElementById("weatherRefreshBtn")
        ?.addEventListener("click", refreshWeather);

    document
        .getElementById("weatherSearchBtn")
        ?.addEventListener("click", searchCity);

    document
        .getElementById("weatherCityInput")
        ?.addEventListener("keydown", (event) =>
        {
            if (event.key === "Enter")
            {
                saveSettings();
            }
        });
}

//======================================================
// Init
//======================================================

export async function initWeatherPage()
{
    console.log(
        "Loading Weather Module v2.3..."
    );

    registerEvents();

    await loadWeatherSettings();

    await loadWeather();

    console.log(
        "Weather Module Ready."
    );
}