#include "WifiManager.h"

#include <WiFi.h>
#include <Preferences.h>
#include <ESPAsyncWebServer.h>

#include "PreferenceKeys.h"

extern void drawCentered(int y, const char *txt);

AsyncWebServer wifiServer(80);

WifiManager wifiManager;


// ==========================================================
// Wi-Fi Preferences
// ==========================================================

static Preferences wifiPrefs;

static String wifiSSID;
static String wifiPassword;


// ==========================================================
// HTML
// ==========================================================

static String htmlEscape(const String &text)
{
    String result = text;

    result.replace("&", "&amp;");
    result.replace("<", "&lt;");
    result.replace(">", "&gt;");
    result.replace("\"", "&quot;");
    result.replace("'", "&#39;");

    return result;
}


static String buildConfigPage(const String &apName)
{
    const int MAX_NETWORKS = 32;

    String ssids[MAX_NETWORKS];
    int rssis[MAX_NETWORKS];

    int networkCount = WiFi.scanNetworks();
    int uniqueCount = 0;

    // ======================================================
    // Construir lista única de SSIDs
    // ======================================================

    for (int i = 0; i < networkCount; i++)
    {
        String currentSSID = WiFi.SSID(i);
        int currentRSSI = WiFi.RSSI(i);

        // Ignorar redes sem nome
        if (currentSSID.length() == 0)
            continue;

        int existing = -1;

        for (int j = 0; j < uniqueCount; j++)
        {
            if (ssids[j] == currentSSID)
            {
                existing = j;
                break;
            }
        }

        if (existing >= 0)
        {
            // Mesmo SSID encontrado novamente.
            // Guardar apenas o sinal mais forte.
            if (currentRSSI > rssis[existing])
            {
                rssis[existing] = currentRSSI;
            }
        }
        else if (uniqueCount < MAX_NETWORKS)
        {
            ssids[uniqueCount] = currentSSID;
            rssis[uniqueCount] = currentRSSI;
            uniqueCount++;
        }
    }

    // ======================================================
    // Ordenar por sinal: mais forte → mais fraco
    // ======================================================

    for (int i = 0; i < uniqueCount - 1; i++)
    {
        for (int j = i + 1; j < uniqueCount; j++)
        {
            if (rssis[j] > rssis[i])
            {
                String tempSSID = ssids[i];
                ssids[i] = ssids[j];
                ssids[j] = tempSSID;

                int tempRSSI = rssis[i];
                rssis[i] = rssis[j];
                rssis[j] = tempRSSI;
            }
        }
    }

    // ======================================================
    // Página HTML
    // ======================================================

    String html;

    html.reserve(9000);

    html += F(
        "<!DOCTYPE html>"
        "<html lang='pt'>"
        "<head>"
        "<meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width,initial-scale=1'>"
        "<title>OpenRadio32 - Configuração Wi-Fi</title>"

        "<style>"

        "*{box-sizing:border-box}"

        "html,body{"
        "margin:0;"
        "padding:0;"
        "min-height:100%;"
        "}"

        "body{"
        "font-family:Arial,sans-serif;"
        "background:#101216;"
        "color:#f2f2f2;"
        "min-height:100vh;"
        "display:flex;"
        "align-items:center;"
        "justify-content:center;"
        "padding:14px;"
        "}"

        ".card{"
        "width:100%;"
        "max-width:680px;"
        "background:#1b1e24;"
        "border:1px solid #30343d;"
        "border-radius:20px;"
        "padding:32px;"
        "box-shadow:0 20px 50px rgba(0,0,0,.45);"
        "}"

        ".logo{"
        "font-size:32px;"
        "font-weight:bold;"
        "margin-bottom:5px;"
        "}"

        ".subtitle{"
        "font-size:18px;"
        "color:#aeb4bf;"
        "margin-bottom:26px;"
        "}"

        ".notice{"
        "background:#252a32;"
        "border-left:5px solid #4da3ff;"
        "padding:18px;"
        "border-radius:10px;"
        "margin-bottom:26px;"
        "font-size:16px;"
        "line-height:1.55;"
        "}"

        "label{"
        "display:block;"
        "margin:20px 0 9px;"
        "font-size:16px;"
        "font-weight:bold;"
        "}"

        "select,input{"
        "width:100%;"
        "padding:15px;"
        "min-height:52px;"
        "border-radius:10px;"
        "border:1px solid #414753;"
        "background:#111318;"
        "color:#fff;"
        "font-size:17px;"
        "}"

        "select{"
        "cursor:pointer;"
        "}"

        "input::placeholder{"
        "color:#777d88;"
        "}"

        "button{"
        "width:100%;"
        "margin-top:28px;"
        "padding:16px;"
        "min-height:54px;"
        "border:0;"
        "border-radius:10px;"
        "background:#4da3ff;"
        "color:#fff;"
        "font-size:17px;"
        "font-weight:bold;"
        "cursor:pointer;"
        "}"

        "button:active{"
        "transform:scale(.99);"
        "}"

        ".info{"
        "margin-top:22px;"
        "font-size:14px;"
        "color:#969daa;"
        "line-height:1.7;"
        "}"

        ".info strong{"
        "color:#d8dce3;"
        "}"

        "@media(max-width:600px){"

        "body{"
        "padding:8px;"
        "align-items:center;"
        "}"

        ".card{"
        "padding:24px 20px;"
        "border-radius:16px;"
        "}"

        ".logo{"
        "font-size:28px;"
        "}"

        ".subtitle{"
        "font-size:17px;"
        "}"

        ".notice{"
        "padding:15px;"
        "font-size:15px;"
        "}"

        "select,input{"
        "font-size:16px;"
        "min-height:50px;"
        "}"

        "button{"
        "font-size:16px;"
        "}"

        "}"

        "</style>"
        "</head>"

        "<body>"

        "<div class='card'>"

        "<div class='logo'>OpenRadio32</div>"

        "<div class='subtitle'>"
        "Configuração inicial"
        "</div>"

        "<div class='notice'>"
        "<strong>Primeiro acesso</strong><br>"
        "O OpenRadio32 ainda não tem uma rede Wi-Fi configurada."
        "<br><br>"
        "Escolha a sua rede, introduza a password e carregue em "
        "<strong>Guardar e reiniciar</strong>."
        "</div>"

        "<form method='POST' action='/save'>"

        "<label for='ssid'>Rede Wi-Fi</label>"

        "<select id='ssid' name='ssid'>"
    );

    // ======================================================
    // Lista de redes únicas
    // ======================================================

    if (uniqueCount == 0)
    {
        html +=
            "<option value=''>Nenhuma rede encontrada</option>";
    }
    else
    {
        for (int i = 0; i < uniqueCount; i++)
        {
            html += "<option value='";
            html += htmlEscape(ssids[i]);
            html += "'>";

            html += htmlEscape(ssids[i]);

            html += " (";
            html += String(rssis[i]);
            html += " dBm)";

            html += "</option>";
        }
    }

    html += F(
        "</select>"

        "<label for='password'>"
        "Password Wi-Fi"
        "</label>"

        "<input "
        "id='password' "
        "name='password' "
        "type='text' "
        "autocomplete='off' "
        "placeholder='Introduza a password'>"

        "<button type='submit'>"
        "Guardar e reiniciar"
        "</button>"

        "</form>"

        "<div class='info'>"
        "Rede de configuração: <strong>"
    );

    html += htmlEscape(apName);

    html += F(
        "</strong><br>"
        "Endereço de configuração: <strong>"
        "192.168.4.1"
        "</strong>"
        "</div>"

        "</div>"
        "</body>"
        "</html>"
    );

    WiFi.scanDelete();

    return html;
}


