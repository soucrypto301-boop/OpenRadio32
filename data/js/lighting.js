/* ==========================================================
   OpenRadio32 Control Center
   lighting.js
   Build 0.3
   ========================================================== */

export async function initLightingPage()
{
    initialiseControls();

    await loadSettings();

    console.log("Lighting initialized");
}


/* ----------------------------------------------------------
   State
   ---------------------------------------------------------- */

const lightingSettings =
{
    mode: 0,
    brightness: 75,
    speed: 50,
    ledBar: false
};


/* ----------------------------------------------------------
   Initialise
   ---------------------------------------------------------- */

function initialiseControls()
{
    const profileStatus =
        document.getElementById("profileStatus");

    const profileBreathing =
        document.getElementById("profileBreathing");

    const profileVU =
        document.getElementById("profileVU");

    const ledBarToggle =
        document.getElementById("ledBarToggle");

    const brightness =
        document.getElementById("brightness");

    const brightnessValue =
        document.getElementById("brightnessValue");

    const dynamicTitle =
        document.getElementById("dynamicTitle");

    const dynamicLabel =
        document.getElementById("dynamicLabel");

    const dynamicMin =
        document.getElementById("dynamicMin");

    const dynamicMax =
        document.getElementById("dynamicMax");

    const dynamicSlider =
        document.getElementById("dynamicSlider");

    const dynamicValue =
        document.getElementById("dynamicValue");

    const dynamicLightingCard =
        document.getElementById("dynamicLightingCard");


    /* ------------------------------------------------------
       Safety check
       ------------------------------------------------------ */

    if (
        !profileStatus ||
        !profileBreathing ||
        !profileVU ||
        !ledBarToggle ||
        !brightness ||
        !brightnessValue ||
        !dynamicTitle ||
        !dynamicLabel ||
        !dynamicMin ||
        !dynamicMax ||
        !dynamicSlider ||
        !dynamicValue ||
        !dynamicLightingCard
    )
    {
        console.error(
            "Lighting: required HTML elements not found."
        );

        return;
    }


    /* ------------------------------------------------------
       Profile buttons
       ------------------------------------------------------ */

    profileStatus.addEventListener(
        "click",
        () =>
        {
            selectProfile(1);
        }
    );


    profileBreathing.addEventListener(
        "click",
        () =>
        {
            selectProfile(2);
        }
    );


    profileVU.addEventListener(
        "click",
        () =>
        {
            selectProfile(3);
        }
    );


    /* ------------------------------------------------------
       LED Bar
       ------------------------------------------------------ */

    ledBarToggle.addEventListener(
        "click",
        () =>
        {
            lightingSettings.ledBar =
                !lightingSettings.ledBar;

            updateLedBarButton(
                ledBarToggle
            );
        }
    );

    /* ------------------------------------------------------
   Save
   ------------------------------------------------------ */

const saveLighting =
    document.getElementById("saveLighting");


if (saveLighting)
{
    saveLighting.addEventListener(
        "click",
        async () =>
        {
            await saveSettings();
        }
    );
}


/* ------------------------------------------------------
   Test
   ------------------------------------------------------ */

const testLighting =
    document.getElementById("testLighting");


if (testLighting)
{
    testLighting.addEventListener(
        "click",
        () =>
        {
            console.log(
                "Lighting Test"
            );

            console.table(
                lightingSettings
            );
        }
    );
}


    /* ------------------------------------------------------
       Brightness
       ------------------------------------------------------ */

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


    /* ------------------------------------------------------
       Dynamic Slider
       ------------------------------------------------------ */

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


    /* ------------------------------------------------------
       Initial display
       ------------------------------------------------------ */

    brightnessValue.textContent =
        brightness.value + "%";

    dynamicValue.textContent =
        dynamicSlider.value + "%";


    updateProfileButtons();

    updateDynamicCard(
        dynamicTitle,
        dynamicLabel,
        dynamicMin,
        dynamicMax,
        dynamicLightingCard
    );

    updateLedBarButton(
        ledBarToggle
    );
}


