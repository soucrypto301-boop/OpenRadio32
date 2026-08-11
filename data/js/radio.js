// ======================================================
// OpenRadio32 Control Center
// Radio Module
// Build 0.3
// ======================================================

import {
    loadStations,
    renderStationList,
    renderStationSelectorList,
    addStation,
    deleteStation,
    updateStation,
    moveStationUp,
    moveStationDown,
    getStations,
    getSelectedStation,
    selectStation,
    selectNextStation,
    selectPreviousStation,
    importStations
} from "./stations.js";

function setText(id, value) {

    const element = document.getElementById(id);

    if (element) {
        element.textContent = value ?? "";
    }

}

export function updateRadio(data) {

    document.getElementById("radioStatus").textContent =
        data.status;

    document.getElementById("stationName").textContent =
        data.station;

    document.getElementById("artistName").textContent =
        data.artist;

    document.getElementById("titleName").textContent =
        data.title;

    document.getElementById("codec").textContent =
        data.codec;

    document.getElementById("bitrate").textContent =
        data.bitrate;

    document.getElementById("sampleRate").textContent =
        data.sampleRate;

    // streamStatus deixou de existir na API
    // por isso usamos o mesmo estado

    document.getElementById("streamStatus").textContent =
        data.status;

       
}

// ======================================================
// Radio Settings
// ======================================================

export function updateRadioSettings(data) {

    document.getElementById("oledRotation").checked =
        data.rotateCards;

    document.getElementById("radioDisplayTime").value =
        data.radioDisplayTime;

    document.getElementById("infoDisplayTime").value =
        data.informationDisplayTime;

    document.getElementById("showWeather").checked =
        data.weatherCard;

    document.getElementById("showMarkets").checked =
        data.marketsCard;
}

async function saveDisplaySettings() {

    console.log("A enviar POST...");

    const settings = {

        rotateCards:
            document.getElementById("oledRotation").checked,

        radioDisplayTime:
            parseInt(document.getElementById("radioDisplayTime").value),

        informationDisplayTime:
            parseInt(document.getElementById("infoDisplayTime").value),

        weatherCard:
            document.getElementById("showWeather").checked,

        marketsCard:
            document.getElementById("showMarkets").checked

    };

    try {

    const response = await fetch("/api/settings/radio", {

        method: "POST",

        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },

        body:
            `rotateCards=${settings.rotateCards}` +
            `&radioDisplayTime=${settings.radioDisplayTime}` +
            `&informationDisplayTime=${settings.informationDisplayTime}` +
            `&weatherCard=${settings.weatherCard}` +
            `&marketsCard=${settings.marketsCard}`

    });

    console.log(await response.text());

}
catch (err)
{
    console.error(err);
}

}

// ======================================================
// Station Manager
// ======================================================

