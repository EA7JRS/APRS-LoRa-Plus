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
#include <TinyGPS++.h>
#include <SPIFFS.h>
#include "telemetry_utils.h"
#include "aprs_local_rules.h"
#include "station_utils.h"
#include "gps_utils.h"
#include "battery_utils.h"
#include "configuration.h"
#include "board_pinout.h"
#include "power_utils.h"
#include "sleep_utils.h"
#include "lora_utils.h"
#include "ble_utils.h"
#include "kiss_net.h"
#include "wx_utils.h"
#include "display.h"
#include "ais_vessel.h"
#include "logger.h"
#include "aprs_tocall.h"
#ifdef HAS_SA868
    #include "fm_utils.h"
#endif

extern Configuration        Config;
extern Beacon               *currentBeacon;
extern logging::Logger      logger;
extern TinyGPSPlus          gps;
extern uint8_t              myBeaconsIndex;
extern uint8_t              loraIndex;
extern uint8_t              screenBrightness;

extern uint32_t             lastTx;
extern uint32_t             lastTxTime;

extern bool                 sendUpdate;

extern double               currentHeading;
extern double               previousHeading;

extern double               lastTxLat;
extern double               lastTxLng;
extern double               lastTxDistance;

extern bool                 miceActive;
extern bool                 smartBeaconActive;
extern bool                 winlinkCommentState;

extern int                  wxModuleType;
extern bool                 wxModuleFound;
extern bool                 gpsIsActive;
extern bool                 gpsShouldSleep;
extern bool                 batteryConnected;


bool        sendStandingUpdate      = false;
uint8_t     updateCounter           = 100;


bool        sendStartTelemetry      = true;

// Perfil nautico AIS: los datos estaticos (MMSI, nombre, dimensiones, tipo) viajan en el comentario APRS como "AIS:..."
// con la cadencia de los datos estaticos de un AIS real (cada 6 minutos) y en la primera baliza tras el arranque
#ifndef AIS_STATIC_PERIOD_MS
    #define AIS_STATIC_PERIOD_MS    360000UL
#endif
uint32_t    lastAisStaticTx         = 0;
bool        aisStaticSent           = false;
bool        aisMmsiWarned           = false;

uint32_t    lastDeleteListenedStation;
const int   nearbyStationsSize  = 4;


struct nearStation {
    String      callsign;
    float       distance;
    int         course;
    uint32_t    lastTime;
};

nearStation nearbyStations[nearbyStationsSize];


namespace STATION_Utils {

    void aisStaticChanged() {
        aisStaticSent = false;
        aisMmsiWarned = false;
    }

    void nearStationInit() {
        for (int i = 0; i < nearbyStationsSize; i++) {
            nearbyStations[i].callsign    = "";
            nearbyStations[i].distance    = 0.0;
            nearbyStations[i].course      = 0;
            nearbyStations[i].lastTime    = 0;
        }
    }

    String getNearStation(uint8_t position) {
        if (position >= nearbyStationsSize || nearbyStations[position].callsign == "") return "";
        return nearbyStations[position].callsign + "> " + String(nearbyStations[position].distance, 2) + "km " + String(nearbyStations[position].course);
    }

    void deleteListenedStationsByTime() {
        for (int a = 0; a < nearbyStationsSize; a++) {                       // clean nearbyStations[] after time
            if (nearbyStations[a].callsign != "" && (millis() - nearbyStations[a].lastTime > (uint32_t)Config.rememberStationTime * 60UL * 1000UL)) {
                nearbyStations[a].callsign    = "";
                nearbyStations[a].distance    = 0.0;
                nearbyStations[a].course      = 0;
                nearbyStations[a].lastTime    = 0;
            }
        }

        for (int b = 0; b < nearbyStationsSize - 1; b++) {
            for (int c = 0; c < nearbyStationsSize - b - 1; c++) {
                if (nearbyStations[c].callsign == "") {       // get "" nearbyStations[] at the end
                    nearStation temp    = nearbyStations[c];
                    nearbyStations[c]     = nearbyStations[c + 1];
                    nearbyStations[c + 1] = temp;
                }
            }
        }
        lastDeleteListenedStation = millis();
    }

