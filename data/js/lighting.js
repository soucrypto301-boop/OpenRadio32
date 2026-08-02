/* ==========================================================
   OpenRadio32 Control Center
   lighting.js
   Build 0.3
========================================================== */

export function initLightingPage() {

        initialiseControls();

}

/* ----------------------------------------------------------
   Initialise
---------------------------------------------------------- */

function initialiseControls() {

    const mode = document.getElementById("lightingMode");

    const brightness = document.getElementById("brightness");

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

    const lightingControls =
    document.getElementById("lightingControls");    

    /* ---------- Brightness ---------- */

    brightness.addEventListener("input", () => {

        brightnessValue.textContent =
            brightness.value + "%";

    });

    // Valor inicial
    brightnessValue.textContent =
        brightness.value + "%";

    /* ---------- Dynamic Slider ---------- */

    dynamicSlider.addEventListener("input", () => {

        dynamicValue.textContent =
            dynamicSlider.value + "%";

    });

    // Valor inicial
    dynamicValue.textContent =
        dynamicSlider.value + "%";

    /* ---------- Mode ---------- */

    mode.addEventListener("change", () => {

        updateMode(

            mode.value,

            dynamicTitle,

            dynamicLabel,

            dynamicMin,

            dynamicMax,
            
            lightingControls

            
);

    });

    // Estado inicial
    updateMode(

    mode.value,

    dynamicTitle,

    dynamicLabel,

    dynamicMin,

    dynamicMax,

    lightingControls

    

   
);

}

/* ----------------------------------------------------------
   Update Mode
---------------------------------------------------------- */

function updateMode(

    mode,

    title,

    label,

    min,

    max,

    controls
    
){

    switch(mode){

        case "off":

            title.textContent = "⚫ Lighting OFF";

            label.textContent = "Lighting Disabled";

            min.textContent = "";

            max.textContent = "";

            controls.style.display = "none";
            
            break;

        case "breathing":

            title.textContent = "🌬 Valve Breathing";

            label.textContent = "Breathing Speed";

            min.textContent = "Slow";

            max.textContent = "Fast";

            controls.style.display = "contents";

            break;

        case "vu":

            title.textContent = "📊 VU Meter";

            label.textContent = "VU Sensitivity";

            min.textContent = "Low";

            max.textContent = "High";

            controls.style.display = "contents";

            break;

    }

}

/* ----------------------------------------------------------
   Buttons
---------------------------------------------------------- */

document
    .getElementById("saveLighting")
    ?.addEventListener("click", () => {

        console.log("Lighting settings saved.");

    });

document
    .getElementById("testLighting")
    ?.addEventListener("click", () => {

        console.log("Lighting test.");

    });