const stationManager = {

    modal: null,
    overlay: null,
    openButton: null,
    closeButton: null,
    search: null,
    stationList: null,
    editButton: null,
    upButton: null,
    downButton: null,
    deleteButton: null,
    exportButton: null,
    importButton: null,

    init() {

        this.modal = document.getElementById("stationManagerModal");

        if (!this.modal) return;

        this.overlay = document.getElementById("stationManagerOverlay");
        this.openButton = document.getElementById("openStationManager");
        this.closeButton = document.getElementById("closeStationManager");
        this.search = document.getElementById("stationSearch");
        this.stationList = document.getElementById("stationList");
        this.editButton = document.getElementById("editStationButton");
        this.upButton = document.getElementById("moveStationUpButton");
        this.downButton = document.getElementById("moveStationDownButton");
        this.deleteButton = document.getElementById("deleteStationButton");
        this.exportButton = document.getElementById("exportStationsButton");
        this.importButton = document.getElementById("importStationsButton");
        console.log("Export button:", this.exportButton);

        this.openButton?.addEventListener("click", () => this.open());

        this.closeButton?.addEventListener("click", () => this.close());

        this.overlay?.addEventListener("click", () => this.close());

        document.addEventListener("keydown", (event) => {

            if (event.key === "Escape") {

                this.close();
                addStationManager.close();

            }
            

            
        });

      this.exportButton?.addEventListener("click", () => {

    const stations = getStations();

    const json = JSON.stringify(stations, null, 2);

    const blob = new Blob([json], {
        type: "application/json"
    });

    const url = URL.createObjectURL(blob);

    const link = document.createElement("a");

    link.href = url;

    link.download = "OpenRadio32-Stations.json";

    document.body.appendChild(link);

    link.click();

    document.body.removeChild(link);

    URL.revokeObjectURL(url);

});

   this.importButton?.addEventListener("click", () => {

    const input = document.createElement("input");

    input.type = "file";
    input.accept = ".json,application/json";

    input.onchange = (event) => {

        const file = event.target.files[0];

        if (!file) return;

        const reader = new FileReader();

       reader.onload = (e) => {

    try {

        const stations = JSON.parse(e.target.result);

        if (!Array.isArray(stations)) {
            alert("Invalid station file.");
            return;
        }

        importStations(stations);

        renderStationList();

        alert(`${stations.length} stations imported successfully.`);
}       catch (error) {

    console.error(error);

    alert(error.message);

}

};

        reader.readAsText(file);

    };

    input.click();

});

        this.search?.addEventListener("input", () => this.filter());
        this.deleteButton?.addEventListener("click", () => {

    const station = getSelectedStation();

    if (!station) {

        alert("Please select a station first.");

        return;

    }

    if (!confirm(`Delete "${station.name}"?`)) {

        return;

    }

    deleteStation(station.id);

    renderStationList();

});

this.upButton?.addEventListener("click", () => {

    const station = getSelectedStation();

    if (!station) return;

    moveStationUp(station.id);

    renderStationList();

});

this.downButton?.addEventListener("click", () => {

    const station = getSelectedStation();

    if (!station) return;

    moveStationDown(station.id);

    renderStationList();

});

    },

    open() {
    
    this.modal.classList.remove("hidden");
    this.overlay.classList.remove("hidden");

    },
    close() {

    this.modal.classList.add("hidden");
    this.overlay.classList.add("hidden");

   
    },

    filter() {

        const text = this.search.value.toLowerCase();

        this.stationList.querySelectorAll(".station-item").forEach(item => {

            item.style.display =
                item.textContent.toLowerCase().includes(text)
                    ? ""
                    : "none";

        });

    }

};

// ======================================================
// Add Station Modal
// ======================================================

const addStationManager = {

    modal: null,
    overlay: null,
    openButton: null,
    closeButton: null,
    cancelButton: null,
    saveButton: null,

    init() {

        this.modal = document.getElementById("addStationModal");

        if (!this.modal) return;

        this.overlay = document.getElementById("addStationOverlay");
        this.openButton = document.getElementById("addStationButton");
        this.closeButton = document.getElementById("closeAddStation");
        this.cancelButton = document.getElementById("cancelAddStation");
        this.saveButton = document.getElementById("saveNewStation");

        this.openButton?.addEventListener("click", () => this.open());

        this.closeButton?.addEventListener("click", () => this.close());

        this.cancelButton?.addEventListener("click", () => this.close());

        this.overlay?.addEventListener("click", () => this.close());

        this.saveButton?.addEventListener("click", () => {

    const name = document.getElementById("newStationName").value.trim();

    const url = document.getElementById("newStationUrl").value.trim();

    if (!name || !url) return;

    const stations = getStations();

    const nextId = stations.length
        ? Math.max(...stations.map(station => station.id)) + 1
        : 1;

    const newStation = {
        id: nextId,
        name,
        url,
        enabled: true
    };

    addStation(newStation);

    renderStationList();

    document.getElementById("newStationName").value = "";

    document.getElementById("newStationUrl").value = "";

    this.close();

});


    },

    open() {

        this.modal.classList.remove("hidden");
        this.overlay.classList.remove("hidden");

    },

    close() {

        this.modal.classList.add("hidden");
        this.overlay.classList.add("hidden");

    }

};