    void checkListenedStationsByTimeAndDelete() {
        if (millis() - lastDeleteListenedStation > (uint32_t)Config.rememberStationTime * 60UL * 1000UL) deleteListenedStationsByTime();
    }

    void orderListenedStationsByDistance(const String& callsign, float distance, float course) {
        bool shouldSortbyDistance = false;
        bool callsignInNearStations = false;

        for (int a = 0; a < nearbyStationsSize; a++) {                       // check if callsign is in nearbyStations[]
            if (nearbyStations[a].callsign == callsign) {
                callsignInNearStations  = true;
                nearbyStations[a].lastTime = millis();        // update listened millis()
                nearbyStations[a].course   = int(course);
                if (nearbyStations[a].distance != distance) { // update distance if needed
                    nearbyStations[a].distance  = distance;
                    shouldSortbyDistance        = true;
                }
                break;
            }
        }

        if (!callsignInNearStations) {                      // callsign not in nearbyStations[]
            for (int b = 0; b < nearbyStationsSize; b++) {                   // if nearbyStations[] is available
                if (nearbyStations[b].callsign == "") {
                    shouldSortbyDistance        = true;
                    nearbyStations[b].callsign    = callsign;
                    nearbyStations[b].distance    = distance;
                    nearbyStations[b].course      = int(course);
                    nearbyStations[b].lastTime    = millis();
                    break;
                }
            }

            if (!shouldSortbyDistance) {                    // if no more nearbyStations[] available, it compares distances to move and replace
                for (int c = 0; c < nearbyStationsSize; c++) {
                    if (nearbyStations[c].distance > distance) {
                        for (int d = nearbyStationsSize - 1; d > c; d--) nearbyStations[d] = nearbyStations[d - 1]; // move all one position down
                        nearbyStations[c].callsign    = callsign;
                        nearbyStations[c].distance    = distance;
                        nearbyStations[c].course      = int(course);
                        nearbyStations[c].lastTime    = millis();
                        break;
                    }
                }
            }
        }

        if (shouldSortbyDistance) { /*  BUBBLE SORT  */      // sorts by distance (only nearbyStations[] that are not "")
            for (int e = 0; e < nearbyStationsSize - 1; e++) {
                for (int f = 0; f < nearbyStationsSize - e - 1; f++) {
                    if (nearbyStations[f].callsign != "" && nearbyStations[f + 1].callsign != "") {
                        if (nearbyStations[f].distance > nearbyStations[f + 1].distance) {
                            nearStation temp        = nearbyStations[f];
                            nearbyStations[f]       = nearbyStations[f + 1];
                            nearbyStations[f + 1]   = temp;
                        }
                    }
                }
            }
        }
    }

    void checkStandingUpdateTime() {
        if (!sendUpdate && lastTx >= (uint32_t)Config.standingUpdateTime * 60UL * 1000UL) {
            sendUpdate = true;
            sendStandingUpdate = true;
            if (!gpsIsActive) {
                SLEEP_Utils::gpsWakeUp();
            }
        }
    }