// ==========================================================
// BEGIN
// ==========================================================

bool WifiManager::begin()
{
    Serial.println();
    Serial.println("========================================");
    Serial.println("          OpenRadio32 Wi-Fi");
    Serial.println("========================================");

    if (!loadCredentials())
    {
        Serial.println("[WiFi] Nenhuma credencial configurada.");
        Serial.println("[WiFi] Iniciar First Run...");

        startAccessPoint();

        return false;
    }

    Serial.println("[WiFi] Credenciais encontradas.");

    if (connectToWiFi())
    {
        return true;
    }

    Serial.println("[WiFi] Não foi possível ligar.");

    return false;
}


// ==========================================================
// LOAD CREDENTIALS
// ==========================================================

bool WifiManager::loadCredentials()
{
    wifiPrefs.begin("wifi", true);

    wifiSSID =
        wifiPrefs.getString(PREF_WIFI_SSID, "");

    wifiPassword =
        wifiPrefs.getString(PREF_WIFI_PASSWORD, "");

    wifiPrefs.end();

    wifiSSID.trim();

    if (wifiSSID.length() == 0)
        return false;

    return true;
}


// ==========================================================
// NORMAL Wi-Fi CONNECTION
// ==========================================================

bool WifiManager::connectToWiFi()
{
    Serial.print("[WiFi] Rede: ");
    Serial.println(wifiSSID);

    WiFi.mode(WIFI_STA);

    WiFi.persistent(false);
    WiFi.setAutoReconnect(true);

    WiFi.disconnect(true);
    delay(300);

    WiFi.begin(
        wifiSSID.c_str(),
        wifiPassword.c_str()
    );

    unsigned long start = millis();

    while (millis() - start < 15000)
    {
        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.println();
            Serial.println("[WiFi] Ligado!");
            Serial.print("[WiFi] IP: ");
            Serial.println(WiFi.localIP());

            return true;
        }

        delay(250);

        Serial.print(".");
    }

    Serial.println();
    Serial.println("[WiFi] Timeout.");

    WiFi.disconnect(true);

    return false;
}


