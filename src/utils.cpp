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

#include <APRSPacketLib.h>
#include <logger.h>
#include <Wire.h>
#include <Preferences.h>
#include "configuration.h"
#include "board_pinout.h"
#include "lora_utils.h"
#include "display.h"
#include "utils.h"
#include "notification_utils.h"
#include "aprs_tocall.h"
#include "battery_utils.h"
#ifdef HAS_APRS_PAGES
    #include "pages_utils.h"
#endif

extern Beacon                   *currentBeacon;
extern Configuration            Config;
extern String                   versionNumber;
extern logging::Logger          logger;

extern uint32_t                 lastTx;
extern uint32_t                 lastTxTime;

extern bool                     displayEcoMode;
extern uint32_t                 displayTime;
extern bool                     displayState;
extern int                      menuDisplay;
extern String                   versionDate;
extern bool                     flashlight;
extern bool                     sosActive;

extern bool                     statusUpdate;

uint32_t    statusTime          = millis();
uint8_t     wxModuleAddress     = 0x00;
uint8_t     keyboardAddress     = 0x00;
uint8_t     touchModuleAddress  = 0x00;


namespace Utils {

    static char locator[11];    // letterize and getMaidenheadLocator functions are Copyright (c) 2021 Mateusz Salwach - MIT License

    static char letterize(int x) {
        return (char) x + 65;
    }

    char *getMaidenheadLocator(double lat, double lon, uint8_t size) {
        double LON_F[]={20,2.0,0.083333,0.008333,0.0003472083333333333};
        double LAT_F[]={10,1.0,0.0416665,0.004166,0.0001735833333333333};
        int i;
        lon += 180;
        lat += 90;

        if (size <= 0 || size > 10) size = 6;
        size/=2; size*=2;

        for (i = 0; i < size/2; i++) {
            if (i % 2 == 1) {
                locator[i*2] = (char) (lon/LON_F[i] + '0');
                locator[i*2+1] = (char) (lat/LAT_F[i] + '0');
            } else {
                locator[i*2] = letterize((int) (lon/LON_F[i]));
                locator[i*2+1] = letterize((int) (lat/LAT_F[i]));
            }
            lon = fmod(lon, LON_F[i]);
            lat = fmod(lat, LAT_F[i]);
        }
        locator[i*2]=0;
        return locator;
    }

    static String padding(unsigned int number, unsigned int width) {
        String result;
        String num(number);
        if (num.length() > width) width = num.length();
        for (unsigned int i = 0; i < width - num.length(); i++) {
            result.concat('0');
        }
        result.concat(num);
        return result;
    }

    String createDateString(time_t t) {
        String dateString = padding(year(t), 4);
        dateString += "-";
        dateString += padding(month(t), 2);
        dateString += "-";
        dateString += padding(day(t), 2);
        return dateString;
    }

    String createTimeString(time_t t) {
        String timeString = padding(hour(t), 2);
        timeString += ":";
        timeString += padding(minute(t), 2);
        timeString += ":";
        timeString += padding(second(t), 2);
        return timeString;
    }

    // Estado propio (EA7JRS, 5.4.9; ampliado en la 5.5.8): con el campo Status vacio se anuncia SIEMPRE «APRS LoRa+ <version>»,
    // para que aprs.fi muestre el firmware instalado (antes no mandaba nada y se quedaba el ultimo estado de otro firmware).
    // Con un Status propio escrito, la version se anuncia AL MENOS UNA VEZ por version e indicativo y el resto del tiempo sale
    // el Status propio. «ownStatusPending» dice si esa version aun no se anuncio para este indicativo; lo ya anunciado se apunta
    // en la NVS («alpst» / «sent» = «5.5.8|EA7XXX-7,EA7XXX-9»).
    static bool ownStatusPending() {
        if (Config.callsignMissing() || currentBeacon->callsign.startsWith("NOCALL")) return false;
        Preferences p;
        p.begin("alpst", true);
        const String sent = p.getString("sent", "");
        p.end();
        if (!sent.startsWith(versionNumber + "|")) return true;
        const String list = "," + sent.substring(versionNumber.length() + 1) + ",";
        return list.indexOf("," + currentBeacon->callsign + ",") < 0;
    }

    // Se manda varias veces (espaciadas por el intervalo de estado) para que llegue seguro a un iGate; solo tras OWN_STATUS_SENDS
    // envios se apunta en NVS como hecho. El contador va en RAM: si se reinicia antes, reintenta (mas oportunidades). (EA7JRS)
    static const int OWN_STATUS_SENDS = 3;
    static String s_ownStatusCall = "";
    static int    s_ownStatusCnt  = 0;

    static void ownStatusDone() {
        if (s_ownStatusCall != currentBeacon->callsign) { s_ownStatusCall = currentBeacon->callsign; s_ownStatusCnt = 0; }
        if (++s_ownStatusCnt < OWN_STATUS_SENDS) return;               // aun faltan repeticiones: no lo marca hecho todavia
        Preferences p;
        p.begin("alpst", false);
        String sent = p.getString("sent", "");
        if (!sent.startsWith(versionNumber + "|") || sent.length() > 120) sent = versionNumber + "|";
        else sent += ",";
        sent += currentBeacon->callsign;
        p.putString("sent", sent);
        p.end();
    }

    // Re-anuncio del estado cada 6 h, no solo al arrancar (EA7JRS, 5.5.8): mantiene fresco en aprs.fi el firmware (Status vacio)
    // o el Status propio, y arregla que antes solo saliera una vez por arranque.
    static const uint32_t STATUS_INTERVAL = 6UL * 60 * 60 * 1000;

