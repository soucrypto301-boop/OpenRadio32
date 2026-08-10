
#include <WiFi.h>
#include <Audio.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <time.h>
#include <Preferences.h>
#include "Weather.h"
#include "Markets.h"
#include "WebManager.h"

#include "Stations.h"
#include "EncoderManager.h"

#include <Adafruit_NeoPixel.h>

#include "LedManager.h"

#include "ScrollManager.h"

#include "Defaults.h"
#include "PreferenceKeys.h"

//==================================================
// OpenRadio32 v0.2
//==================================================

//--------------- WiFi ----------------

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "";

//--------------- Hora ----------------

const char* ntpServer = "pool.ntp.org";
const char* tzInfo    = "WET0WEST,M3.5.0/1,M10.5.0";

//--------------- OLED ----------------

#define SDA_PIN 8
#define SCL_PIN 9

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(
    U8G2_R0,
    U8X8_PIN_NONE
);

//--------------- Encoder ----------------

#define ENC_A   10
#define ENC_B   11
#define ENC_SW  12

EncoderManager encoder;

//---------------- RGB LED ----------------



#define RGB_PIN   48
#define RGB_LEDS  9

Adafruit_NeoPixel rgb(RGB_LEDS, RGB_PIN, NEO_GRB + NEO_KHZ800);
LedManager ledManager(RGB_PIN, RGB_LEDS);

ScrollManager stationScroll;
ScrollManager artistScroll;
ScrollManager songScroll;
ScrollManager cityScroll;

//--------------- Audio ----------------

Audio audio;
Preferences prefs;

int currentStation = 0;
int selectedStation = 0;
volatile bool stationChangeRequested = false;

//---------------- Metadata ----------------

String stationName = "";
String stationGenre = "";
String streamTitle = "";
String streamDescription = "";
String artist = "";
String song = "";

bool stationPending = false;
unsigned long stationChangeTime = 0;

//---------------- Volume ----------------

int volume = 12;

bool stationMode = false;
bool volumePopup = false;
bool showMetadata = false;
bool metadataScrolling = false;
bool displayNeedsRefresh = false;
bool showWeather = false;
bool showMarkets = false;

//---------------- OLED Display ----------------

bool rotateDisplayCards = true;

uint16_t radioDisplayTime = 15;

uint16_t informationDisplayTime = 8;

bool weatherCardEnabled = true;

bool marketsCardEnabled = true;

bool weatherServiceOK = false;
bool marketsServiceOK = false;
bool radioServiceOK = false;
bool ntpServiceOK = false;

unsigned long weatherTimer = 0;
unsigned long metadataTimer = 0;
unsigned long volumeTimer = 0;
unsigned long displayRefreshTimer = 0;
unsigned long lastWeatherUpdate = 0;
unsigned long weatherUpdateInterval =
    30UL * 60UL * 1000UL;
unsigned long marketTimer = 0;
unsigned long lastMarketUpdate = 0;
unsigned long radioTimer = 0;

uint8_t currentMarket = 0;



//---------------- Scroll ----------------

unsigned long scrollTimer = 0;

//==================================================

void drawCentered(int y, const char *txt)
{
    int w = oled.getUTF8Width(txt);
    oled.drawUTF8((128 - w) / 2, y, txt);
}

void drawSmartText(int y, const char *txt)
{
    static String lastText = "";

    static int offset = 0;

    enum ScrollState
    {
        PAUSE_START,
        SCROLLING,
        PAUSE_END
    };

    static ScrollState state = PAUSE_START;

    static unsigned long timer = 0;

    const int displayWidth = 128;
    const int gap = 20;                  // espaço antes de reiniciar
    const unsigned long pauseTime = 2000;
    const unsigned long scrollSpeed = 18;

    int textWidth = oled.getUTF8Width(txt);

    // Se o texto mudou, reinicia o scroll
    if (lastText != txt)
    {
        lastText = txt;
        offset = 0;
        state = PAUSE_START;
        timer = millis();
    }

    // Cabe no OLED -> centra e termina
    if (textWidth <= displayWidth)
    {
        drawCentered(y, txt);
        return;
    }

    switch (state)
    {
        case PAUSE_START:

            oled.drawUTF8(0, y, txt);

            if (millis() - timer >= pauseTime)
            {
                state = SCROLLING;
                timer = millis();
            }

            break;

        case SCROLLING:

            oled.drawUTF8(-offset, y, txt);

            if (millis() - timer >= scrollSpeed)
            {
                timer = millis();
                offset++;

                if (offset >= (textWidth - displayWidth + gap))
                {
                    state = PAUSE_END;
                    timer = millis();
                }
            }

            break;

        case PAUSE_END:

            oled.drawUTF8(-(textWidth - displayWidth), y, txt);

            if (millis() - timer >= pauseTime)
            {
                offset = 0;
                state = PAUSE_START;
                timer = millis();
            }

            break;
    }
}

