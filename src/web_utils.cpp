/* Copyright (C) 2026 Ricardo Guzman - CA2RXU
 *
 * This file is part of LoRa APRS Tracker.
 *
 * LoRa APRS Tracker is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * LoRa APRS Tracker is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with LoRa APRS Tracker. If not, see <https://www.gnu.org/licenses/>.
 */

#include <ArduinoJson.h>
#include "configuration.h"
#include "sat_config.h"
#include "sat_utils.h"
#ifdef HAS_SA868
#include "tx_unlock.h"
#endif
#include "rotor_follow.h"
#include "board_pinout.h"
#include "lora_utils.h"
#include "gps_utils.h"
#include "web_utils.h"
#include "ble_control.h"
#include "board_pins.h"
#include "display.h"
#include "utils.h"
#include "fw_update.h"
#include "iaru_auto.h"
#include "keypad_fh2.h"
#include "fm_core.h"
#include "net_wx.h"
#include "mtcheck.h"
#include "ais_vessel.h"
#include "wspr.h"

extern Configuration               Config;
extern String                      versionNumber;

extern const char web_index_html[] asm("_binary_data_embed_index_html_gz_start");
extern const char web_index_html_end[] asm("_binary_data_embed_index_html_gz_end");
extern const size_t web_index_html_len = web_index_html_end - web_index_html;

// Iconos APRS a color de la pagina (tres hojas PNG de 64 colores: tabla primaria, alternativa y superposiciones)
#define EMBED_PNG(n) \
    extern const unsigned char sym##n##_data[] asm("_binary_data_embed_aprs_symbols_24_" #n "_png_gz_start"); \
    extern const unsigned char sym##n##_data_end[] asm("_binary_data_embed_aprs_symbols_24_" #n "_png_gz_end");
EMBED_PNG(0)
EMBED_PNG(1)
EMBED_PNG(2)

// Declare external symbols for the embedded image data
extern const unsigned char favicon_data[] asm("_binary_data_embed_favicon_png_gz_start");
extern const unsigned char favicon_data_end[] asm("_binary_data_embed_favicon_png_gz_end");
extern const size_t favicon_data_len = favicon_data_end - favicon_data;

namespace WEB_Utils {

    AsyncWebServer server(80);

    void handleNotFound(AsyncWebServerRequest *request) {
        AsyncWebServerResponse *response = request->beginResponse(404, "text/plain", "Not found");
        response->addHeader("Cache-Control", "max-age=3600");
        request->send(response);
    }

    void handleStatus(AsyncWebServerRequest *request) {
        request->send(200, "text/plain", "OK");
    }

    // Version del firmware para la cabecera y el apartado About de la WebUI (una sola fuente: versionNumber)
    void handleVersion(AsyncWebServerRequest *request) {
        request->send(200, "text/plain", versionNumber);
    }

    // Informacion del receptor GNSS para la seccion GPS de la WebUI
    void handleGpsInfo(AsyncWebServerRequest *request) {
        const uint8_t module = GPS_Utils::gpsModule();
        String json = "{\"configurable\":";
        json += GPS_Utils::gpsConfigurable() ? "true" : "false";
        json += ",\"module\":";
        json += String((int)module);                                  // 0 sin respuesta o sin configurar, 1 u-blox (UBX), 2 NMEA sin UBX (CASIC: L76K u otro), 3 Unicore UC6580
        if (GPS_Utils::gpsModuleRemembered()) json += ",\"remembered\":true";      // detectado en un arranque anterior (GPS aun sin arrancar)
        json += ",\"antenna\":";
        json += String((int)GPS_Utils::antennaStatus());              // L76K: 0 desconocido, 1 OK, 2 abierta, 3 cortocircuito
        if (GPS_Utils::hasLastPosition()) {                           // tema automatico de la WebUI (salida y puesta del sol): 2 decimales bastan
            json += ",\"lat\":" + String(GPS_Utils::getLastLat(), 2) + ",\"lon\":" + String(GPS_Utils::getLastLng(), 2);
        }
        json += "}";
        request->send(200, "application/json", json);
    }

