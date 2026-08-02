/* ==========================================================
   OpenRadio32 Control Center
   app.js
   Build 0.3
========================================================== */

import { loadView } from "./router.js";

/* ----------------------------------------------------------
   Clock
---------------------------------------------------------- */

function updateClock() {

    const clock = document.getElementById("clock");

    if (!clock) return;

    const now = new Date();

    clock.textContent = now.toLocaleTimeString("pt-PT", {

        hour: "2-digit",
        minute: "2-digit"

    });

}

updateClock();

setInterval(updateClock, 1000);

/* ----------------------------------------------------------
   Sidebar Navigation
---------------------------------------------------------- */

document.querySelectorAll("[data-view]").forEach(item => {

    item.addEventListener("click", event => {

        event.preventDefault();

        const view = item.dataset.view;

        document.querySelectorAll("[data-view]").forEach(link => {

            link.classList.remove("active");

        });

        item.classList.add("active");

        loadView(view);

    });

});

/* ----------------------------------------------------------
   Startup
---------------------------------------------------------- */

loadView("dashboard");