void drawNowPlaying()
{
    

    oled.clearBuffer();

    oled.setFont(u8g2_font_helvB10_tf);
    drawCentered(14, "EMISSAO");

    if (!artist.isEmpty() || !song.isEmpty())
    {
        artistScroll.setText(artist);
        artistScroll.draw(34);

        songScroll.setText(song);
        songScroll.draw(56);
    }
    else
    {
        oled.setFont(u8g2_font_helvB08_tf);

        if (!streamDescription.isEmpty() &&
    streamDescription != "Unspecified description")
{
    drawCentered(34, streamDescription.c_str());
}
else if (!stationName.isEmpty())
{
    drawCentered(34, stationName.c_str());
}
else
{
    drawCentered(34, stations[currentStation].name);
}

        oled.setFont(u8g2_font_6x12_tf);
        drawCentered(56, "Sem metadados");
    }

    oled.sendBuffer();
}

void drawWeatherCard()
{
    oled.clearBuffer();

    // Ícone (24x24)
    oled.drawXBMP(2, 16, 24, 24, getWeatherIcon());

    // Cidade
    cityScroll.setText(getCity());
    cityScroll.draw(19);

    // Linha horizontal
    oled.drawHLine(42, 28, 68);

    // Temperatura
    oled.setFont(u8g2_font_logisoso16_tf);

    String temp = String((int)(getTemperature().toFloat() + 0.5)) + "°C";

    oled.drawUTF8(42, 54, temp.c_str());

    oled.sendBuffer();
}

void drawArrowUp(int x, int y)
{
    oled.drawTriangle(x, y + 6,
                      x + 3, y,
                      x + 6, y + 6);
}

void drawArrowDown(int x, int y)
{
    oled.drawTriangle(x, y,
                      x + 3, y + 6,
                      x + 6, y);
}

void drawMarketsCard()
{
    oled.clearBuffer();

    const MarketAsset& market = getMarket(currentMarket);

    Serial.println("===== OLED =====");

Serial.print("currentMarket = ");
Serial.println(currentMarket);

Serial.print("symbol = ");
Serial.println(market.symbol);

Serial.print("price = ");
Serial.println(market.price, 8);

Serial.print("change = ");
Serial.println(market.change24h, 4);

    oled.setFont(u8g2_font_helvB10_tf);
    char marketTitle[16];
    snprintf(marketTitle, sizeof(marketTitle), "%s", market.symbol.c_str());
    drawCentered(12, marketTitle);

    oled.setFont(u8g2_font_helvB14_tf);

    char priceText[20];

if (market.price >= 1000.0f)
{
    snprintf(priceText, sizeof(priceText), "%.0f USD", market.price);
}
else if (market.price >= 1.0f)
{
    snprintf(priceText, sizeof(priceText), "%.2f USD", market.price);
}
else
{
    snprintf(priceText, sizeof(priceText), "%.4f USD", market.price);
}

drawCentered(36, priceText);

    oled.setFont(u8g2_font_helvB10_tf);

    char changeText[20];


if (market.change24h >= 0)
{
    drawArrowUp(28, 50);
    snprintf(changeText, sizeof(changeText),
         "+%.2f%%",
         market.change24h);
}
else
{
    drawArrowDown(28, 50);
    snprintf(changeText, sizeof(changeText),
         "%.2f%%",
         market.change24h);
}

oled.setFont(u8g2_font_helvB10_tf);
oled.drawStr(38, 58, changeText);

    oled.sendBuffer();
}

