/* ==========================================================
   OpenRadio32 Control Center
   Markets Module
   Version 2.0
========================================================== */

"use strict";

/* ==========================================================
   DOM
========================================================== */

let statusElement;

let marketSearch1;
let marketSearch2;
let marketSearch3;

let marketResults1;
let marketResults2;
let marketResults3;

let refreshIntervalSelect;

let refreshTimer = null;

/* ==========================================================
   Runtime Data
========================================================== */

let marketData =
[
    {
        id: "",
        name: "",
        symbol: "",
        icon: "",
        price: 0,
        change: 0
    },
    {
        id: "",
        name: "",
        symbol: "",
        icon: "",
        price: 0,
        change: 0
    },
    {
        id: "",
        name: "",
        symbol: "",
        icon: "",
        price: 0,
        change: 0
    }
];

/* ==========================================================
   Initialization
========================================================== */

export function initMarketsPage()
{
    console.log("Markets initialized");

    statusElement =
        document.getElementById("marketsStatus");

    marketSearch1 =
        document.getElementById("marketSearch1");

    marketSearch2 =
        document.getElementById("marketSearch2");

    marketSearch3 =
        document.getElementById("marketSearch3");

    marketResults1 =
        document.getElementById("marketResults1");

    marketResults2 =
        document.getElementById("marketResults2");

    marketResults3 =
        document.getElementById("marketResults3");

    
    initMarketSearch();

    loadSettings();
}

/* ==========================================================
   CoinGecko Search
========================================================== */

async function searchCoinGecko(query)
{
    try
    {
        const response =
            await fetch(
                `https://api.coingecko.com/api/v3/search?query=${encodeURIComponent(query)}`
            );

        if (!response.ok)
            throw new Error("CoinGecko request failed");

        const data = await response.json();

        return data.coins.map(coin => ({

            id: coin.id,

            name: coin.name,

            symbol: coin.symbol.toUpperCase(),

            icon: coin.thumb

        }));
    }
    catch(error)
    {
        console.error(error);

        return [];
    }
}

/* ==========================================================
   Search Boxes
========================================================== */