    void sendBeacon() {
        if (sendStartTelemetry && ((Config.battery.sendVoltage && Config.battery.voltageAsTelemetry) || (Config.telemetry.sendTelemetry && wxModuleFound)) && lastTxTime > 0) {
            TELEMETRY_Utils::sendEquationsUnitsParameters();
            sendStartTelemetry = false;
        }

        String path = Config.beaconPath();
        if (GPS_Utils::getSpeedKmph() > 200 || GPS_Utils::getAltitudeMeters() > 9000) path = ""; // avoid plane speed and altitude
        String packet;
        bool   phgPlain = false;
        if (miceActive) {
            packet = APRSPacketLib::generateMiceGPSBeaconPacket(currentBeacon->micE, currentBeacon->callsign, currentBeacon->symbol, currentBeacon->overlay, path, GPS_Utils::getBeaconLat(), GPS_Utils::getBeaconLng(), GPS_Utils::getCourseDeg(), GPS_Utils::getSpeedKnots(), GPS_Utils::getAltitudeMeters());
        } else {
            packet = APRSPacketLib::generateBase91GPSBeaconPacket(currentBeacon->callsign, APRS_TOCALL, path, currentBeacon->overlay, APRSPacketLib::encodeGPSIntoBase91(GPS_Utils::getBeaconLat(), GPS_Utils::getBeaconLng(), GPS_Utils::getCourseDeg(), GPS_Utils::getSpeedKnots(), currentBeacon->symbol, Config.sendAltitude, GPS_Utils::getAltitudeFeet(), sendStandingUpdate));
        }
        // Extension de datos APRS PHG / PHGR / DFS: solo en perfiles fijos (SmartBeacon desactivado), tras la posicion y antes del comentario; no con Mic-E. (EA7JRS)
        // APRS101 (cap. 7 y 9): las extensiones de datos solo existen tras una posicion SIN comprimir; detras de una comprimida
        // (lo que se enviaba) son texto del comentario y aprs.fi y los demas no las leen. Con PHG / DFS la baliza va sin comprimir.
        if (!miceActive && Config.phgMode > 0 && !smartBeaconActive && !currentBeacon->aisProfile) {
            char plain[24];
            const char table  = currentBeacon->overlay.length() ? currentBeacon->overlay[0] : '/';
            const char symbol = currentBeacon->symbol.length()  ? currentBeacon->symbol[0]  : '-';
            if (APRS_Rules::uncompressedPosition(GPS_Utils::getBeaconLat(), GPS_Utils::getBeaconLng(), table, symbol, plain, sizeof(plain)) > 0) {
                packet = APRSPacketLib::generateBasePacket(currentBeacon->callsign, APRS_TOCALL, path) + ":=" + plain;
                phgPlain = true;
            }
            auto cd = [](int v){ return v < 0 ? 0 : (v > 9 ? 9 : v); };
            int p = cd((int)lround(sqrt((double)(Config.phgPowerW > 0 ? Config.phgPowerW : 0))));
            // Altura de la antena SOBRE EL TERRENO MEDIO (HAAT), no la altitud: antes, con 0, se tomaba la altitud del GPS y en una
            // estacion a 600 m sobre el mar el alcance salia muy exagerado. Sin altura puesta va el digito 0 (10 pies).
            int htFt = Config.phgHeightFt > 0 ? Config.phgHeightFt : 0;
            int h = htFt > 10 ? cd((int)lround(log((double)htFt / 10.0) / log(2.0))) : 0;
            int g = cd(Config.phgGainDbi);
            int d = Config.phgDir < 0 ? 0 : (Config.phgDir > 8 ? 8 : Config.phgDir);
            char ext[12];
            if (Config.phgMode == 3) {
                snprintf(ext, sizeof(ext), "DFS%d%d%d%d", cd(Config.dfsStrength), h, g, d);
            } else {
                int n = snprintf(ext, sizeof(ext), "PHG%d%d%d%d", p, h, g, d);
                if (Config.phgMode == 2 && n > 0 && n < (int)sizeof(ext) - 2) {      // PHGR: ritmo en balizas/hora (1-9, A-Z = 10-35; 0 = no programada)
                    int r  = currentBeacon->interval > 0 ? (60 / currentBeacon->interval) : 0;
                    ext[n] = (r <= 0) ? '0' : (r <= 9) ? ('0' + r) : (r <= 35) ? ('A' + (r - 10)) : 'Z';
                    ext[n + 1] = '/';                       // la barra es parte del PHGR: sin ella la tasa se lee como comentario (aprs.org/aprs12/probes.txt)
                    ext[n + 2] = '\0';
                }
            }
            if (phgPlain) {                                  // solo con la posicion sin comprimir: tras una comprimida no seria una extension
                packet += ext;
                char alt[12];
                if (Config.sendAltitude && APRS_Rules::altitudeComment(lround(GPS_Utils::getAltitudeFeet()), alt, sizeof(alt)) > 0) packet += alt;
            }
        }

        String batteryVoltage = BATTERY_Utils::getBatteryInfoVoltage();
        float  battV          = batteryVoltage.toFloat();
        bool shouldSleepLowVoltage = false;
        #if defined(BATTERY_PIN) || defined(HAS_AXP192) || defined(HAS_AXP2101)
            // Autoapagado por baja tension (EA7JRS): NUNCA con el USB/VBUS dando corriente -apagarse enchufado deja el
            // equipo muerto sin poder recuperarse solo, justo cuando hay corriente disponible-, y solo tras varias lecturas
            // bajas seguidas, no por el bajon instantaneo del pico de una emision. getVbusVoltage() = 0 sin PMU: ahi se
            // mantiene el comportamiento anterior (esas placas no detectan el USB).
            static uint8_t lowVoltageStreak = 0;
            const bool externalPower = POWER_Utils::getVbusVoltage() > 4.0f;
            if (Config.battery.monitorVoltage && batteryConnected && !externalPower && battV > 2.0f && battV < Config.battery.sleepVoltage * BATTERY_CELLS) {
                if (++lowVoltageStreak >= 3) shouldSleepLowVoltage = true;
            } else {
                lowVoltageStreak = 0;
            }
        #endif

        if (!shouldSleepLowVoltage) {
            if (currentBeacon->aisProfile) {
                if (!aisStaticSent || (millis() - lastAisStaticTx) >= AIS_STATIC_PERIOD_MS) {
                    AIS_Vessel::Info info;
                    const AIS_Vessel::VesselType& vessel = AIS_Vessel::vesselType(currentBeacon->aisVesselType);
                    info.aisClass   = vessel.aisClass;
                    info.mmsi       = currentBeacon->aisMmsi;
                    info.length     = currentBeacon->aisLength;
                    info.beam       = currentBeacon->aisBeam;
                    info.draughtDm  = (uint8_t) lroundf(currentBeacon->aisDraft * 10.0f);
                    info.shipType   = vessel.shipType;
                    strncpy(info.name, currentBeacon->aisName.c_str(), sizeof(info.name) - 1);
                    info.name[sizeof(info.name) - 1] = 0;
                    AIS_Vessel::sanitizeCall(Config.aisCallToSend(*currentBeacon).c_str(), info.call, sizeof(info.call));   // solo comprobado (o permitido sin comprobar)
                    char tag[96];
                    if (AIS_Vessel::buildTag(info, tag, sizeof(tag)) > 0) {
                        packet += tag;
                        aisStaticSent   = true;
                        lastAisStaticTx = millis();
                    } else if (!aisMmsiWarned) {
                        aisMmsiWarned = true;
                        logger.log(logging::LoggerLevel::LOGGER_LEVEL_WARN, "AIS", "MMSI not set (9 digits, WebUI > Beacons): static data are not sent");
                    }
                }
            }
            String comment = (winlinkCommentState ? "winlink" : currentBeacon->comment);
            int sendCommentAfterXBeacons = ((winlinkCommentState || Config.battery.sendVoltageAlways) ? 1 : Config.sendCommentAfterXBeacons);
            #ifdef HAS_SA868
            if (Config.operatingMode == MODE_FM && !winlinkCommentState) {     // QSY de Kenwood: "145.650MHz T088 -060" al principio del comentario
                char qsy[32];
                if (FM_Utils::qsySpec(qsy, sizeof(qsy)) > 0) {
                    comment = String(qsy) + (comment.length() ? " " : "") + comment;
                    sendCommentAfterXBeacons = 1;
                }
            }
            #endif

            if (Config.battery.sendVoltage && !Config.battery.voltageAsTelemetry && batteryConnected) {
                #if defined(HAS_AXP192) || defined(HAS_AXP2101)
                    String batteryChargeCurrent = POWER_Utils::getBatteryInfoCurrent();
                    #if defined(HAS_AXP192)
                        comment += " Bat=";
                        comment += batteryVoltage;
                        comment += "V (";
                        comment += batteryChargeCurrent;
                        comment += "mA)";
                    #elif defined(HAS_AXP2101)
                        comment += " Bat=";
                        comment += String(battV, 2);
                        comment += "V (";
                        comment += batteryChargeCurrent;
                        comment += "%)";
                    #endif
                #elif defined(BATTERY_PIN)
                    comment += " Bat=";
                    comment += String(battV, 2);
                    comment += "V";
                    comment += BATTERY_Utils::getPercentVoltageBattery(battV);
                    comment += "%";
                #endif
            }

            if (comment != "" || (Config.battery.sendVoltage && Config.battery.voltageAsTelemetry) || (Config.telemetry.sendTelemetry && wxModuleFound)) {
                updateCounter++;
                if (updateCounter >= sendCommentAfterXBeacons) {
                    if (comment != "") {
                        if (packet.endsWith(";") && !comment.startsWith(" ")) packet += " ";
                        packet += comment;
                    }
                    if ((Config.battery.sendVoltage && Config.battery.voltageAsTelemetry) || (Config.telemetry.sendTelemetry && wxModuleFound)) {
                        packet += TELEMETRY_Utils::generateEncodedTelemetry();
                    }
                    updateCounter = 0;
                }
            }
        } else {
            packet += "**LowVoltagePowerOff**";
        }

        if (miceActive && sizeof(APRS_MICE_SUFFIX) > 1) packet += APRS_MICE_SUFFIX;     // codigo de equipo Mic-E, lo ultimo del comentario (EA7JRS)

        displayShow("<<< TX >>>", "", packet, 100);
        LoRa_Utils::sendNewPacket(packet);

        if (Config.bluetooth.useBLE) BLE_Utils::sendToPhone(packet);
        KISS_NET::onTx(packet);   // send Tx packets to Phone too

        if (shouldSleepLowVoltage) POWER_Utils::shutdown();

        if (smartBeaconActive) {
            lastTxLat       = gps.location.lat();
            lastTxLng       = gps.location.lng();
            previousHeading = currentHeading;
            lastTxDistance  = 0.0;
        }
        lastTxTime  = millis();
        sendUpdate  = false;
        if (currentBeacon->gpsEcoMode) gpsShouldSleep = true;
    }

