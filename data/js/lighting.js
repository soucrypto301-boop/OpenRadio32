/* ==========================================================
   OpenRadio32 Control Center
   Lighting Module
   Version 2.0
========================================================== */

"use strict";

/* ==========================================================
   DOM
========================================================== */

let lightingStatus;

let lightingMode;

let brightness;

let brightnessValue;

let dynamicCard;

let dynamicTitle;

let dynamicLabel;

let dynamicSlider;

let dynamicValue;

let dynamicMin;

let dynamicMax;

let saveButton;

let testButton;

let lastUpdate;

/* ==========================================================
   Runtime Data
========================================================== */

let lightingSettings =
{
    mode: 0,

    brightness: 75,

    speed: 50
};

/* ==========================================================
   Initialization
========================================================== */

export async function initLightingPage()
{
    console.log("Lighting initialized");

    lightingStatus =
        document.getElementById("lightingStatus");

    lightingMode =
        document.getElementById("lightingMode");

    brightness =
        document.getElementById("brightness");

    brightnessValue =
        document.getElementById("brightnessValue");

    dynamicCard =
        document.getElementById("dynamicLightingCard");

    dynamicTitle =
        document.getElementById("dynamicTitle");

    dynamicLabel =
        document.getElementById("dynamicLabel");

    dynamicSlider =
        document.getElementById("dynamicSlider");

    dynamicValue =
        document.getElementById("dynamicValue");

    dynamicMin =
        document.getElementById("dynamicMin");

    dynamicMax =
        document.getElementById("dynamicMax");

    saveButton =
        document.getElementById("saveLighting");

    testButton =
        document.getElementById("testLighting");

    lastUpdate =
        document.getElementById("lightingLastUpdate");

    initControls();

    await loadSettings();
}

/* ==========================================================
   Controls
========================================================== */

function initControls()
{
    lightingMode.addEventListener(
        "change",
        () =>
        {
            lightingSettings.mode =
                Number(lightingMode.value);

            updateMode();
        }
    );

    brightness.addEventListener(
        "input",
        () =>
        {
            lightingSettings.brightness =
                Number(brightness.value);

            brightnessValue.textContent =
                brightness.value + "%";
        }
    );

    dynamicSlider.addEventListener(
        "input",
        () =>
        {
            lightingSettings.speed =
                Number(dynamicSlider.value);

            dynamicValue.textContent =
                dynamicSlider.value + "%";
        }
    );

    saveButton.addEventListener(
        "click",
        async () =>
        {
            console.log("SAVE CLICK");

            await saveSettings();
        }
    );

    testButton.addEventListener(
        "click",
        () =>
        {
            console.log("TEST CLICK");
        }
    );
}

/* ==========================================================
   Update Mode
========================================================== */

function updateMode()
{
    switch (lightingSettings.mode)
    {
        case 0:

            dynamicCard.style.display = "none";

            break;

        case 1:

            dynamicCard.style.display = "block";

            dynamicTitle.textContent =
                "🌬 Valve Breathing";

            dynamicLabel.textContent =
                "Breathing Speed";

            dynamicMin.textContent =
                "Slow";

            dynamicMax.textContent =
                "Fast";

            break;

        case 2:

            dynamicCard.style.display = "block";

            dynamicTitle.textContent =
                "📊 VU Meter";

            dynamicLabel.textContent =
                "VU Sensitivity";

            dynamicMin.textContent =
                "Low";

            dynamicMax.textContent =
                "High";

            break;
    }

    lightingMode.value =
        lightingSettings.mode;

    brightness.value =
        lightingSettings.brightness;

    brightnessValue.textContent =
        lightingSettings.brightness + "%";

    dynamicSlider.value =
        lightingSettings.speed;

    dynamicValue.textContent =
        lightingSettings.speed + "%";
}

/* ==========================================================
   Load Settings
========================================================== */

async function loadSettings()
{
    try
    {
        const response =
            await fetch("/api/settings/lighting");

        if (!response.ok)
            throw new Error("Unable to load settings");

        lightingSettings =
            await response.json();

        console.log("Lighting Settings");

        console.table(lightingSettings);

        updateMode();

        if (lightingStatus)
        {
            lightingStatus.textContent =
                "READY";

            lightingStatus.classList.remove(
                "badge-danger"
            );

            lightingStatus.classList.add(
                "badge-success"
            );
        }

        if (lastUpdate)
        {
            lastUpdate.textContent =
                new Date().toLocaleTimeString();
        }
    }
    catch(error)
    {
        console.error(error);

        if (lightingStatus)
        {
            lightingStatus.textContent =
                "OFFLINE";

            lightingStatus.classList.remove(
                "badge-success"
            );

            lightingStatus.classList.add(
                "badge-danger"
            );
        }
    }
}

/* ==========================================================
   Save Settings
========================================================== */

async function saveSettings()
{
    console.log("Saving Lighting Settings");

    console.table(lightingSettings);

    try
    {
        const response =
            await fetch(
                "/api/settings/lighting",
                {
                    method: "POST",

                    headers:
                    {
                        "Content-Type":
                            "application/x-www-form-urlencoded"
                    },

                    body:
                        new URLSearchParams(
                        {
                            mode:
                                lightingSettings.mode,

                            brightness:
                                lightingSettings.brightness,

                            speed:
                                lightingSettings.speed
                        })
                });

        if (!response.ok)
            throw new Error("Save failed");

        const result =
            await response.text();

        console.log(result);

        if (lastUpdate)
        {
            lastUpdate.textContent =
                new Date().toLocaleTimeString();
        }

        if (lightingStatus)
        {
            lightingStatus.textContent =
                "READY";

            lightingStatus.classList.remove(
                "badge-danger"
            );

            lightingStatus.classList.add(
                "badge-success"
            );
        }
    }
    catch(error)
    {
        console.error(error);

        if (lightingStatus)
        {
            lightingStatus.textContent =
                "OFFLINE";

            lightingStatus.classList.remove(
                "badge-success"
            );

            lightingStatus.classList.add(
                "badge-danger"
            );
        }
    }
}

/* ==========================================================
   Helpers
========================================================== */

function getLightingSettings()
{
    return lightingSettings;
}