    void checkStatus() {
        if (!statusUpdate) {
            if (millis() - statusTime > STATUS_INTERVAL) statusUpdate = true;   // vuelve a tocar anunciar
            else return;
        }
        const bool own     = currentBeacon->status == "";
        const bool pending = ownStatusPending();           // esta version aun no se ha anunciado para este indicativo
        const bool fw      = own || pending;               // Status vacio: siempre el firmware; con Status propio: solo hasta anunciar la version
        uint32_t currentTime = millis();
        uint32_t statusTx    = currentTime - statusTime;
        lastTx = currentTime - lastTxTime;
        if (statusTx > 10 * 60 * 1000 && lastTx > 10 * 1000) {
            const String text = fw ? String("APRS LoRa+ ") + versionNumber : currentBeacon->status;
            LoRa_Utils::sendNewPacket(APRSPacketLib::generateStatusPacket(currentBeacon->callsign, APRS_TOCALL, Config.path, text));
            if (pending) ownStatusDone();                  // cuenta los envios de la version; tras OWN_STATUS_SENDS lo apunta en NVS (sin re-escribir luego)
            statusUpdate = false;
            statusTime   = currentTime;                    // el siguiente re-anuncio, dentro de STATUS_INTERVAL
        }
    }

    void checkDisplayEcoMode() {
        if (displayState && (displayEcoMode || BATTERY_Utils::saving()) && menuDisplay == 0) {     // bateria baja: ahorro automatico (EA7JRS)
            uint32_t currentTime = millis();
            uint32_t lastDisplayTime = currentTime - displayTime;
            if (currentTime > 10 * 1000 && lastDisplayTime >= Config.display.timeout * 1000) {
                displayToggle(false);
                displayState = false;
            }
        }
    }

    String getSmartBeaconState() {
        if (currentBeacon->smartBeaconActive) return "On";
        return "Off";
    }

    void checkFlashlight() {
        if (!Config.notification.ledFlashlight || Config.notification.ledFlashlightPin < 0) return;    // flashlight disabled or invalid pin: don't touch any pin
        if (NOTIFICATION_Utils::lampBusy()) return;                  // el flash lo lleva la sirena o la lampara Morse (sincronizado con el zumbador / la tecla)
        bool desiredState       = flashlight ? HIGH : LOW;
        uint8_t flashlightPin   = Config.notification.ledFlashlightPin;
        if (Config.notification.flashEmergency) {    // flash de emergencia estilo Yaesu: parpadeo sostenido mientras dura la emergencia, haya zumbador o no (con zumbador, ademas de la sirena) (EA7JRS)
            // Emergencia (alarma recibida o SOS propio): rafagas de 200 ms cada segundo, como mucho 5 minutos seguidos (el LED de 1 W se calienta)
            static bool     strobing    = false;
            static uint32_t strobeStart = 0;
            #ifdef HAS_APRS_PAGES
                const bool emergency = PAGES_Utils::emergencyFlash() || sosActive;
            #else
                const bool emergency = sosActive;
            #endif
            if (emergency && !strobing) { strobing = true; strobeStart = millis(); }
            if (!emergency) strobing = false;
            if (strobing && millis() - strobeStart < 5UL * 60UL * 1000UL && ((millis() - strobeStart) % 1000UL) < 200UL) desiredState = HIGH;
        }
        if (desiredState != digitalRead(flashlightPin)) digitalWrite(flashlightPin, desiredState);
    }

    void i2cScannerForPeripherals() {
        uint8_t err, addr;
        if (Config.telemetry.active) {
            for (addr = 1; addr < 0x7F; addr++) {
                #if defined(HELTEC_V3_GPS) || defined(HELTEC_V3_2_GPS)
                    Wire1.beginTransmission(addr);
                    err = Wire1.endTransmission();
                #else
                    Wire.beginTransmission(addr);
                    err = Wire.endTransmission();
                #endif
                if (err == 0) {
                    //Serial.println(addr); this shows any connected board to I2C
                    if (addr == 0x76 || addr == 0x77) {
                        wxModuleAddress = addr;
                        logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Main", "Wx Module Connected to I2C");
                    }
                }
            }
        }

        #if defined(TTGO_T_DECK_GPS) || defined(TTGO_T_DECK_PLUS)
            delay(500);
            const uint8_t keyboardAddr = 0x55;
            for (int i = 0; i < 10; ++i) {
                Wire.beginTransmission(keyboardAddr);
                int err = Wire.endTransmission();
                if (err == 0) {
                    keyboardAddress = keyboardAddr;
                    logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Main", "T-Deck Keyboard Connected to I2C");
                    break;
                }
                delay(50);
            }
        #else
            for (addr = 1; addr < 0x7F; addr++) {
                Wire.beginTransmission(addr);
                err = Wire.endTransmission();
                if (err == 0 && addr == 0x5F) { // CARDKB from m5stack.com (YEL - SDA / WTH SCL)
                    //Serial.println(addr); this shows any connected board to I2C
                    keyboardAddress = addr;
                    logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Main", "CARDKB Keyboard Connected to I2C");
                }
            }
        #endif

        #ifdef HAS_TOUCHSCREEN
            for (addr = 1; addr < 0x7F; addr++) {
                Wire.beginTransmission(addr);
                err = Wire.endTransmission();
                if (err == 0) {
                    if (addr == 0x14 || addr == 0x5D ) {
                        touchModuleAddress = addr;
                        logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Main", "Touch Module Connected to I2C");
                    }
                }
            }
        #endif
    }

}