// ==========================================================
// ACCESS POINT
// ==========================================================

void WifiManager::startAccessPoint()
{
    uint64_t mac = ESP.getEfuseMac();

    char suffix[5];

    snprintf(
        suffix,
        sizeof(suffix),
        "%04X",
        (uint16_t)(mac & 0xFFFF)
    );

    apName = "OpenRadio32-";
    apName += suffix;

    Serial.println();
    Serial.println("========================================");
    Serial.println("       OpenRadio32 FIRST RUN");
    Serial.println("========================================");

    Serial.print("[WiFi] AP: ");
    Serial.println(apName);

    WiFi.mode(WIFI_AP);

    WiFi.softAP(
        apName.c_str()
    );

    IPAddress ip =
        WiFi.softAPIP();

    Serial.print("[WiFi] AP IP: ");
    Serial.println(ip);

    configMode = true;

    setupConfigServer();

    Serial.println("[WiFi] Configuração disponível em:");
    Serial.println("http://192.168.4.1");
}


// ==========================================================
// CONFIGURATION SERVER
// ==========================================================

void WifiManager::setupConfigServer()
{
    wifiServer.on(
        "/",
        HTTP_GET,
        [](AsyncWebServerRequest *request)
        {
            request->send(
                 200,
                "text/html; charset=utf-8",
                buildConfigPage(wifiManager.getAPName())
            );
        }
    );


    wifiServer.on(
        "/save",
        HTTP_POST,
        [](AsyncWebServerRequest *request)
        {
            if (!request->hasParam("ssid", true))
            {
                request->send(
                    400,
                    "text/plain",
                    "SSID em falta."
                );

                return;
            }

            String newSSID =
                request->getParam(
                    "ssid",
                    true
                )->value();

            String newPassword;

            if (request->hasParam("password", true))
            {
                newPassword =
                    request->getParam(
                        "password",
                        true
                    )->value();
            }

            newSSID.trim();

            if (newSSID.length() == 0)
            {
                request->send(
                    400,
                    "text/plain",
                    "SSID inválido."
                );

                return;
            }

            Serial.println();
            Serial.println("[WiFi] Nova configuração recebida.");

            Serial.print("[WiFi] SSID: ");
            Serial.println(newSSID);

            wifiPrefs.begin(
                "wifi",
                false
            );

            wifiPrefs.putString(
                PREF_WIFI_SSID,
                newSSID
            );

            wifiPrefs.putString(
                PREF_WIFI_PASSWORD,
                newPassword
            );

            wifiPrefs.end();

            String html;

            html += F(
                "<!DOCTYPE html>"
                "<html lang='pt'>"
                "<head>"
                "<meta charset='UTF-8'>"
                "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                "<title>OpenRadio32</title>"
                "<style>"
                "body{"
                "font-family:Arial;"
                "background:#101216;"
                "color:white;"
                "display:flex;"
                "align-items:center;"
                "justify-content:center;"
                "min-height:100vh;"
                "margin:0"
                "}"
                ".card{"
                "background:#1b1e24;"
                "padding:30px;"
                "border-radius:18px;"
                "max-width:450px;"
                "text-align:center"
                "}"
                "</style>"
                "</head>"
                "<body>"
                "<div class='card'>"
                "<h2>Configuração guardada</h2>"
                "<p>"
                "As credenciais Wi-Fi foram guardadas."
                "</p>"
                "<p>"
                "O OpenRadio32 vai reiniciar agora."
                "</p>"
                "</div>"
                "</body>"
                "</html>"
            );

            request->send(
                200,
                "text/html; charset=utf-8",
                html
            );

            

            Serial.println(
                "[WiFi] Credenciais guardadas."
            );

            delay(1500);

            ESP.restart();
        }
    );


    wifiServer.onNotFound(
        [](AsyncWebServerRequest *request)
        {
            request->redirect("/");
        }
    );


    wifiServer.begin();

    Serial.println(
        "[WiFi] Config server iniciado."
    );
}


// ==========================================================
// LOOP
// ==========================================================

void WifiManager::loop()
{
    // O servidor Async trabalha sozinho.
}


// ==========================================================
// STATUS
// ==========================================================

bool WifiManager::isConfigured() const
{
    return !configMode;
}


bool WifiManager::isConnected() const
{
    return WiFi.status() == WL_CONNECTED;
}

String WifiManager::getAPName() const
{
    return apName;
}