// ======================================================
// Edit Station Modal
// ======================================================

const editStationManager = {

    modal: null,
    overlay: null,
    openButton: null,
    closeButton: null,
    cancelButton: null,
    saveButton: null,

    currentStation: null,

    init() {

        this.modal = document.getElementById("editStationModal");

        if (!this.modal) return;

        this.overlay = document.getElementById("editStationOverlay");
        this.openButton = document.getElementById("editStationButton");
        this.closeButton = document.getElementById("closeEditStation");
        this.cancelButton = document.getElementById("cancelEditStation");
        this.saveButton = document.getElementById("saveEditStation");

        this.openButton?.addEventListener("click", () => this.open());

        this.closeButton?.addEventListener("click", () => this.close());

        this.cancelButton?.addEventListener("click", () => this.close());

        this.overlay?.addEventListener("click", () => this.close());

        this.saveButton?.addEventListener("click", () => this.save());

    },

    open() {

        this.currentStation = getSelectedStation();

        if (!this.currentStation) return;

        document.getElementById("editStationName").value =
            this.currentStation.name;

        document.getElementById("editStationUrl").value =
            this.currentStation.url;

        this.modal.classList.remove("hidden");
        this.overlay.classList.remove("hidden");

    },

    close() {

        this.modal.classList.add("hidden");
        this.overlay.classList.add("hidden");

    },

    save() {

        const name =
            document.getElementById("editStationName").value.trim();

        const url =
            document.getElementById("editStationUrl").value.trim();

        if (!name || !url) return;

        updateStation({

            ...this.currentStation,

            name,

            url

        });

        renderStationList();

        this.close();

    }

};

// ======================================================
// Test Data
// ======================================================

const testRadio = {

    radioStatus: "PLAYING",

    station: "TSF",

    artist: "Dire Straits",

    title: "Sultans of Swing",

    codec: "MP3",

    bitrate: "128 kbps",

    sampleRate: "44.1 kHz",

    streamStatus: "🟢 Playing"

};

// ======================================================
// Public Initializer
// ======================================================