    // Lectura del pin ADC del teclado FH-2 (calibracion desde la WebUI)
    void handleKeypad(AsyncWebServerRequest *request) {
        const int pin = request->hasParam("pin") ? request->getParam("pin")->value().toInt() : -1;
        String json;
        if (FH2::adcPinOk(pin)) json = "{\"ok\":true,\"mv\":" + String(FH2::readMv(pin)) + "}";
        else                    json = "{\"ok\":false}";
        AsyncWebServerResponse *response = request->beginResponse(200, "application/json", json);
        response->addHeader("Cache-Control", "no-store");
        request->send(response);
    }

    void handleHome(AsyncWebServerRequest *request) {

        AsyncWebServerResponse *response = request->beginResponse(200, "text/html", (const uint8_t*)web_index_html, web_index_html_len);
        response->addHeader("Content-Encoding", "gzip");
        request->send(response);
    }

    void handleFavicon(AsyncWebServerRequest *request) {
        AsyncWebServerResponse *response = request->beginResponse(200, "image/png", (const uint8_t*)favicon_data, favicon_data_len);
        response->addHeader("Content-Encoding", "gzip");
        request->send(response);
    }

    void handleReadConfiguration(AsyncWebServerRequest *request) {
        // Se envia el fichero en streaming: la configuracion ocupa varios KB y montarla en un String caracter a caracter fragmentaba el heap
        if (!SPIFFS.exists("/tracker_conf.json")) {
            request->send(404, "application/json", "{}");
            return;
        }
        AsyncWebServerResponse *response = request->beginResponse(SPIFFS, "/tracker_conf.json", "application/json");
        response->addHeader("Cache-Control", "no-store");
        request->send(response);
    }

    void handleReceivedPackets(AsyncWebServerRequest *request) {
        JsonDocument data;

        String buffer;

        serializeJson(data, buffer);

        request->send(200, "application/json", buffer);
    }

    // Guardado de la configuracion entera en JSON (WebUI v2, EA7JRS): POST /api/config con el mismo documento que da
    // GET /configuration.json. Se junta el cuerpo, se comprueba que es un JSON con perfiles de baliza y de radio, y el bucle
    // principal lo guarda con saveConfigText() (guardado seguro) y reinicia. Al arrancar, readFile() valida y acota cada valor.
    static String        rawConfig;
    static volatile bool rawPending = false;
    static bool          rawBroken  = false;

    void handleRawConfigBody(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
        if (index == 0) { rawConfig = ""; rawBroken = (total < 2 || total > 60000 || rawPending); if (!rawBroken) rawConfig.reserve(total); }
        if (rawBroken) return;
        if (!rawConfig.concat((const char*)data, len)) rawBroken = true;
    }

    void handleRawConfigDone(AsyncWebServerRequest *request) {
        bool ok = !rawBroken && rawConfig.length() > 1;
        if (ok) {
            JsonDocument filter;
            filter["beacons"][0]["callsign"] = true;
            filter["lora"][0]["frequency"]   = true;
            JsonDocument probe;
            ok = !deserializeJson(probe, rawConfig, DeserializationOption::Filter(filter)) &&
                 probe["beacons"].is<JsonArray>() && probe["beacons"].size() > 0 &&
                 probe["lora"].is<JsonArray>()    && probe["lora"].size() > 0;
        }
        if (!ok) { rawConfig = ""; request->send(400, "text/plain", "bad config"); return; }
        request->send(200, "text/plain", "ok");
        rawPending = true;
    }

    void loop() {
        if (rawPending) {
            delay(300);                                     // que salga la respuesta al navegador
            const bool ok = Config.saveConfigText(rawConfig);
            consoleLog("WebUI: JSON configuration %s (%u bytes)", ok ? "saved" : "NOT SAVED", (unsigned)rawConfig.length());
            rawConfig  = "";
            rawPending = false;
            if (ok) { displayToggle(false); delay(300); ESP.restart(); }
            displayShow("CONFIG", "", "Error: the settings", "were not saved", "(memory full?)", "", 4000);
        }
    }