/* ----------------------------------------------------------
   Select Profile
   ---------------------------------------------------------- */

function selectProfile(profile)
{
    /*
       Clicking the active profile again
       turns Lighting OFF.
    */

    if (lightingSettings.mode === profile)
    {
        lightingSettings.mode = 0;
    }
    else
    {
        lightingSettings.mode = profile;
    }


    updateProfileButtons();

    updateDynamicCardById();
}


/* ----------------------------------------------------------
   Update Profile Buttons
   ---------------------------------------------------------- */

function updateProfileButtons()
{
    const profileStatus =
        document.getElementById("profileStatus");

    const profileBreathing =
        document.getElementById("profileBreathing");

    const profileVU =
        document.getElementById("profileVU");


    if (!profileStatus ||
        !profileBreathing ||
        !profileVU)
    {
        return;
    }


    profileStatus.classList.toggle(
        "active",
        lightingSettings.mode === 1
    );

    profileBreathing.classList.toggle(
        "active",
        lightingSettings.mode === 2
    );

    profileVU.classList.toggle(
        "active",
        lightingSettings.mode === 3
    );


    profileStatus.setAttribute(
        "aria-pressed",
        lightingSettings.mode === 1
    );

    profileBreathing.setAttribute(
        "aria-pressed",
        lightingSettings.mode === 2
    );

    profileVU.setAttribute(
        "aria-pressed",
        lightingSettings.mode === 3
    );

    const profileIndicator =
    document.getElementById(
        "lightingProfileStatus"
    );


if (profileIndicator)
{
    switch (lightingSettings.mode)
    {
        case 0:

            profileIndicator.textContent =
                "● Lighting OFF";

            profileIndicator.classList.remove(
                "active"
            );

            profileIndicator.classList.add(
                "off"
            );

            break;


        case 1:

            profileIndicator.textContent =
                "● Radio Status";

            profileIndicator.classList.add(
                "active"
            );

            profileIndicator.classList.remove(
                "off"
            );

            break;


        case 2:

            profileIndicator.textContent =
                "● Valve Breathing";

            profileIndicator.classList.add(
                "active"
            );

            profileIndicator.classList.remove(
                "off"
            );

            break;


        case 3:

            profileIndicator.textContent =
                "● VU Meter";

            profileIndicator.classList.add(
                "active"
            );

            profileIndicator.classList.remove(
                "off"
            );

            break;
    }
}
}


/* ----------------------------------------------------------
   Update Dynamic Card
   ---------------------------------------------------------- */

function updateDynamicCardById()
{
    const dynamicTitle =
        document.getElementById("dynamicTitle");

    const dynamicLabel =
        document.getElementById("dynamicLabel");

    const dynamicMin =
        document.getElementById("dynamicMin");

    const dynamicMax =
        document.getElementById("dynamicMax");

    const dynamicLightingCard =
        document.getElementById("dynamicLightingCard");


    if (
        !dynamicTitle ||
        !dynamicLabel ||
        !dynamicMin ||
        !dynamicMax ||
        !dynamicLightingCard
    )
    {
        return;
    }


    updateDynamicCard(
        dynamicTitle,
        dynamicLabel,
        dynamicMin,
        dynamicMax,
        dynamicLightingCard
    );
}


function updateDynamicCard(
    title,
    label,
    min,
    max,
    card
)
{
    switch (lightingSettings.mode)
    {
        case 0:

            card.style.display = "none";

            break;


        case 1:

            card.style.display = "none";

            break;


        case 2:

            card.style.display = "block";

            title.textContent =
                "🌬 Valve Breathing";

            label.textContent =
                "Breathing Speed";

            min.textContent =
                "Slow";

            max.textContent =
                "Fast";

            break;


        case 3:

            card.style.display = "block";

            title.textContent =
                "📊 VU Meter";

            label.textContent =
                "VU Sensitivity";

            min.textContent =
                "Low";

            max.textContent =
                "High";

            break;
    }
}


