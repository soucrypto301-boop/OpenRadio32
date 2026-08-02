/* =========================================================
   OpenRadio32 Control Center
   Markets Module
   Developer Preview
========================================================= */

'use strict';

/* =========================================================
   DOM ELEMENTS
========================================================= */

let statusElement;

let marketSearch1;
let marketSearch2;
let marketSearch3;

let marketResults1;
let marketResults2;
let marketResults3;

let refreshIntervalSelect;

/* =========================================================
   DUMMY DATA
   (Temporary until ESP32 API is available)
========================================================= */

let marketData = [

    {
        name: "Bitcoin",
        symbol: "BTC",
        icon: "₿",
        price: "$117,250",
        change: 1.84
    },

    {
        name: "Ethereum",
        symbol: "ETH",
        icon: "Ξ",
        price: "$3,780",
        change: -0.91
    },

    {
        name: "Solana",
        symbol: "SOL",
        icon: "◎",
        price: "$182",
        change: 3.27
    }

];

/* =========================================================
   AVAILABLE ASSETS
========================================================= */

const marketAssets = [

    {
        name: "Bitcoin",
        symbol: "BTC",
        icon: "₿"
    },

    {
        name: "Ethereum",
        symbol: "ETH",
        icon: "Ξ"
    },

    {
        name: "Solana",
        symbol: "SOL",
        icon: "◎"
    },

    {
        name: "Avalanche",
        symbol: "AVAX",
        icon: "🔺"
    },

    {
        name: "Chainlink",
        symbol: "LINK",
        icon: "🔗"
    },

    {
        name: "XRP",
        symbol: "XRP",
        icon: "✕"
    }

];

/* =========================================================
   INITIALIZE
========================================================= */

export function initMarketsPage() {

    console.log("Markets initialized");

    statusElement = document.getElementById("marketsStatus");

    marketSearch1 = document.getElementById("marketSearch1");
    marketSearch2 = document.getElementById("marketSearch2");
    marketSearch3 = document.getElementById("marketSearch3");

    marketResults1 = document.getElementById("marketResults1");
    marketResults2 = document.getElementById("marketResults2");
    marketResults3 = document.getElementById("marketResults3");

    refreshIntervalSelect = document.getElementById("marketRefreshInterval");

    updateMarketCards();

    initMarketSearch();

}

/* =========================================================
   UPDATE CARDS
========================================================= */

function updateMarketCards() {

    marketData.forEach((asset, index) => {

        const number = index + 1;

        document.getElementById(`market${number}Icon`).textContent = asset.icon;

        document.getElementById(`market${number}Name`).textContent = asset.name;

        document.getElementById(`market${number}Symbol`).textContent = asset.symbol;

        document.getElementById(`market${number}Price`).textContent = asset.price;

        const changeElement = document.getElementById(`market${number}Change`);

        if (asset.change >= 0) {

            changeElement.className = "market-change positive";
            changeElement.textContent = `▲ ${asset.change.toFixed(2)} %`;

        } else {

            changeElement.className = "market-change negative";
            changeElement.textContent = `▼ ${Math.abs(asset.change).toFixed(2)} %`;

        }

    });

}

/* =========================================================
   SAVE SETTINGS
========================================================= */

function saveSettings() {

    const settings = {

        asset1: asset1Select.value,
        asset2: asset2Select.value,
        asset3: asset3Select.value,

        refreshInterval: refreshIntervalSelect.value

    };

    console.log("Markets settings saved.");

    console.table(settings);

    /*
        Future:

        fetch('/api/markets/settings', {

            method: 'POST',
            headers: {
                'Content-Type':'application/json'
            },
            body: JSON.stringify(settings)

        });

    */

}

/* =========================================================
   REFRESH
========================================================= */

function refreshMarkets() {

    console.log("Refreshing market data...");

    statusElement.textContent = "ONLINE";

    statusElement.classList.remove("offline");

    statusElement.classList.add("online");

    updateMarketCards();

    /*
        Future:

        fetch('/api/markets')

    */

}

/* =========================================================
   SEARCH INITIALIZATION
========================================================= */

function initMarketSearch() {

    initSearchBox(
        marketSearch1,
        marketResults1,
        0
    );

    initSearchBox(
        marketSearch2,
        marketResults2,
        1
    );

    initSearchBox(
        marketSearch3,
        marketResults3,
        2
    );

}

/* =========================================================
   SEARCH BOX
========================================================= */

function initSearchBox(input, resultsContainer, cardIndex) {

    input.addEventListener("input", () => {

        const search = input.value.trim().toLowerCase();
        
        console.log("Pesquisa:", search);

        resultsContainer.innerHTML = "";

        if (search.length < 2) {
            return;
        }

        const results = marketAssets.filter(asset =>

            asset.name.toLowerCase().includes(search) ||
            asset.symbol.toLowerCase().includes(search)

        );

        renderSearchResults(
            results,
            resultsContainer,
            input,
            cardIndex
        );

    });

}

/* =========================================================
   RENDER SEARCH RESULTS
========================================================= */

function renderSearchResults(results, resultsContainer, input, cardIndex) {

    resultsContainer.innerHTML = "";

    results.forEach(asset => {

        const item = document.createElement("div");

        item.className = "market-result-item";

        item.innerHTML = `
            <span class="market-result-icon">${asset.icon}</span>
            <span class="market-result-name">${asset.name}</span>
            <span class="market-result-symbol">${asset.symbol}</span>
        `;

        item.addEventListener("click", () => {

            input.value = asset.name;

            resultsContainer.innerHTML = "";

            marketData[cardIndex] = {

                ...asset,

                price: "$0.00",

                change: 0

            };

            updateMarketCards();

        });

        resultsContainer.appendChild(item);

    });

}

/* =========================================================
   FUTURE API
========================================================= */

/*

GET

/api/markets

Returns

[
    {
        name,
        symbol,
        icon,
        price,
        change
    }
]

--------------------------------------------------------

GET

/api/markets/settings

--------------------------------------------------------

POST

/api/markets/settings

--------------------------------------------------------

POST

/api/markets/refresh

*/