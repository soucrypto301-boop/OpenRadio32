/* ==========================================================
   OpenRadio32 - System
   ========================================================== */


/* ----------------------------------------------------------
   Initialise System Page
   ---------------------------------------------------------- */

export async function initSystemPage()
{
    await loadSystemSettings();

    console.log("System initialized");
}


/* ----------------------------------------------------------
   Load System Settings
   ---------------------------------------------------------- */

async function loadSystemSettings()
{
    try
    {
        const response =
            await fetch(
                "/api/system"
            );


        if (!response.ok)
        {
            throw new Error(
                "Unable to load system information"
            );
        }


        const system =
            await response.json();


        console.table(
            system
        );


        // --------------------------------------------------
        // Device
        // --------------------------------------------------

        setText(
            "systemBoard",
            system.board
        );

        setText(
            "systemFirmware",
            system.firmware
        );

        setText(
            "systemBuild",
            system.build
        );

        setText(
            "systemUptime",
            formatUptime(
                system.uptime
            )
        );

        setText(
            "systemCPU",
            system.cpu + " MHz"
        );

        setText(
            "systemRAM",
            formatRAM(
                system.ramFree
            )
        );


        // --------------------------------------------------
        // Network
        // --------------------------------------------------

        setText(
            "systemWifi",
            system.wifi
        );

        setText(
            "systemSSID",
            system.ssid
        );

        setText(
            "systemIP",
            system.ip
        );

        setText(
            "systemSignal",
            system.signal + " dBm"
        );

        setText(
            "systemMAC",
            system.mac
        );


        // --------------------------------------------------
        // Storage
        // --------------------------------------------------

        setText(
            "systemFlash",
            formatBytes(
                system.flashSize
            )
        );

        setText(
            "systemLittleFSUsed",
            formatBytes(
                system.littlefsUsed
            )
        );

        setText(
            "systemLittleFSFree",
            formatBytes(
                system.littlefsFree
            )
        );

        setText(
            "systemPreferences",
            system.preferences
        );


        // --------------------------------------------------
        // Services
        // --------------------------------------------------

        setText(
            "systemWebServer",
            system.webServer
        );

        setText(
            "systemRadio",
            system.radio
        );

        setText(
            "systemWeather",
            system.weather
        );

        setText(
            "systemMarkets",
            system.markets
        );

        setText(
            "systemNTP",
            system.ntp
        );
    }
    catch (error)
    {
        console.error(
            "System load error:",
            error
        );
    }
}


/* ----------------------------------------------------------
   Set Text
   ---------------------------------------------------------- */

function setText(
    id,
    value
)
{
    const element =
        document.getElementById(id);


    if (element)
    {
        element.textContent =
            value ?? "—";
    }
}


/* ----------------------------------------------------------
   Format Uptime
   ---------------------------------------------------------- */

function formatUptime(
    milliseconds
)
{
    let seconds =
        Math.floor(
            Number(milliseconds) / 1000
        );


    const days =
        Math.floor(
            seconds / 86400
        );

    seconds %= 86400;


    const hours =
        Math.floor(
            seconds / 3600
        );

    seconds %= 3600;


    const minutes =
        Math.floor(
            seconds / 60
        );


    return (
        days +
        "d " +
        String(hours).padStart(2, "0") +
        "h " +
        String(minutes).padStart(2, "0") +
        "m"
    );
}


/* ----------------------------------------------------------
   Format RAM
   ---------------------------------------------------------- */

function formatRAM(
    bytes
)
{
    const kb =
        Math.round(
            Number(bytes) / 1024
        );


    return kb + " KB free";
}


/* ----------------------------------------------------------
   Format Bytes
   ---------------------------------------------------------- */

function formatBytes(
    bytes
)
{
    const mb =
        Number(bytes) /
        (1024 * 1024);


    return (
        mb.toFixed(1) +
        " MB"
    );
}