/* ----------------------------------------------------------
   LED Bar Button
   ---------------------------------------------------------- */

function updateLedBarButton(button)
{
    if (!button)
    {
        return;
    }


    button.classList.toggle(
        "active",
        lightingSettings.ledBar
    );


    button.setAttribute(
        "aria-pressed",
        lightingSettings.ledBar
    );


    button.textContent =
        lightingSettings.ledBar
            ? "LED Bar ON"
            : "LED Bar OFF";
}



/* ----------------------------------------------------------
   Save Settings
   ---------------------------------------------------------- */

async function saveSettings()
{
    console.log(
        "Saving Lighting Settings"
    );

    console.table(
        lightingSettings
    );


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
                                    lightingSettings.speed,

                                ledBar:
                                    lightingSettings.ledBar
                                        ? 1
                                        : 0
                            }
                        )
                }
            );


        if (!response.ok)
        {
            throw new Error(
                "Save failed"
            );
        }


        const result =
            await response.text();


        console.log(
            "Lighting saved:",
            result
        );


        updateLastUpdate();


        const status =
            document.getElementById(
                "lightingStatus"
            );


        if (status)
        {
            status.textContent =
                "SAVED";
        }
    }
    catch (error)
    {
        console.error(
            "Lighting save error:",
            error
        );


        const status =
            document.getElementById(
                "lightingStatus"
            );


        if (status)
        {
            status.textContent =
                "ERROR";
        }
    }
}


/* ----------------------------------------------------------
   Load Settings
   ---------------------------------------------------------- */

async function loadSettings()
{
    try
    {
        const response =
            await fetch(
                "/api/settings/lighting"
            );


        if (!response.ok)
        {
            throw new Error(
                "Unable to load lighting settings"
            );
        }


        const settings =
            await response.json();


        console.log(
            "Lighting Settings"
        );

        console.table(
            settings
        );


        lightingSettings.mode =
            Number(settings.mode ?? 0);


        lightingSettings.brightness =
            Number(
                settings.brightness ?? 75
            );


        lightingSettings.speed =
            Number(
                settings.speed ?? 50
            );


        lightingSettings.ledBar =
            Boolean(
                Number(
                    settings.ledBar ?? 0
                )
            );


        const brightness =
            document.getElementById(
                "brightness"
            );

        const brightnessValue =
            document.getElementById(
                "brightnessValue"
            );

        const dynamicSlider =
            document.getElementById(
                "dynamicSlider"
            );

        const dynamicValue =
            document.getElementById(
                "dynamicValue"
            );


        if (brightness)
        {
            brightness.value =
                lightingSettings.brightness;
        }


        if (brightnessValue)
        {
            brightnessValue.textContent =
                lightingSettings.brightness + "%";
        }


        if (dynamicSlider)
        {
            dynamicSlider.value =
                lightingSettings.speed;
        }


        if (dynamicValue)
        {
            dynamicValue.textContent =
                lightingSettings.speed + "%";
        }


        updateProfileButtons();

        updateDynamicCardById();

        updateLedBarButton(
            document.getElementById(
                "ledBarToggle"
            )
        );


        updateLastUpdate();


        const status =
            document.getElementById(
                "lightingStatus"
            );


        if (status)
        {
            status.textContent =
                "READY";
        }
    }
    catch (error)
    {
        console.error(
            "Lighting load error:",
            error
        );


        const status =
            document.getElementById(
                "lightingStatus"
            );


        if (status)
        {
            status.textContent =
                "ERROR";
        }
    }
}


/* ----------------------------------------------------------
   Last Update
   ---------------------------------------------------------- */

function updateLastUpdate()
{
    const element =
        document.getElementById(
            "lightingLastUpdate"
        );


    if (!element)
    {
        return;
    }


    const now =
        new Date();


    element.textContent =
        now.toLocaleTimeString(
            "pt-PT",
            {
                hour: "2-digit",
                minute: "2-digit",
                second: "2-digit"
            }
        );
}