void drawScreen()
{
        if (showWeather)
{
    drawWeatherCard();
    return;
}

        if (showMarkets)
{
    drawMarketsCard();
    return;
}

    if (showMetadata)
    {
        drawNowPlaying();
        return;
    }
    
    struct tm timeinfo;
    char hora[9];

    oled.clearBuffer();

    if (getLocalTime(&timeinfo))
    {
        ntpServiceOK = true;

        strftime(hora, sizeof(hora), "%H:%M:%S", &timeinfo);
        
        if (volumePopup)
{
    char txt[5];

    oled.setFont(u8g2_font_logisoso18_tf);
    drawCentered(22, hora);

    oled.setFont(u8g2_font_helvB14_tf);
    drawCentered(42, "VOLUME");

    int barWidth = map(volume, 0, 21, 0, 100);

    oled.drawFrame(14, 48, 100, 10);
    oled.drawBox(14, 48, barWidth, 10);

    sprintf(txt, "%02d", volume);

    oled.setFont(u8g2_font_6x12_tf);
    drawCentered(62, txt);

    oled.sendBuffer();

    return;
}
        
        if (stationMode)
{
    oled.setFont(u8g2_font_logisoso18_tf);
    drawCentered(22, hora);

    oled.setFont(u8g2_font_6x12_tf);
    drawCentered(42, "SINTONIZAR");

    oled.setFont(u8g2_font_helvB14_tf);
    drawCentered(62, stations[selectedStation].name);

    oled.sendBuffer();

    return;
}

        oled.setFont(u8g2_font_logisoso18_tf);
        drawCentered(32, hora);
    }

    stationScroll.setText(stations[selectedStation].name);
    stationScroll.draw(52);

    if (stationPending)
    {
        oled.setFont(u8g2_font_6x12_tf);
        drawCentered(60, "A selecionar...");
    }

    oled.sendBuffer();
}

void connectStation()
{
    if (selectedStation < 0 || selectedStation >= stationCount)
{
    Serial.printf("[ERROR] Invalid station index: %d\n", selectedStation);
    return;
}

    currentStation = selectedStation; 

    ledManager.setState(LED_TUNING);

    // Limpar toda a informação da estação anterior
    stationName = "";
    streamDescription = "";
    streamTitle = "";
    artist = "";
    song = "";
    showMetadata = false;

    Serial.print("Ligar: ");
Serial.println(stations[currentStation].name);

Serial.println("ANTES stopSong");

audio.stopSong();

Serial.println("DEPOIS stopSong");

// Dá oportunidade à biblioteca para terminar o stream antigo
for (int i = 0; i < 5; i++)
{
    audio.loop();
    delay(20);
}

Serial.println("ANTES connecttohost");

audio.connecttohost(stations[currentStation].url);

Serial.println("DEPOIS connecttohost");

ledManager.green();
}

//==================================================

bool connectWiFi()
{
    ledManager.setState(LED_WIFI);

    WiFi.mode(WIFI_STA);
    WiFi.persistent(false);
    WiFi.setAutoReconnect(true);

    while (WiFi.status() != WL_CONNECTED)
    {
        oled.clearBuffer();

        oled.setFont(u8g2_font_helvB12_tf);
        drawCentered(20, "OpenRadio32");

        oled.setFont(u8g2_font_helvB10_tf);
        drawCentered(44, "WiFi...");

        oled.sendBuffer();

        Serial.println("[WiFi] Connecting...");

        
    
        WiFi.disconnect(true);
        delay(500);

        WiFi.begin(ssid, password);

        unsigned long t0 = millis();

        while ((millis() - t0) < 10000)
        {
            if (WiFi.status() == WL_CONNECTED)
            {
                ledManager.setState(LED_CONNECTED);

                Serial.println("[WiFi] Connected");

                Serial.println("WiFi OK");
                Serial.print("IP: ");
                Serial.println(WiFi.localIP());
                
                return true;
            }

            delay(250);
            Serial.print(".");
        }

        Serial.println();
        Serial.println("[WiFi] Retry");

        oled.clearBuffer();

        oled.setFont(u8g2_font_helvB12_tf);
        drawCentered(20, "OpenRadio32");

        oled.setFont(u8g2_font_helvB10_tf);
        drawCentered(44, "A ligar...");

        oled.sendBuffer();

        delay(2000);
    }

    return false;
}

