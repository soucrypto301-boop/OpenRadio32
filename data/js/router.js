/* ==========================================================
   OpenRadio32 Control Center
   router.js
   Build 0.3
========================================================== */

import { initRadioPage } from "./radio.js";
// Futuramente:
import { initWeatherPage } from "./weather.js";


import { initMarketsPage } from "./markets.js";
// import { initSystemPage } from "./system.js";
// import { initAudioPage } from "./audio.js";
import { initLightingPage } from "./lighting.js";

const CONTENT = document.getElementById("content");

/* ----------------------------------------------------------
   Load View
---------------------------------------------------------- */

export async function loadView(view) {

    try {

        const response = await fetch(`views/${view}.html`);

        if (!response.ok) {

            throw new Error(`Unable to load view: ${view}`);

        }

        CONTENT.innerHTML = await response.text();

        window.scrollTo(0, 0);

        initialiseView(view);

    }

    catch (error) {

        console.error(error);

        CONTENT.innerHTML = `
            <div class="panel">
                <h2>⚠ Error</h2>
                <p>Unable to load <strong>${view}</strong>.</p>
            </div>
        `;

    }

}

/* ----------------------------------------------------------
   Initialise View
---------------------------------------------------------- */

function initialiseView(view) {

    switch (view) {

        case "dashboard":

            initDashboardPage();

            break;

        case "radio":

            initRadioPage();

            break;

        case "weather":
              initWeatherPage();
              break;

        case "markets":

             initMarketsPage();

             break;

        // case "system":
        //     initSystemPage();
        //     break;

        // case "audio":
        //     initAudioPage();
        //     break;

        case "lighting":
              initLightingPage();
              break;

    }

}

/* ----------------------------------------------------------
   Dashboard
---------------------------------------------------------- */

function initDashboardPage() {

    document.querySelectorAll(".card[data-page]").forEach(card => {

        card.addEventListener("click", () => {

            loadView(card.dataset.page);

        });

    });

}