    // Baliza de emergencia: Mic-E con estado Emergency (000) y una baliza normal con el texto "EMERGENCY SOS".
    // Usa la posicion GPS en vivo o, si aun no hay fix, la ultima posicion guardada en SPIFFS.
    bool sendEmergencyBeacon() {
        double lat = 0.0, lng = 0.0;
        float  altMeters = 0.0f;
        if (gps.location.isValid() && !(gps.location.lat() == 0.0 && gps.location.lng() == 0.0)) {
            lat       = gps.location.lat();
            lng       = gps.location.lng();
            altMeters = GPS_Utils::getAltitudeMeters();
        } else if (GPS_Utils::hasLastPosition()) {
            lat       = GPS_Utils::getLastLat();
            lng       = GPS_Utils::getLastLng();
            altMeters = GPS_Utils::hasLastAltitude() ? GPS_Utils::getLastAltitude() : 0.0f;
        } else {
            return false;
        }

        float altFeet = altMeters * 3.28084f;
        String path = Config.beaconPath();
        if (GPS_Utils::getSpeedKmph() > 200 || altMeters > 9000) path = "";
        String packet = APRSPacketLib::generateMiceGPSBeaconPacket("000", currentBeacon->callsign, currentBeacon->symbol, currentBeacon->overlay, path,
                                                                   lat, lng, GPS_Utils::getCourseDeg(), GPS_Utils::getSpeedKnots(), altMeters);
        if (sizeof(APRS_MICE_SUFFIX) > 1) packet += APRS_MICE_SUFFIX;  // codigo de equipo Mic-E (EA7JRS)
        displayShow("<<< SOS >>>", "", packet, 100);
        LoRa_Utils::sendNewPacket(packet);
        if (Config.bluetooth.useBLE) BLE_Utils::sendToPhone(packet);
        KISS_NET::onTx(packet);

        delay(1500);                                        // un respiro entre los dos paquetes para el receptor
        packet = APRSPacketLib::generateBase91GPSBeaconPacket(currentBeacon->callsign, APRS_TOCALL, path, currentBeacon->overlay,
                     APRSPacketLib::encodeGPSIntoBase91(lat, lng, GPS_Utils::getCourseDeg(), GPS_Utils::getSpeedKnots(), currentBeacon->symbol, Config.sendAltitude, altFeet, false));
        packet += "EMERGENCY SOS";
        displayShow("<<< SOS >>>", "", packet, 100);
        LoRa_Utils::sendNewPacket(packet);
        if (Config.bluetooth.useBLE) BLE_Utils::sendToPhone(packet);
        KISS_NET::onTx(packet);
        return true;
    }

