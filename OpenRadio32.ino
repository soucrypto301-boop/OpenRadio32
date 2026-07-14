
#include <WiFi.h>
#include <Audio.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <time.h>
#include <Preferences.h>

#include "Stations.h"
#include "EncoderManager.h"

#include <Adafruit_NeoPixel.h>

#include "LedManager.h"

#include "ScrollManager.h"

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

ScrollManager scrollManager;

//--------------- Audio ----------------

Audio audio;
Preferences prefs;

int currentStation = 0;
int selectedStation = 0;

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
unsigned long metadataTimer = 0;

unsigned long volumeTimer = 0;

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
    int w = oled.getUTF8Width(txt);

    if (w <= 128)
    {
        drawCentered(y, txt);
        return;
    }

    // Scroll (a implementar no próximo passo)
    oled.drawUTF8(0, y, txt);
}

void drawNowPlaying()
{
    oled.clearBuffer();

    oled.setFont(u8g2_font_helvB10_tf);
    drawCentered(14, "EMISSAO");

    if (!artist.isEmpty() || !song.isEmpty())
    {
        oled.setFont(u8g2_font_helvB08_tf);
        drawSmartText(34, artist.c_str());

        oled.setFont(u8g2_font_6x12_tf);
        drawSmartText(56, song.c_str());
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

void drawScreen()
{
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

    scrollManager.setText(stations[selectedStation].name);
    scrollManager.draw(52);

    if (stationPending)
    {
        oled.setFont(u8g2_font_6x12_tf);
        drawCentered(60, "A selecionar...");
    }

    oled.sendBuffer();
}

void connectStation()
{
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

    audio.connecttohost(stations[currentStation].url);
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



void setup()
{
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

    scrollManager.begin(&oled);
    scrollManager.setFonts(
    u8g2_font_helvB14_tf,
    u8g2_font_helvB10_tf
);

    scrollManager.setArea(0, 128);

    scrollManager.setText("Teste");

    oled.clearBuffer();

oled.setFont(u8g2_font_helvB12_tf);
drawCentered(20, "OpenRadio32");

oled.setFont(u8g2_font_helvB10_tf);
drawCentered(44, "LIGAR");

oled.sendBuffer();

    encoder.begin(ENC_A, ENC_B, ENC_SW);

    connectWiFi();

    Serial.println();
    Serial.println("WiFi OK");

    configTzTime(tzInfo, ntpServer);

    audio.setPinout(5,6,7);
    
    audio.forceMono(true);

    Audio::audio_info_callback = audioInfo;

    // Inicializa a memória
    
    prefs.begin("radio", false);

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

// ---------- Double Click ----------
unsigned long lastClickTime = 0;
bool waitingSecondClick = false;

const unsigned long DOUBLE_CLICK_TIME = 300;

ledManager.setState(LED_BOOT);

}    
void loop()
{
    //ledManager.update();

    audio.loop();

    static unsigned long lastVU = 0;

    if (millis() - lastVU > 250)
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

    if(stationPending && (millis() - stationChangeTime >= 2000))
{
    stationPending = false;

    // A estação escolhida passa a ser a atual
    currentStation = selectedStation;

    // Guarda na memória
    prefs.putInt("station", currentStation);

    connectStation();
    drawScreen();
}

    static unsigned long t = 0;
    if(millis() - t >= 1000)
    {
        t = millis();
        drawScreen();
    }
    if (stationMode && (millis() - volumeTimer > 3000))
{
    stationMode = false;
    drawScreen();
}
if (volumePopup && (millis() - volumeTimer > 3000))
{
    volumePopup = false;
    drawScreen();
}

if (showMetadata && millis() - metadataTimer >= 5000)
{
    showMetadata = false;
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