    void handleAction(AsyncWebServerRequest *request) {
        String type = request->getParam("type", false)->value();

        if (type == "send-beacon") {
            //lastBeaconTx = 0;

            request->send(200, "text/plain", "Beacon will be sent in a while");
        } else if (type == "iaru-detect") {                  // region IARU segun el GPS, bajo peticion: lo evalua el bucle principal
            IARU_Auto::request();
            AsyncWebServerResponse *r = request->beginResponse(200, "application/json", IARU_Auto::json());
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        } else if (type == "reboot") {
            displayToggle(false);
            ESP.restart();
        } else {
            request->send(404, "text/plain", "Not Found");
        }
    }

    static void sendSheet(AsyncWebServerRequest *request, const unsigned char* data, const unsigned char* end) {
        AsyncWebServerResponse *response = request->beginResponse(200, "image/png", (const uint8_t*)data, (size_t)(end - data));
        response->addHeader("Content-Encoding", "gzip");
        response->addHeader("Cache-Control", "max-age=86400");
        request->send(response);
    }

    void setup() {
        server.on("/", HTTP_GET, handleHome);
        server.on("/status", HTTP_GET, handleStatus);
        server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request) {    // estado del equipo en JSON (el mismo que por KISS WiFi)
            AsyncWebServerResponse *r = request->beginResponse(200, "application/json", BLE_Control::statusJson());
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        server.on("/version", HTTP_GET, handleVersion);
        server.on("/gpsinfo", HTTP_GET, handleGpsInfo);
        server.on("/api/keypad", HTTP_GET, handleKeypad);
        //server.on("/received-packets.json", HTTP_GET, handleReceivedPackets);
        server.on("/configuration.json", HTTP_GET, handleReadConfiguration);
        server.on("/api/config", HTTP_POST, handleRawConfigDone, nullptr, handleRawConfigBody);      // configuracion entera en JSON (WebUI v2)
        server.on("/action", HTTP_POST, handleAction);
        server.on("/aprs-symbols-24-0.png", HTTP_GET, [](AsyncWebServerRequest *request) { sendSheet(request, sym0_data, sym0_data_end); });
        server.on("/aprs-symbols-24-1.png", HTTP_GET, [](AsyncWebServerRequest *request) { sendSheet(request, sym1_data, sym1_data_end); });
        server.on("/aprs-symbols-24-2.png", HTTP_GET, [](AsyncWebServerRequest *request) { sendSheet(request, sym2_data, sym2_data_end); });
        server.on("/favicon.png", HTTP_GET, handleFavicon);

        server.on("/api/pins", HTTP_GET, [](AsyncWebServerRequest *request) {      // GPIO ocupados por la placa (WebUI: guia de pines)
            AsyncWebServerResponse *r = request->beginResponse(200, "application/json", BOARD_PINS::json());
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        server.on("/api/iaru", HTTP_GET, [](AsyncWebServerRequest *request) {      // region IARU automatica: estado (modo, fix GPS, region detectada)
            AsyncWebServerResponse *r = request->beginResponse(200, "application/json", IARU_Auto::json());
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        // Archivo de satelites (modo SAT) por WiFi: estado y subida (lo baja el navegador de internet, filtrado por grupos, o se elige un archivo)
        #ifdef HAS_SA868
        // T-TWR: desbloqueo del rango de emision con el codigo de este equipo (code) o vuelta a las bandas de aficionado (lock=1)
        server.on("/api/txunlock", HTTP_POST, [](AsyncWebServerRequest *request) {
            bool ok = true; const char* why = "";
            if (request->hasParam("lock", true)) TX_Unlock::lock();
            else ok = TX_Unlock::tryUnlock(request->hasParam("code", true) ? request->getParam("code", true)->value().c_str() : "", &why);
            String out = String("{\"ok\":") + (ok ? "true" : "false") + ",\"unlocked\":" + (TX_Unlock::unlocked() ? "true" : "false") + ",\"msg\":\"" + why + "\"}";
            AsyncWebServerResponse *r = request->beginResponse(ok ? 200 : 400, "application/json", out);
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        #endif
        // Tiempo de internet: lo baja el navegador de la WebUI (OpenWeatherMap / IQAir) y lo manda aqui (d = JSON de la orden "wxnet")
        server.on("/api/wxnet", HTTP_GET, [](AsyncWebServerRequest *request) {
            JsonDocument doc;
            NET_WX::Data d;
            if (NET_WX::get(d)) {
                doc["src"] = d.src; doc["pl"] = d.place; doc["ds"] = d.desc;
                if (d.hasT) doc["t"] = d.tempC;
                if (d.hasH) doc["h"] = d.humidity;
                if (d.hasP) doc["p"] = d.pressureHpa;
                if (d.hasWind) doc["ws"] = d.windMs;
                if (d.hasGust) doc["wg"] = d.gustMs;
                if (d.windDeg >= 0) doc["wd"] = d.windDeg;
                if (d.hasRain) doc["r"] = d.rainMmH;
                if (d.hasClouds) doc["cl"] = d.clouds;
                if (d.aqiOwm > 0) doc["aq"] = d.aqiOwm;
                if (d.aqiUs >= 0) doc["aqus"] = d.aqiUs;
                if (d.pollutant[0]) doc["mp"] = d.pollutant;
                if (d.hasPm25) doc["pm25"] = d.pm25;
                if (d.hasPm10) doc["pm10"] = d.pm10;
                doc["age"] = NET_WX::ageS();
                char fc[20]; float d3 = NAN;
                if (NET_WX::forecast(fc, sizeof(fc), &d3)) { doc["fc"] = fc; if (d3 == d3) doc["d3"] = roundf(d3 * 10.0f) / 10.0f; }
            }
            if (GPS_Utils::hasLastPosition()) { doc["lat"] = roundf(GPS_Utils::getLastLat() * 100.0f) / 100.0f; doc["lon"] = roundf(GPS_Utils::getLastLng() * 100.0f) / 100.0f; }
            String out; serializeJson(doc, out);
            AsyncWebServerResponse *r = request->beginResponse(200, "application/json", out);
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        server.on("/api/wxnet", HTTP_POST, [](AsyncWebServerRequest *request) {
            JsonDocument doc;
            NET_WX::Data d;
            const bool ok = request->hasParam("d", true) && !deserializeJson(doc, request->getParam("d", true)->value()) && NET_WX::fromJson(doc, d);
            if (ok) NET_WX::apply(d);
            AsyncWebServerResponse *r = request->beginResponse(ok ? 200 : 400, "application/json", ok ? "{\"ok\":true}" : "{\"ok\":false}");
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        server.on("/api/satdata", HTTP_GET, [](AsyncWebServerRequest *request) {
            AsyncWebServerResponse *r = request->beginResponse(200, "application/json", SAT_Utils::statusJson());
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        });
        server.on("/api/satdata", HTTP_POST, [](AsyncWebServerRequest *request) {
            const bool ok = SAT_Utils::updateState() != SAT_Utils::UPD_ERROR;
            String out = String("{\"ok\":") + (ok ? "true" : "false") + ",\"msg\":\"" + SAT_Utils::updateMessage() + "\"}";
            AsyncWebServerResponse *r = request->beginResponse(ok ? 200 : 400, "application/json", out);
            r->addHeader("Cache-Control", "no-store");
            request->send(r);
        }, [](AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final) {
            (void)request; (void)filename;
            static bool good = false;
            if (index == 0) good = SAT_Utils::dataBegin(0);
            if (good && len) good = SAT_Utils::dataChunk((const char*)data, len);
            if (good && final) SAT_Utils::dataEndLater();
        });
        FW_Update::registerRoutes(server);

        server.onNotFound(handleNotFound);

        server.begin();
    }

}