    void saveIndex(uint8_t type, uint8_t index) {
        String filePath;
        switch (type) {
            case 0:
                filePath = "/callsignIndex.txt";
                aisStaticSent = false;                      // al cambiar de perfil de indicativo, reenviar estaticos AIS si procede
                break;
            case 1: filePath = "/freqIndex.txt"; break;
            case 2: filePath = "/brightness.txt"; break;
            default: return; // Invalid type, exit function
        }

        File fileIndex = SPIFFS.open(filePath, "w");
        if (!fileIndex) return;

        String dataToSave = String(index);
        if (fileIndex.println(dataToSave)) {
            String logMessage;
            switch (type) {
                case 0: logMessage = "New Callsign Index"; break;
                case 1: logMessage = "New Frequency Index"; break;
                case 2: logMessage = "New Brightness"; break;
                default: return; // Invalid type, exit function
            }
            logger.log(logging::LoggerLevel::LOGGER_LEVEL_DEBUG, "Main", "%s saved to SPIFFS", logMessage.c_str());
        }
        fileIndex.close();
    }

    void loadIndex(uint8_t type) {
        String filePath;
        switch (type) {
            case 0: filePath = "/callsignIndex.txt"; break;
            case 1: filePath = "/freqIndex.txt"; break;
            case 2: filePath = "/brightness.txt"; break;
            default: return; // Invalid type, exit function
        }

        if (!SPIFFS.exists(filePath)) {
            switch (type) {
                case 0:
                    myBeaconsIndex = 0;
                    #ifdef APRS_MAPRS_TRANSPONDER
                        if (Config.aisBeaconIndex() >= 0) myBeaconsIndex = (uint8_t) Config.aisBeaconIndex();   // MAPRS: el perfil nautico AIS
                    #endif
                    break;
                case 1: loraIndex = 0; break;
                case 2:
                    #ifdef HAS_TFT
                        screenBrightness = 255;
                    #else
                        screenBrightness = 1;
                    #endif
                    break;
                default: return; // Invalid type, exit function
            }
            return;
        } else {
            File fileIndex = SPIFFS.open(filePath, "r");
            while (fileIndex.available()) {
                String firstLine = fileIndex.readStringUntil('\n');
                firstLine.trim();
                int index = firstLine.toInt();
                String logMessage;
                if (type == 0) {
                    if (index < 0 || index >= (int)Config.beacons.size()) index = 0;
                    #ifdef APRS_MAPRS_TRANSPONDER
                        if (Config.aisBeaconIndex() >= 0) index = Config.aisBeaconIndex();   // MAPRS: solo el perfil nautico AIS
                    #endif
                    myBeaconsIndex = (uint8_t)index;
                    logMessage = "Callsign Index:";
                } else if (type == 1) {
                    if (index < 0 || index >= (int)Config.loraTypes.size()) index = 0;
                    loraIndex = (uint8_t)index;
                    logMessage = "LoRa Freq Index:";
                } else {
                    if (index < 1 || index > 255) index = 1;
                    screenBrightness = (uint8_t)index;
                    logMessage = "Brightness:";
                }
                logger.log(logging::LoggerLevel::LOGGER_LEVEL_DEBUG, "Main", "%s %s", logMessage.c_str(), firstLine.c_str());
            }
            fileIndex.close();
        }
    }

}