void splitStreamTitle()
{
    artist = "";
    song = "";

    int p = streamTitle.indexOf(" - ");

    if (p > 0)
    {
        artist = streamTitle.substring(0, p);
        song = streamTitle.substring(p + 3);
    }
    else
    {
        song = streamTitle;
    }
}


void audioInfo(Audio::msg_t m)
{
    Serial.print("[");
    Serial.print(m.s);
    Serial.print("] ");
    Serial.println(m.msg);

    if (strcmp(m.s, "station_name") == 0)
    {
        stationName = m.msg;
    }
    else if (strcmp(m.s, "streamtitle") == 0)
{
    

    streamTitle = m.msg;

    Serial.print("RAW: ");
    Serial.println(streamTitle);

    splitStreamTitle();

    showMetadata = true;
    metadataTimer = millis();

    drawScreen();

    Serial.println();
    Serial.println("========== NOW PLAYING ==========");
    Serial.print("Artist : ");
    Serial.println(artist);
    Serial.print("Song   : ");
    Serial.println(song);
    Serial.println("================================");
}
    else if (strcmp(m.s, "icy_description") == 0)
    {
        streamDescription = m.msg;
    }

    else if (strcmp(m.s, "info") == 0)
    {
    if (strcmp(m.msg, "stream ready") == 0)
    {
        radioServiceOK = true;

        ledManager.setState(LED_PLAYING);
    }
}
}

 
 void rgbOff()
{
    rgb.clear();
    rgb.show();
}

void rgbRed()
{
    rgb.setPixelColor(0, rgb.Color(255, 0, 0));
    rgb.show();
}

void rgbGreen()
{
    rgb.setPixelColor(0, rgb.Color(0, 255, 0));
    rgb.show();
}

void rgbBlue()
{
    rgb.setPixelColor(0, rgb.Color(0, 0, 255));
    rgb.show();
}

void rgbYellow()
{
    rgb.setPixelColor(0, rgb.Color(255, 180, 0));
    rgb.show();
}

void rgbPurple()
{
    rgb.setPixelColor(0, rgb.Color(180, 0, 255));
    rgb.show();
}

void rgbWhite()
{
    rgb.setPixelColor(0, rgb.Color(255, 255, 255));
    rgb.show();
}

void handleStationMode();
void handleVolumePopup();
void handleMetadata();

// ---------- Double Click ----------
unsigned long lastClickTime = 0;
bool waitingSecondClick = false;

const unsigned long DOUBLE_CLICK_TIME = 300;

// ---------- Card Timeout ----------
const unsigned long CARD_TIMEOUT = 10000;

void handleMetadata();
void handleWeather();
void handleMarkets();