export async function initRadioPage() {

    console.log("PASSO 1 - initRadioPage começou");

    const responseRadio = await fetch("/api/radio");

const radio = await responseRadio.json();

updateRadio(radio);

console.log("Vou pedir /api/settings/radio");

const responseSettings =
    await fetch("/api/settings/radio");

console.log("Recebi resposta");

const settings =
    await responseSettings.json();

console.log("JSON convertido");

console.log(settings);

updateRadioSettings(settings);


    stationManager.init();

    addStationManager.init();

    editStationManager.init();

    // Carregar lista de estações do ESP32
    const response = await fetch("/api/stations");
    const stations = await response.json();

    console.log("Stations API:", stations);

    importStations(stations);

    renderStationList();
    renderStationSelectorList();

setInterval(async () => {

    try {

        const response = await fetch("/api/radio");

        const radio = await response.json();

        console.log(radio);

        updateRadio(radio);

    }
    catch (err)
    {
        console.error(err);
    }

}, 2000);

console.log("Stations API:", stations);

// ---------- OLED Display ----------

document.getElementById("oledRotation")
    ?.addEventListener("change", saveDisplaySettings);

document.getElementById("radioDisplayTime")
    ?.addEventListener("change", saveDisplaySettings);

document.getElementById("infoDisplayTime")
    ?.addEventListener("change", saveDisplaySettings);

document.getElementById("showWeather")
    ?.addEventListener("change", saveDisplaySettings);

document.getElementById("showMarkets")
    ?.addEventListener("change", saveDisplaySettings);

    
// ======================================================
// Playback Buttons
// ======================================================

const previousButton = document.getElementById("previousStation");
const nextButton = document.getElementById("nextStation");

let longPressTimer = null;
let longPressTriggered = false;
let stationChangeTimer = null;

function startLongPress() {

    longPressTriggered = false;

    longPressTimer = setTimeout(() => {

        longPressTriggered = true;
        openStationSelector();

    }, 700);

}

function cancelLongPress() {

    clearTimeout(longPressTimer);

}

function playStation(station) {

    if (!station) return;

    fetch("/station?name=" + encodeURIComponent(station.name))
       .catch(err => console.error(err));

    updateRadio({
        radioStatus: "Playing",
        station: station.name,
        artist: "",
        title: "",
        codec: "",
        bitrate: "",
        sampleRate: "",
        streamStatus: "Playing"
    });
    }

    function scheduleStationChange(station) {

    if (!station) return;

    clearTimeout(stationChangeTimer);

    stationChangeTimer = setTimeout(() => {

        playStation(station);

    }, 2000);

    }

function previousClick() {

    if (longPressTriggered) return;

    const station = selectPreviousStation();

    console.log(station);

    scheduleStationChange(station);

}

function nextClick() {

    if (longPressTriggered) return;

    const station = selectNextStation();

    console.log(station);

    scheduleStationChange(station);

}

// Previous

previousButton?.addEventListener("mousedown", startLongPress);
previousButton?.addEventListener("touchstart", startLongPress);

previousButton?.addEventListener("mouseup", cancelLongPress);
previousButton?.addEventListener("mouseleave", cancelLongPress);
previousButton?.addEventListener("touchend", cancelLongPress);

previousButton?.addEventListener("click", previousClick);

// Next

nextButton?.addEventListener("mousedown", startLongPress);
nextButton?.addEventListener("touchstart", startLongPress);

nextButton?.addEventListener("mouseup", cancelLongPress);
nextButton?.addEventListener("mouseleave", cancelLongPress);
nextButton?.addEventListener("touchend", cancelLongPress);

nextButton?.addEventListener("click", nextClick);


// ======================================================
// Volume Overlay
// ======================================================

const volumeButton  = document.getElementById("volumeButton");
const volumeOverlay = document.getElementById("volumeOverlay");
const volumeSlider  = document.getElementById("volumeSlider");
const volumeValue   = document.getElementById("volumeValue");
const closeVolume   = document.getElementById("closeVolume");

if (volumeSlider && radio)
{
    volumeSlider.value = Math.round((radio.volume * 100) / 21);
    volumeValue.textContent = `${volumeSlider.value}%`;
}

volumeButton?.addEventListener("click", async (e) => {

    e.stopPropagation();

    try
    {
        const response = await fetch("/api/radio");
        const radio = await response.json();

        volumeSlider.value = Math.round((radio.volume * 100) / 21);
        volumeValue.textContent = `${volumeSlider.value}%`;
    }
    catch(err)
    {
        console.error(err);
    }

    volumeOverlay.classList.remove("hidden");

});

closeVolume?.addEventListener("click", () => {

    volumeOverlay.classList.add("hidden");

});

volumeOverlay?.addEventListener("click", (e) => {

    if (e.target === volumeOverlay) {
        volumeOverlay.classList.add("hidden");
    }

});

volumeSlider?.addEventListener("input", () => {

    const percent = Number(volumeSlider.value);

    console.log("Slider =", percent);

    volumeValue.textContent = `${percent}%`;

    const espVolume = Math.round(percent * 21 / 100);

    console.log("ESP =", espVolume);

    fetch(`/api/volume?value=${espVolume}`)
        .catch(err => console.error(err));

});


// =====================================================
// Station Selector
// =====================================================

const stationSelectorOverlay =
    document.getElementById("stationSelectorOverlay");

const closeStationSelector =
    document.getElementById("closeStationSelector");

function openStationSelector() {

    renderStationSelectorList();

    stationSelectorOverlay.classList.remove("hidden");

}

function closeStationSelectorModal() {
    stationSelectorOverlay.classList.add("hidden");
}

document.addEventListener(
    "station-selected",
    () => {

        const station = getSelectedStation();

        playStation(station);

        closeStationSelectorModal();

    }
);

closeStationSelector.addEventListener(
    "click",
    closeStationSelectorModal
);

stationSelectorOverlay.addEventListener("click", (e) => {
    if (e.target === stationSelectorOverlay) {
        closeStationSelectorModal();
    }
});
}