function initMarketSearch()
{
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

function initSearchBox(
    input,
    resultsContainer,
    cardIndex
)
{
    input.addEventListener(
        "input",
        async () =>
        {
            const search =
                input.value.trim();

            resultsContainer.innerHTML = "";

            if (search.length < 2)
                return;

            const results =
                await searchCoinGecko(search);

            renderSearchResults(
                results,
                resultsContainer,
                input,
                cardIndex
            );
        }
    );
}

/* ==========================================================
   Render Search Results
========================================================== */

function renderSearchResults(
    results,
    resultsContainer,
    input,
    cardIndex
)
{
    resultsContainer.innerHTML = "";

    results.forEach(asset =>
    {
        const item =
            document.createElement("div");

        item.className =
            "market-result-item";

        item.innerHTML =
        `
        <img
            class="market-result-icon"
            src="${asset.icon}"
            alt="${asset.symbol}"
        >

        <span class="market-result-name">
            ${asset.name}
        </span>

        <span class="market-result-symbol">
            ${asset.symbol}
        </span>
        `;

        item.addEventListener(
            "click",
            () =>
            {
                input.value = asset.name;

                input.dataset.id = asset.id;
                input.dataset.name = asset.name;
                input.dataset.symbol = asset.symbol;

                resultsContainer.innerHTML = "";

                marketData[cardIndex] =
                {
                    ...asset,

                    price: 0,

                    change: 0
                };

                updateMarketCards();

                saveSettings();
            }
        );

        resultsContainer.appendChild(item);
    });
}

/* ==========================================================
   Load Settings
========================================================== */

async function loadSettings()
{
    try
    {
        const response =
            await fetch("/api/settings/markets");

        if (!response.ok)
            throw new Error("Unable to load settings");

        const settings =
            await response.json();

        console.log("Markets Settings");

        console.table(settings);

        marketSearch1.value = settings.asset1Symbol || settings.asset1 || "";
        marketSearch2.value = settings.asset2Symbol || settings.asset2 || "";
        marketSearch3.value = settings.asset3Symbol || settings.asset3 || "";

        marketSearch1.dataset.id = settings.asset1 || "";
        marketSearch2.dataset.id = settings.asset2 || "";
        marketSearch3.dataset.id = settings.asset3 || "";

        marketSearch1.dataset.symbol = settings.asset1Symbol || "";
        marketSearch2.dataset.symbol = settings.asset2Symbol || "";
        marketSearch3.dataset.symbol = settings.asset3Symbol || "";
        
        
        console.log("ID1 =", marketSearch1.dataset.id,
            "SYM1 =", marketSearch1.dataset.symbol);

        console.log("ID2 =", marketSearch2.dataset.id,
            "SYM2 =", marketSearch2.dataset.symbol);

        console.log("ID3 =", marketSearch3.dataset.id,
            "SYM3 =", marketSearch3.dataset.symbol);

        marketData[0].id = settings.asset1 || "";
        marketData[1].id = settings.asset2 || "";
        marketData[2].id = settings.asset3 || "";

        await refreshMarkets();
    }
    catch(error)
    {
        console.error(error);

        if (statusElement)
        {
            statusElement.textContent = "OFFLINE";

            statusElement.classList.remove("online");

            statusElement.classList.add("offline");
        }
    }
}

/* ==========================================================
   Update Market Cards
========================================================== */

function updateMarketCards()
{
    marketData.forEach((asset, index) =>
    {
        const number = index + 1;

        // Nome
        document.getElementById(`market${number}Name`).textContent =
            formatName(asset.name || asset.id);

        // Símbolo
        document.getElementById(`market${number}Symbol`).textContent =
            formatSymbol(asset.symbol || asset.id);

        document.getElementById(`market${number}Price`).textContent =
            formatPrice(asset.price);

        const changeElement =
            document.getElementById(`market${number}Change`);

        if ((asset.change ?? 0) >= 0)
        {
            changeElement.className =
                "market-change positive";

            changeElement.textContent =
                `▲ ${(asset.change ?? 0).toFixed(2)} %`;
        }
        else
        {
            changeElement.className =
                "market-change negative";

            changeElement.textContent =
                `▼ ${Math.abs(asset.change).toFixed(2)} %`;
        }

        document.getElementById(`market${number}Icon`).innerHTML = "";
    });
}

/* ==========================================================
   Price Formatter
========================================================== */

function formatPrice(price)
{
    const value = Number(price) || 0;

    if (value >= 1000)
        return value.toFixed(0);

    if (value >= 1)
        return value.toFixed(2);

    return value.toFixed(4);
}

/* ==========================================================
   Name Formatter
========================================================== */

function formatName(name)
{
    if (!name)
        return "---";

    return name.charAt(0).toUpperCase() +
           name.slice(1).toLowerCase();
}

/* ==========================================================
   Symbol Formatter
========================================================== */

function formatSymbol(symbol)
{
    switch ((symbol || "").toLowerCase())
    {
        case "bitcoin":
            return "BTC";

        case "ethereum":
            return "ETH";

        case "solana":
            return "SOL";

        case "cardano":
            return "ADA";

        case "dogecoin":
            return "DOGE";

        case "kaspa":
            return "KAS";

        default:
            return (symbol || "").toUpperCase();
    }
}

/* ==========================================================
   Save Settings
========================================================== */

async function saveSettings()
{
    console.log("SAVE DS1 =", marketSearch1.dataset.id);
    console.log("SAVE DS2 =", marketSearch2.dataset.id);
    console.log("SAVE DS3 =", marketSearch3.dataset.id);

    const settings =
    {
        asset1:
            marketSearch1.dataset.id || "",

        asset1Symbol:
            marketSearch1.dataset.symbol || "",

        asset2:
            marketSearch2.dataset.id || "",

        asset2Symbol:
            marketSearch2.dataset.symbol || "",

        asset3:
            marketSearch3.dataset.id || "",

        asset3Symbol:
            marketSearch3.dataset.symbol || "",

        refreshInterval: 10
    };

    console.log("Saving Markets Settings");

    console.table(settings);

    try
    {
        const response =
            await fetch(
                "/api/settings/markets",
                {
                    method: "POST",

                    headers:
                    {
                        "Content-Type":
                            "application/x-www-form-urlencoded"
                    },

                    body:
                        new URLSearchParams(settings)
                }
            );
            

        if (!response.ok)
            throw new Error("Save failed");

        const result =
    await response.text();

console.log(result);

// Atualizar imediatamente os cartões
await refreshMarkets();

if (statusElement)
{
    statusElement.textContent = "ONLINE";

    statusElement.classList.remove("offline");

    statusElement.classList.add("online");
}
    }
    catch(error)
    {
        console.error(error);

        if (statusElement)
        {
            statusElement.textContent = "OFFLINE";

            statusElement.classList.remove("online");

            statusElement.classList.add("offline");
        }
    }
}

/* ==========================================================
   Refresh Markets
========================================================== */

async function refreshMarkets()
{
    try
    {
        const response =
            await fetch("/api/markets");

        if (!response.ok)
            throw new Error("Unable to load markets");

        const markets =
            await response.json();

        marketData = markets;

        updateMarketCards();

        // Atualizar hora da última atualização
        const lastUpdate =
            document.getElementById("marketsLastUpdate");

        if (lastUpdate)
        {
            lastUpdate.textContent =
                new Date().toLocaleTimeString(
                    [],
                    {
                        hour: "2-digit",
                        minute: "2-digit",
                        second: "2-digit"
                    }
                );
        }

        if (statusElement)
        {
            statusElement.textContent = "ONLINE";

            statusElement.classList.remove("offline");

            statusElement.classList.add("online");
        }
    }
    catch(error)
    {
        console.error(error);

        if (statusElement)
        {
            statusElement.textContent = "OFFLINE";

            statusElement.classList.remove("online");

            statusElement.classList.add("offline");
        }
    }
}