void setup()
{
    Serial.begin(115200);
    delay(1000); 
    
    Serial.printf("PSRAM found: %s\n", psramFound() ? "YES" : "NO");
    Serial.printf("PSRAM size : %u\n", ESP.getPsramSize());
    Serial.printf("Free PSRAM : %u\n", ESP.getFreePsram());
    Serial.printf("Free Heap  : %u\n", ESP.getFreeHeap());
    
    Serial.begin(115200);
    delay(500);
    Serial.println("===== OpenRadio32 =====");

    

    rgb.begin();
    ledManager.begin();
    rgb.setBrightness(255);   // Brilho máximo
    rgb.clear();
    rgb.show();

    Wire.begin(SDA_PIN,SCL_PIN);
    oled.begin();
    oled.enableUTF8Print();

    // Nome da estação
stationScroll.begin(&oled);
stationScroll.setFonts(
    u8g2_font_helvB14_tf,
    u8g2_font_helvB10_tf
);

cityScroll.begin(&oled);

cityScroll.setFonts(
    u8g2_font_helvB14_tf,
    u8g2_font_helvB10_tf
);

cityScroll.setArea(42, 68);

stationScroll.setArea(0, 128);

// Artista
artistScroll.begin(&oled);
artistScroll.setFonts(
    u8g2_font_helvB08_tf
);
artistScroll.setArea(0, 128);

// Música
songScroll.begin(&oled);
songScroll.setFonts(
    u8g2_font_6x12_tf
);
songScroll.setArea(0, 128);

// Texto inicial
stationScroll.setText("Teste");

    oled.clearBuffer();

oled.setFont(u8g2_font_helvB12_tf);
drawCentered(20, "OpenRadio32");

oled.setFont(u8g2_font_helvB10_tf);
drawCentered(44, "LIGAR");

oled.sendBuffer();

    encoder.begin(ENC_A, ENC_B, ENC_SW);

    // =========================================================
// Wi-Fi
// =========================================================
connectWiFi();

Serial.println();
Serial.println("WiFi OK");

// =========================================================
// Serviços Internet
// =========================================================
beginWeather();

// Atualiza os dados em segundo plano
lastWeatherUpdate = millis();

bool weatherOK = updateWeather();

weatherServiceOK = updateWeather();

Serial.print("Weather: ");
Serial.println(
    weatherServiceOK ? "OK" : "FAIL"
);

configTzTime(tzInfo, ntpServer);

    audio.setPinout(5,6,7);
    
    audio.forceMono(true);

    Audio::audio_info_callback = audioInfo;

    // Inicializa a memória
    
    prefs.begin("radio", false);

    // LED Bar
    uint8_t ledBar =
    prefs.getUInt("ledBar", 0);

    ledManager.setLedBarEnabled(
    ledBar == 1
    );

    // Lighting Mode
    uint8_t ledMode =
    prefs.getUInt("ledMode", 0);

    ledManager.setMode(
    static_cast<LedMode>(ledMode)
    );

    rotateDisplayCards =
    prefs.getBool("rotateCards", true);

radioDisplayTime =
    prefs.getUInt("radioTime", 15);

informationDisplayTime =
    prefs.getUInt("infoTime", 8);

weatherCardEnabled =
    prefs.getBool("weatherCard", true);

marketsCardEnabled =
    prefs.getBool("marketsCard", true);

// Lê o último volume gravado
volume = prefs.getInt("volume", 12);

Serial.print("Volume carregado = ");
Serial.println(volume);

audio.setVolume(volume);

// Lê a última estação
currentStation = prefs.getInt("station", 0);
selectedStation = currentStation;

// Liga à estação
connectStation();

// Atualiza o OLED
drawScreen();

ledManager.setState(LED_BOOT);

Serial.println("ANTES do WebManager");

webManager.begin();

Serial.println("DEPOIS do WebManager");

}    
void loop()
{
    webManager.loop();
    
    ledManager.update();

    audio.loop();

    handleMarketsUpdate();

    if (displayNeedsRefresh &&
    millis() - displayRefreshTimer >= 33)
{
    displayRefreshTimer = millis();
    displayNeedsRefresh = false;

    drawScreen();
}


    static unsigned long lastVU = 0;

    if (millis() - lastVU > 20)
    {
        lastVU = millis();

        uint16_t vu = audio.getVUlevel();

        uint8_t left  = vu >> 8;
        uint8_t right = vu & 0xFF;

        uint8_t level = (left + right) / 2;

        ledManager.setVU(level);
    }
    
        // Entrar no modo Volume

if (encoder.doublePressed())
{
    Serial.println("Duplo Clique");

    showMetadata = true;
    metadataTimer = millis();

    drawScreen();
}
else if (encoder.pressed())
{
    stationMode = !stationMode;

    volumeTimer = millis();

    if (stationMode)
        Serial.println("Selecionar Estacao");
    else
        Serial.println("Modo Radio");

    drawScreen();
}

    int step = encoder.read();

if(step != 0)
{
    if(stationMode)
    {
        selectedStation += step;

        if(selectedStation < 0)
            selectedStation = stationCount - 1;

        if(selectedStation >= stationCount)
            selectedStation = 0;

        stationPending = true;
        stationChangeTime = millis();
        volumeTimer = millis();

        drawScreen();
    }
    else
    {
        volume += step;

        if(volume < 0)
            volume = 0;

        if(volume > 21)
            volume = 21;

        audio.setVolume(volume);
        prefs.putInt("volume", volume);

        volumePopup = true;
        volumeTimer = millis();

        drawScreen();
    }
}

    if (stationPending && (millis() - stationChangeTime >= 2000))
{
    stationPending = false;
    stationChangeRequested = true;
}

if (stationChangeRequested)
{
    stationChangeRequested = false;

    currentStation = selectedStation;

    prefs.putInt("station", currentStation);

    connectStation();

    drawScreen();
}

    static unsigned long t = 0;

if (millis() - t >= 1000)
{
    t = millis();

    struct tm timeinfo;

    ntpServiceOK =
        getLocalTime(&timeinfo);

    drawScreen();
}
    
    handleStationMode();

handleVolumePopup();

handleMetadata();

if (rotateDisplayCards)
{
    handleWeather();
    handleMarkets();
}

if (millis() - lastWeatherUpdate >= getWeatherUpdateInterval())
{
    lastWeatherUpdate = millis();

    if (updateWeather())
    {
        Serial.println("Weather updated");
    }
}
}

