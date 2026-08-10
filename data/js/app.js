/* ==========================================================
   OpenRadio32 Control Center
   app.js
   Build 0.3
========================================================== */


/* ----------------------------------------------------------
   Router
---------------------------------------------------------- */

import { loadView } from "./router.js";


/* ----------------------------------------------------------
   Clock
---------------------------------------------------------- */

function updateClock() {

    const clock =
        document.getElementById("clock");

    if (!clock) return;

    const now = new Date();

    clock.textContent =
        now.toLocaleTimeString("pt-PT", {

            hour: "2-digit",
            minute: "2-digit"

        });

}

updateClock();

setInterval(updateClock, 1000);


/* ----------------------------------------------------------
   Navigation
---------------------------------------------------------- */

document
    .querySelectorAll("[data-view]")
    .forEach(item => {

        item.addEventListener(
            "click",
            event => {

                event.preventDefault();

                const view =
                    item.dataset.view;


                document
                    .querySelectorAll("[data-view]")
                    .forEach(link => {

                        link.classList.remove(
                            "active"
                        );

                    });


                item.classList.add("active");


                loadView(view);


                /* Close mobile menu */

                const navigation =
                    document.getElementById(
                        "mainNavigation"
                    );

                if (navigation) {

                    navigation.classList.remove(
                        "open"
                    );

                }


                const menuToggle =
                    document.getElementById(
                        "menuToggle"
                    );

                if (menuToggle) {

                    menuToggle.setAttribute(
                        "aria-expanded",
                        "false"
                    );

                }

            }

        );

    });


/* ----------------------------------------------------------
   Mobile Menu
---------------------------------------------------------- */

const menuToggle =
    document.getElementById(
        "menuToggle"
    );

const mainNavigation =
    document.getElementById(
        "mainNavigation"
    );


if (
    menuToggle &&
    mainNavigation
) {

    menuToggle.addEventListener(
        "click",
        () => {

            const isOpen =
                mainNavigation.classList.toggle(
                    "open"
                );


            menuToggle.setAttribute(
                "aria-expanded",
                isOpen
                    ? "true"
                    : "false"
            );

        }
    );

}


/* ----------------------------------------------------------
   Startup
---------------------------------------------------------- */

loadView("dashboard");