// ======================================================
// OpenRadio32 Control Center
// Stations Manager
// Build 0.3
// ======================================================

let stations = [];
let selectedStationId = null;

const STORAGE_KEY = "OpenRadio32_Stations";

// ------------------------------------------------------
// Save stations
// ------------------------------------------------------

async function saveStations() {

    try {

        const response = await fetch(
            "/api/stations",
            {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    stations: stations
                })
            }
        );

        if (!response.ok) {

            console.error(
                "[Stations] Erro ao gravar no ESP32:",
                response.status
            );

            return false;
        }

        console.log(
            "[Stations] Lista gravada no LittleFS."
        );

        return true;

    } catch (error) {

        console.error(
            "[Stations] Erro de comunicação com ESP32:",
            error
        );

        return false;
    }
}


    
// ------------------------------------------------------
// Load stations
// ------------------------------------------------------

export async function loadStations() {

    try {

        const response = await fetch(
            "/api/stations",
            {
                method: "GET",
                cache: "no-store"
            }
        );

        if (!response.ok) {

            throw new Error(
                "HTTP " + response.status
            );
        }

        stations = await response.json();

        if (!selectedStationId && stations.length > 0) {
            selectedStationId = stations[0].id;
        }

        console.log(
            "[Stations] Lista carregada do ESP32."
        );

    } catch (error) {

        console.error(
            "[Stations] Erro ao carregar do ESP32:",
            error
        );

        stations = [];

        selectedStationId = null;
    }
}
// ------------------------------------------------------
// Return stations
// ------------------------------------------------------

export function getStations() {

    return stations;

}

// ------------------------------------------------------
// Return selected station
// ------------------------------------------------------

export function getSelectedStation() {

    return stations.find(
        station => station.id === selectedStationId
    );

}

// ------------------------------------------------------
// Next station
// ------------------------------------------------------

export function selectNextStation() {

    if (!stations.length) return null;

    let index = stations.findIndex(
        station => station.id === selectedStationId
    );

    index = (index + 1) % stations.length;

    selectedStationId = stations[index].id;

    renderStationList();
    renderStationSelectorList();

    return stations[index];

}

// ------------------------------------------------------
// Previous station
// ------------------------------------------------------

export function selectPreviousStation() {

    if (!stations.length) return null;

    let index = stations.findIndex(
        station => station.id === selectedStationId
    );

    index = (index - 1 + stations.length) % stations.length;

    selectedStationId = stations[index].id;

    renderStationList();
    renderStationSelectorList();

    return stations[index];

}

// ------------------------------------------------------
// Select station by id
// ------------------------------------------------------

export function selectStation(id) {

    const station = stations.find(
        s => s.id === id
    );

    if (!station) return null;

    selectedStationId = id;

    renderStationList();
    renderStationSelectorList();

    document.dispatchEvent(
       new CustomEvent("station-selected")
    );

    return station;

}

// ------------------------------------------------------
// Render Station List
// ------------------------------------------------------

export function renderStationList() {

    const container = document.getElementById("stationList");

    if (!container) return;

    container.innerHTML = "";

    const deleteButton = document.getElementById("deleteStationButton");
    const editButton = document.getElementById("editStationButton");
    const upButton = document.getElementById("moveStationUpButton");
    const downButton = document.getElementById("moveStationDownButton");

    const index = stations.findIndex(
        station => station.id === selectedStationId
    );

    const noSelection = (index === -1);

    if (editButton) {
        editButton.disabled = noSelection;
    }

    if (deleteButton) {
        deleteButton.disabled = noSelection;
    }

    if (upButton) {
        upButton.disabled = noSelection || index === 0;
    }

    if (downButton) {
        downButton.disabled = noSelection || index === stations.length - 1;
    }    stations.forEach(station => {

        const item = document.createElement("div");

        item.className = "station-item";

        item.textContent = station.name;

        if (station.id === selectedStationId) {

            item.classList.add("selected");

        }

        item.addEventListener("click", () => {

            selectStation(station.id);

        });

        container.appendChild(item);

    });

}

// ------------------------------------------------------
// Render Station Selector
// ------------------------------------------------------

export function renderStationSelectorList() {

    const container = document.getElementById("stationSelectorList");

    if (!container) return;

    container.innerHTML = "";

    stations.forEach(station => {

        const item = document.createElement("div");

        item.className = "station-selector-item";

        if (station.id === selectedStationId) {
            item.classList.add("active");
            item.textContent = "▶ " + station.name;
        } else {
            item.textContent = station.name;
        }

        item.addEventListener("click", () => {

            selectStation(station.id);

        });

        container.appendChild(item);

    });

}

// ------------------------------------------------------
// Add Station
// ------------------------------------------------------

export function addStation(station) {

    stations.push(station);

    saveStations();

    renderStationList();
    renderStationSelectorList();

}

// ------------------------------------------------------
// Delete Station
// ------------------------------------------------------

export function deleteStation(id) {

    stations = stations.filter(
        station => station.id !== id
    );

    if (selectedStationId === id) {

        selectedStationId =
            stations.length > 0
                ? stations[0].id
                : null;

    }

    saveStations();

    renderStationList();
    renderStationSelectorList();

}

// ------------------------------------------------------
// Update Station
// ------------------------------------------------------

export function updateStation(updatedStation) {

    const index = stations.findIndex(
        station => station.id === updatedStation.id
    );

    if (index === -1) return;

    stations[index] = updatedStation;

    saveStations();

    renderStationList();
    renderStationSelectorList();

}

// ------------------------------------------------------
// Move Station Up
// ------------------------------------------------------

export function moveStationUp(id) {

    const index = stations.findIndex(
        station => station.id === id
    );

    if (index <= 0) return;

    [stations[index - 1], stations[index]] = [
        stations[index],
        stations[index - 1]
    ];

    saveStations();

    renderStationList();
    renderStationSelectorList();

}

// ------------------------------------------------------
// Move Station Down
// ------------------------------------------------------

export function moveStationDown(id) {

    const index = stations.findIndex(
        station => station.id === id
    );

    if (index === -1 || index >= stations.length - 1) return;

    [stations[index], stations[index + 1]] = [
        stations[index + 1],
        stations[index]
    ];

    saveStations();

    renderStationList();

}

// ------------------------------------------------------
// Import Stations
// ------------------------------------------------------

export function importStations(newStations) {

    stations = newStations;

    selectedStationId =
        stations.length > 0
            ? stations[0].id
            : null;

    saveStations();

    renderStationList();
    renderStationSelectorList();

}

// ------------------------------------------------------
// Current Station
// ------------------------------------------------------

export function getCurrentStation() {

    return getSelectedStation();

}