void handleMarkets()
{
    if (!showMarkets)
        return;

    if (millis() - marketTimer >= (informationDisplayTime * 1000UL))
    {
        marketTimer = millis();

        currentMarket++;

        if (currentMarket >= 3)
        {
            currentMarket = 0;
            showMarkets = false;

            radioTimer = millis();

            drawScreen();
            return;
        }

        
        drawScreen();
    }
}
    
    

/*
if (showMetadata)
   {
    drawScreen();
   }
*/


void handleMetadata()
{
    if (showMetadata && millis() - metadataTimer >= CARD_TIMEOUT)
    {
        showMetadata = false;
        drawScreen();
    }
}

void handleWeather()
{
    // Rádio -> Meteorologia ou Markets
if (!showWeather &&
    !showMarkets &&
    millis() - radioTimer >= (radioDisplayTime * 1000UL))
{
    if (weatherCardEnabled)
    {
        Serial.println("Radio -> Weather");

        showWeather = true;
        weatherTimer = millis();
    }
    else if (marketsCardEnabled)
    {
        Serial.println("Radio -> Markets");

        currentMarket = 0;
        marketTimer = millis();

        refreshMarkets();

        showMarkets = true;
    }
    else
    {
        radioTimer = millis();
    }

    drawScreen();
    return;
}

// Meteorologia -> Markets ou Rádio
if (showWeather &&
    millis() - weatherTimer >= (informationDisplayTime * 1000UL))
{
    showWeather = false;

    if (marketsCardEnabled)
    {
        Serial.println("Weather -> Markets");

        currentMarket = 0;
        marketTimer = millis();

        refreshMarkets();

        showMarkets = true;
    }
    else
    {
        Serial.println("Weather -> Radio");

        radioTimer = millis();
    }

    drawScreen();
}
}

void audio_info(const char *info)
{
    Serial.print("INFO: ");
    Serial.println(info);

    String txt = info;

    if (txt.startsWith("icy-genre:"))
    {
        stationGenre = txt.substring(10);
        stationGenre.trim();

        Serial.print("Genre: ");
        Serial.println(stationGenre);
    }
}

void handleVolumePopup()
{
    if (volumePopup && (millis() - volumeTimer > 3000))
    {
        volumePopup = false;
        drawScreen();
    }
}

void handleStationMode()
{
    if (stationMode && (millis() - volumeTimer > 3000))
    {
        stationMode = false;
        drawScreen();
    }
}

void audio_showstreamtitle(const char *info)
{
    Serial.print("TITLE: ");
    Serial.println(info);
}

void audio_bitrate(const char *info)
{
    Serial.print("BITRATE: ");
    Serial.println(info);
}
