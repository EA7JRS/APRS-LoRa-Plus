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
#include "notification_utils.h"
#include "bluetooth_utils.h"
#include "winlink_utils.h"
#include "configuration.h"
#include "board_pinout.h"
#include "lora_utils.h"
#include "ble_utils.h"
#include "aprs_local_rules.h"
#include "received_packet.h"
#include "msg_utils.h"
#include "gps_utils.h"
#include "nmea_link.h"
#include "ais_utils.h"
#include "pages_utils.h"
#include "display.h"
#include "logger.h"
#include "aprs_tocall.h"


extern Beacon               *currentBeacon;
extern logging::Logger      logger;
extern Configuration        Config;

extern int                  menuDisplay;
extern uint32_t             menuTime;

extern bool                 messageLed;
extern uint32_t             messageLedTime;

extern bool                 digipeaterActive;

extern int                  ackRequestNumber;

extern uint32_t             lastTxTime;

extern uint8_t              winlinkStatus;
extern uint32_t             lastChallengeTime;

extern bool                 wxRequestStatus;
extern uint32_t             wxRequestTime;

extern ReceivedPacket       lastReceivedPacket;

extern bool                 SleepModeActive;

String  lastMessageSaved        = "";
int     numAPRSMessages         = 0;
int     numWLNKMessages         = 0;
bool    noAPRSMsgWarning        = false;
bool    noWLNKMsgWarning        = false;
String  lastHeardTracker        = "NONE";

std::vector<String>             loadedAPRSMessages;
std::vector<String>             loadedWLNKMails;
std::vector<String>             outputMessagesBuffer;
std::vector<String>             outputAckRequestBuffer;
std::vector<Packet15SegBuffer>  packet15SegBuffer;

int         ackRequestNumber    = random(1, 999);
bool        ackRequestState     = false;
String      ackCallsignRequest  = "";
String      ackNumberRequest    = "";
uint32_t    lastMsgRxTime       = millis();
uint32_t    lastRetryTime       = millis();

bool        messageLed          = false;
uint32_t    messageLedTime      = millis();


namespace MSG_Utils {

    bool warnNoAPRSMessages() {
        return noAPRSMsgWarning;
    }

    bool warnNoWLNKMails() {
        return noWLNKMsgWarning;
    }

    const String getLastHeardTracker() {
        return lastHeardTracker;
    }

    int getNumAPRSMessages() {
        return numAPRSMessages;
    }

    int getNumWLNKMails() {
        return numWLNKMessages;
    }

    void loadNumMessages() {
        if (!SPIFFS.begin(true)) {
            Serial.println("An Error has occurred while mounting SPIFFS");
            return;
        }

        numAPRSMessages = 0;
        File fileToReadAPRS = SPIFFS.open("/aprsMessages.txt");
        if (fileToReadAPRS) {
            while (fileToReadAPRS.available()) {
                String line = fileToReadAPRS.readStringUntil('\n');
                if (line.length() > 0) numAPRSMessages++;
            }
            fileToReadAPRS.close();
        }
        logger.log(logging::LoggerLevel::LOGGER_LEVEL_DEBUG, "Main", "Number of APRS Messages : %d", numAPRSMessages);

        numWLNKMessages = 0;
        File fileToReadWLNK = SPIFFS.open("/winlinkMails.txt");
        if (fileToReadWLNK) {
            while (fileToReadWLNK.available()) {
                String line = fileToReadWLNK.readStringUntil('\n');
                if (line.length() > 0) numWLNKMessages++;
            }
            fileToReadWLNK.close();
        }
        logger.log(logging::LoggerLevel::LOGGER_LEVEL_DEBUG, "Main", "Number of Winlink Mails : %d", numWLNKMessages);
    }

    void loadMessagesFromMemory(uint8_t typeOfMessage) {
        File fileToRead;
        if (typeOfMessage == 0) {  // APRS
            noAPRSMsgWarning = false;
            if (numAPRSMessages == 0) {
                noAPRSMsgWarning = true;
            } else {
                loadedAPRSMessages.clear();
                fileToRead = SPIFFS.open("/aprsMessages.txt");
            }
            if (noAPRSMsgWarning) {
                displayShow("   INFO", "", " NO APRS MSG SAVED", 1500);
            } else {
                if (!fileToRead) {
                    Serial.println("Failed to open file for reading");
                    return;
                }
                while (fileToRead.available()) {
                    loadedAPRSMessages.push_back(fileToRead.readStringUntil('\n'));
                }
                fileToRead.close();
            }
        } else if (typeOfMessage == 1) { // WLNK
            noWLNKMsgWarning = false;
            if (numWLNKMessages == 0) {
                noWLNKMsgWarning = true;
            } else {
                loadedWLNKMails.clear();
                fileToRead = SPIFFS.open("/winlinkMails.txt");
            }
            if (noWLNKMsgWarning) {
                displayShow("   INFO", "", " NO WLNK MAILS SAVED", 1500);
            } else {
                if (!fileToRead) {
                    Serial.println("Failed to open file for reading");
                    return;
                }
                while (fileToRead.available()) {
                    loadedWLNKMails.push_back(fileToRead.readStringUntil('\n'));
                }
                fileToRead.close();
            }
        }
    }

    static bool     rxFlashPending  = false;
    static uint32_t rxFlashTime     = 0;

    // Paquete recibido de otra estacion (baliza...): destello corto del LED verde (Rx) si esta elegido en la WebUI
    void rxBlink() {
        if (!Config.notification.ledRxBeacon || Config.notification.ledMessagePin < 0) return;
        rxFlashPending = true;
        rxFlashTime    = millis();
    }

    void ledNotification() {
        const bool msgLed = Config.notification.ledMessage;
        const bool rxLed  = Config.notification.ledRxBeacon;
        if ((!msgLed && !rxLed) || Config.notification.ledMessagePin < 0) return;
        if (NOTIFICATION_Utils::rxLedBusy()) return;         // modo CW: el LED verde (Rx) sigue la senal recibida
        const int pin = Config.notification.ledMessagePin;

        #ifdef HAS_APRS_PAGES
            bool alarmOn;
            if (PAGES_Utils::alarmLed(alarmOn)) {            // alarma de emergencia: parpadeo rapido
                digitalWrite(pin, alarmOn ? HIGH : LOW);
                return;
            }
        #endif
        const uint32_t currentTime = millis();
        static bool slowOn = false;                          // mensajes sin leer: 1 s encendido cada 5 s
        if (msgLed && messageLed) {
            const uint32_t ledTimeDelta = currentTime - messageLedTime;
            if (ledTimeDelta > 5 * 1000) {
                slowOn = true;
                messageLedTime = currentTime;
            } else if (ledTimeDelta > 1 * 1000) {
                slowOn = false;
            }
        } else {
            slowOn = false;
        }
        bool rxOn = false;                                   // paquete recibido: destello de 120 ms
        if (rxLed && rxFlashPending) {
            if (currentTime - rxFlashTime < 120) rxOn = true;
            else rxFlashPending = false;
        }
        const bool want = slowOn || rxOn;
        if ((digitalRead(pin) == HIGH) != want) digitalWrite(pin, want ? HIGH : LOW);
    }

    void deleteFile(uint8_t typeOfFile) {
        if (!SPIFFS.begin(true)) {
            Serial.println("An Error has occurred while mounting SPIFFS");
            return;
        }
        if (typeOfFile == 0) {  // APRS
            SPIFFS.remove("/aprsMessages.txt");
            numAPRSMessages = 0;
            #ifdef HAS_APRS_PAGES
                PAGES_Utils::onMessagesCleared();
            #endif
        } else if (typeOfFile == 1) {   // WLNK
            SPIFFS.remove("/winlinkMails.txt");
            numWLNKMessages = 0;
        }
        if (Config.notification.ledMessage) messageLed = false;
    }

    // El reintento de un mensaje no se guarda otra vez: por remitente, numero y texto
    static bool freshMessage(const ReceivedPacket& packet) {
        static APRS_Rules::MessageSeen messagesSeen;
        return messagesSeen.fresh(packet.sender.c_str(), packet.id.c_str(), packet.payload.c_str(), millis());
    }

    void saveNewMessage(uint8_t typeMessage, const String& station, const String& newMessage) {
        String message = newMessage;
        const String savedKey = station + "|" + newMessage;          // correos de Winlink; los mensajes APRS repetidos se quitan antes (MessageSeen, BulletinSeen)
        if (typeMessage == 0) {   // APRS
            File fileToAppendAPRS = SPIFFS.open("/aprsMessages.txt", FILE_APPEND);
            if (!fileToAppendAPRS) {
                Serial.println("There was an error opening the file for appending");
                return;
            }
            message.trim();
            if (!fileToAppendAPRS.println(station + "," + message)) {
                Serial.println("File append failed");
            }
            numAPRSMessages++;
            fileToAppendAPRS.close();
            #ifdef HAS_APRS_PAGES
                PAGES_Utils::onMessageReceived(station.c_str(), message.c_str());
            #endif
            if (Config.notification.ledMessage) {
                messageLed = true;
            }
        } else if (typeMessage == 1 && lastMessageSaved != savedKey) {    // WLNK
            File fileToAppendWLNK = SPIFFS.open("/winlinkMails.txt", FILE_APPEND);
            if (!fileToAppendWLNK) {
                Serial.println("There was an error opening the file for appending");
                return;
            }
            message.trim();
            if (!fileToAppendWLNK.println(message)) {
                Serial.println("File append failed");
            }
            lastMessageSaved = savedKey;
            numWLNKMessages++;
            fileToAppendWLNK.close();
            if (Config.notification.ledMessage) {
                messageLed = true;
            }
        }
    }

    void sendMessage(const String& station, const String& textMessage) {
        String newPacket = APRSPacketLib::generateMessagePacket(currentBeacon->callsign, APRS_TOCALL, Config.beaconPath(), station, textMessage);
        if (textMessage.indexOf("ack") == 0 && station != "WLNK-1") {  // don't show Winlink ACK
            displayShow("<<ACK Tx>>", "", "", 500);
        } else if (station.indexOf("CA2RXU-15") == 0 && textMessage.indexOf("wrl") == 0) {
            displayShow("<WEATHER>", "", "--- Sending Query ---", 1000);
            wxRequestTime = millis();
            wxRequestStatus = true;
        } else {
            displayShow((station == "WLNK-1") ? "WINLINK Tx" : " MSG Tx >", "", newPacket, 100);
        }
        LoRa_Utils::sendNewPacket(newPacket);
    }

    String getAckRequestNumber() {
        ackRequestNumber++;
        if (ackRequestNumber > 999) {
            ackRequestNumber = 1;
        }
        return String(ackRequestNumber);
    }

    int addToOutputBuffer(uint8_t typeOfMessage, const String& station, const String& fullMessage) {
        // APRS101 (cap. 14): el cuerpo de un mensaje no pasa de 67 caracteres. Lo que sobra no se envia (y se avisa en el registro)
        const size_t bodyLength = APRS_Rules::messageBodyLength(fullMessage.c_str());
        if (bodyLength < fullMessage.length()) logger.log(logging::LoggerLevel::LOGGER_LEVEL_WARN, "Msg", "Message cut to %u characters (APRS limit 67)", (unsigned)bodyLength);
        const String textMessage = fullMessage.substring(0, bodyLength);
        bool alreadyInBuffer;
        int ackIdUsed = 0;
        if (typeOfMessage == 1) {
            alreadyInBuffer = false;
            if (!outputMessagesBuffer.empty()) {
                for (size_t i = 0; i < outputMessagesBuffer.size(); i++) {
                    if (outputMessagesBuffer[i].indexOf(station + "," + textMessage) == 0) {
                        alreadyInBuffer = true;
                        break;
                    }
                }
            }
            if (!outputAckRequestBuffer.empty()) {
                for (size_t j = 0; j < outputAckRequestBuffer.size(); j++) {
                    if (outputAckRequestBuffer[j].indexOf(station + "," + textMessage) > 1) {
                        alreadyInBuffer = true;
                        break;
                    }
                }
            }
            if (!alreadyInBuffer) {
                String ackNumber = getAckRequestNumber();
                outputMessagesBuffer.push_back(station + "," + textMessage + "{" + ackNumber);
                ackIdUsed = ackNumber.toInt();
            }
        } else if (typeOfMessage == 0) {
            alreadyInBuffer = false;
            if (!outputMessagesBuffer.empty()) {
                for (size_t k = 0; k < outputMessagesBuffer.size(); k++) {
                    if (outputMessagesBuffer[k].indexOf(station + "," + textMessage) == 0) {
                        alreadyInBuffer = true;
                        break;
                    }
                }
            }
            if (!alreadyInBuffer) {
                outputMessagesBuffer.push_back(station + "," + textMessage);
            }
        }
        return ackIdUsed;
    }

    void processOutputBuffer() {
        if (!outputMessagesBuffer.empty() && (millis() - lastMsgRxTime) >= 6000 && (millis() - lastTxTime) > 3000) {
            String addressee = outputMessagesBuffer[0].substring(0, outputMessagesBuffer[0].indexOf(","));
            String message = outputMessagesBuffer[0].substring(outputMessagesBuffer[0].indexOf(",") + 1);
            if (message.indexOf("{") > 0) {     // message with ack Request
                outputAckRequestBuffer.push_back("6," + addressee + "," + message);  // 6 is for ack packets retries
                outputMessagesBuffer.erase(outputMessagesBuffer.begin());
            } else {                            // message without ack Request
                sendMessage(addressee, message);
                outputMessagesBuffer.erase(outputMessagesBuffer.begin());
                lastTxTime = millis();
            }
        }
        if (outputAckRequestBuffer.empty()) {
            ackRequestState = false;
        } else if (!outputAckRequestBuffer.empty() && (millis() - lastMsgRxTime) >= 4500 && (millis() - lastTxTime) > 3000) {
            bool sendRetry = false;
            String triesLeft = outputAckRequestBuffer[0].substring(0, outputAckRequestBuffer[0].indexOf(","));
            switch (triesLeft.toInt()) {
                case 6:
                    sendRetry = true;
                    ackRequestState = true;
                    break;
                case 5:
                    if (millis() - lastRetryTime > 30 * 1000) sendRetry = true;
                    break;
                case 4:
                    if (millis() - lastRetryTime > 60 * 1000) sendRetry = true;
                    break;
                case 3:
                    if (millis() - lastRetryTime > 120 * 1000) sendRetry = true;
                    break;
                case 2:
                    if (millis() - lastRetryTime > 120 * 1000) sendRetry = true;
                    break;
                case 1:
                    if (millis() - lastRetryTime > 120 * 1000) sendRetry = true;
                    break;
                case 0:
                    if (millis() - lastRetryTime > 30 * 1000) {
                        ackRequestState = false;
                        #ifdef HAS_APRS_PAGES
                        {   // sin confirmacion tras todos los reintentos
                            String failedRest    = outputAckRequestBuffer[0].substring(outputAckRequestBuffer[0].indexOf(",") + 1);
                            String failedCall    = failedRest.substring(0, failedRest.indexOf(","));
                            String failedPayload = failedRest.substring(failedRest.indexOf(",") + 1);
                            PAGES_Utils::onAckFailed(failedCall.c_str(), (uint16_t)failedPayload.substring(failedPayload.indexOf("{") + 1).toInt());
                        }
                        #endif
                        outputAckRequestBuffer.erase(outputAckRequestBuffer.begin());
                        if (winlinkStatus > 0 && winlinkStatus < 5) {   // if not complete Winlink Challenge Process it will reset Login process
                            winlinkStatus = 0;
                        }
                    }
                    break;
            }
            if (sendRetry) {
                String rest = outputAckRequestBuffer[0].substring(outputAckRequestBuffer[0].indexOf(",") + 1);
                ackCallsignRequest = rest.substring(0, rest.indexOf(","));
                String payload = rest.substring(rest.indexOf(",") + 1);
                ackNumberRequest = payload.substring(payload.indexOf("{") + 1);
                sendMessage(ackCallsignRequest, payload);
                lastTxTime = millis();
                lastRetryTime = millis();
                outputAckRequestBuffer[0] = String(triesLeft.toInt() - 1) + "," + ackCallsignRequest + "," + payload;
            }
        }
    }

    void cleanOutputAckRequestBuffer(const String& station) {
        if (!outputAckRequestBuffer.empty()) {
            String target = "," + station + ",";
            for (int i = (int)outputAckRequestBuffer.size() - 1; i >= 0; i--) {
                if (outputAckRequestBuffer[i].indexOf(target) > 0) {
                    outputAckRequestBuffer.erase(outputAckRequestBuffer.begin() + i);
                }
            }
            ackRequestState = !outputAckRequestBuffer.empty();
        }
    }

    void clean15SegBuffer() {
        if (!packet15SegBuffer.empty() && (millis() - packet15SegBuffer[0].receivedTime) > 30 * 1000) {     // 30 s: la ventana de duplicados habitual en APRS (era 15)
            packet15SegBuffer.erase(packet15SegBuffer.begin());
        }
    }

    bool check15SegBuffer(const String& station, const String& textMessage) {
        if (!packet15SegBuffer.empty()) {
            for (size_t i = 0; i < packet15SegBuffer.size(); i++) {
                if (packet15SegBuffer[i].station == station && packet15SegBuffer[i].payload == textMessage) return false;
            }
        }
        Packet15SegBuffer   packet;
        packet.receivedTime = millis();
        packet.station      = station;
        packet.payload      = textMessage;
        packet15SegBuffer.push_back(packet);
        return true;
    }

    void checkReceivedMessage(ReceivedLoRaPacket packet) {
        if (packet.text.isEmpty()) {
            return;
        }
        #ifdef HAS_APRS_PAGES
            PAGES_Utils::onRx((int)packet.text.length());
        #endif
        if (packet.text.substring(0, 3) == "\x3c\xff\x01") {              // its an APRS packet
            //Serial.println(packet.text); // only for debug
            lastReceivedPacket = readReceivedPacket(packet.text.substring(3), packet.rssi, packet.snr, packet.freqError);
            if (lastReceivedPacket.sender != currentBeacon->callsign) {

                const String& infoField = APRSPacketLib::checkForStartingBytes(packet.text.substring(packet.text.indexOf(":") + 1));   // full info field (after path): payload is only the comment on gps/Mic-E since APRSPacketLib 1.0.7
                const bool freshPacket = check15SegBuffer(lastReceivedPacket.sender, infoField);
                if (!freshPacket && Config.notification.buzzerActive && Config.notification.stationBeep && Config.notification.bellRings) {
                    NOTIFICATION_Utils::bell(lastReceivedPacket.type == 1 ? Bell::BELL_MSG_DUP : Bell::BELL_BEACON_DUP);       // repetido: ding discreto
                }
                if (freshPacket) {

                    // Algoritmo de digipeater de WB2OSZ: una trama que ya paso por aqui (nuestro indicativo en la ruta) no se repite otra vez
                    String heardVia = "," + packet.text.substring(packet.text.indexOf('>') + 1, packet.text.indexOf(':')) + ",";
                    heardVia.replace("*", "");
                    const bool alreadyHere = heardVia.indexOf("," + currentBeacon->callsign + ",") >= 0;
                    // Solo actua el primer salto sin usar: con "EA7XXX,WIDE1-1" o "WIDE2-2,WIDE1-1" no nos toca todavia
                    bool ourTurn = false;
                    {
                        String rawPath = packet.text.substring(packet.text.indexOf('>') + 1, packet.text.indexOf(':'));
                        int comma = rawPath.indexOf(',');
                        char hop[12];
                        ourTurn = comma > 0 && APRS_Rules::firstUnusedHop(rawPath.c_str() + comma + 1, hop, sizeof(hop)) && strcmp(hop, "WIDE1-1") == 0;
                    }
                    if (digipeaterActive && !alreadyHere && ourTurn && Config.operatingMode != MODE_FM && Config.operatingMode != MODE_SAT && lastReceivedPacket.addressee != currentBeacon->callsign) {      // FM y SAT (T-TWR): sin digipeater
                        String digipeatedPacket = APRSPacketLib::checkForStartingBytes(APRSPacketLib::generateDigipeatedPacket(packet.text, currentBeacon->callsign, "WIDE1-1"));    // tracker digi = WIDE1-1 fill-in only (not the beacon path)
                        if (digipeatedPacket == "X") {
                            logger.log(logging::LoggerLevel::LOGGER_LEVEL_WARN, "Main", "%s", "Packet won't be Repeated (Missing WIDEn-N)");
                        } else {
                            delay(500);
                            #ifdef HAS_APRS_PAGES
                                PAGES_Utils::onDigipeat();
                            #endif
                            LoRa_Utils::sendNewPacket(digipeatedPacket);
                        }
                    }
                    lastHeardTracker = lastReceivedPacket.sender;

                    if (lastReceivedPacket.hasPosition) {      // posicion (GPS y Mic-E): objetivo AIS en la salida NMEA
                        NMEA_Link::onAprsPosition(lastReceivedPacket.sender.c_str(), lastReceivedPacket.latitude, lastReceivedPacket.longitude,
                                                  lastReceivedPacket.speed, lastReceivedPacket.course, packet.text.c_str());
                        AIS_Utils::onAprsVessel(lastReceivedPacket.sender.c_str(), lastReceivedPacket.latitude, lastReceivedPacket.longitude,   // barco APRS LoRa AIS en la tabla AIS
                                                lastReceivedPacket.speed, lastReceivedPacket.course, packet.text.c_str());
                    }

                    if (lastReceivedPacket.type == 1 && lastReceivedPacket.addressee == currentBeacon->callsign) {

                        if (ackRequestState && (lastReceivedPacket.ack || lastReceivedPacket.replyAck != "")) {      // tambien la respuesta "{12}34" confirma el nuestro (APRS 1.1)
                            const String& confirmed = lastReceivedPacket.ack ? lastReceivedPacket.id : lastReceivedPacket.replyAck;
                            if (ackCallsignRequest == lastReceivedPacket.sender && ackNumberRequest == confirmed) {
                                #ifdef HAS_APRS_PAGES
                                    PAGES_Utils::onAckReceived(lastReceivedPacket.sender.c_str(), (uint16_t)ackNumberRequest.toInt());
                                #endif
                                outputAckRequestBuffer.erase(outputAckRequestBuffer.begin());
                                ackRequestState = !outputAckRequestBuffer.empty();
                            }
                        }
                        if (!lastReceivedPacket.ack && !lastReceivedPacket.rej && lastReceivedPacket.id != "") {
                            MSG_Utils::addToOutputBuffer(0, lastReceivedPacket.sender, "ack" + lastReceivedPacket.id);
                            lastMsgRxTime = millis();
                        }

                        #ifdef HAS_APRS_PAGES
                            PAGES_Utils::onAprsPacket(lastReceivedPacket, millis());
                        #endif

                        if (Config.notification.buzzerActive && Config.notification.messageRxBeep) {
                            if (Config.notification.bellRings && lastReceivedPacket.ack)      NOTIFICATION_Utils::bell(Bell::BELL_ACK_RX);
                            else if (Config.notification.bellRings && lastReceivedPacket.rej) NOTIFICATION_Utils::bell(Bell::BELL_REJ_RX);
                            else NOTIFICATION_Utils::messageBeep();
                        }

                        // Respuesta automatica a "ping": APRS desaconseja contestar solo por radio, asi que va apagada de serie (WebUI > Estacion)
                        if (Config.pingReply && (lastReceivedPacket.payload.indexOf("ping") == 0 || lastReceivedPacket.payload.indexOf("Ping") == 0 || lastReceivedPacket.payload.indexOf("PING") == 0)) {
                            lastMsgRxTime = millis();
                            MSG_Utils::addToOutputBuffer(0, lastReceivedPacket.sender, "pong, 73!");
                        }

                        if (lastReceivedPacket.sender == "CA2RXU-15" && lastReceivedPacket.payload.indexOf("WX") == 0) {    // WX = WeatherReport
                            Serial.println("Weather Report Received");
                            const String& wxCleaning     = lastReceivedPacket.payload.substring(lastReceivedPacket.payload.indexOf("WX ") + 3);
                            const String& place          = wxCleaning.substring(0, wxCleaning.indexOf(","));
                            const String& placeCleaning  = wxCleaning.substring(wxCleaning.indexOf(",") + 1);
                            const String& summary        = placeCleaning.substring(0, placeCleaning.indexOf(","));
                            const String& sumCleaning    = placeCleaning.substring(placeCleaning.indexOf(",") + 2);
                            const String& temperature    = sumCleaning.substring(0, sumCleaning.indexOf("P"));
                            const String& tempCleaning   = sumCleaning.substring(sumCleaning.indexOf("P") + 1);
                            const String& pressure       = tempCleaning.substring(0, tempCleaning.indexOf("H"));
                            const String& presCleaning   = tempCleaning.substring(tempCleaning.indexOf("H") + 1);
                            const String& humidity       = presCleaning.substring(0, presCleaning.indexOf("W"));
                            const String& humCleaning    = presCleaning.substring(presCleaning.indexOf("W") + 1);
                            const String& windSpeed      = humCleaning.substring(0, humCleaning.indexOf(","));
                            const String& windCleaning   = humCleaning.substring(humCleaning.indexOf(",") + 1);
                            const String& windDegrees    = windCleaning.substring(windCleaning.indexOf(",") + 1, windCleaning.indexOf("\n"));

                            String fifthLineWR = temperature;
                            fifthLineWR += "C  ";
                            fifthLineWR += pressure;
                            fifthLineWR += "hPa  ";
                            fifthLineWR += humidity;
                            fifthLineWR += "%";

                            String sixthLineWR = "(wind ";
                            sixthLineWR += windSpeed;
                            sixthLineWR += "m/s ";
                            sixthLineWR += windDegrees;
                            sixthLineWR += "deg)";

                            displayShow("<WEATHER>", "From --> " + lastReceivedPacket.sender, place, summary, fifthLineWR, sixthLineWR);
                            menuDisplay = 300;
                            menuTime = millis();
                        } else if (lastReceivedPacket.sender == "WLNK-1") {
                            if (winlinkStatus == 0 && !Config.simplifiedTrackerMode) {
                                lastMsgRxTime = millis();
                                if (!lastReceivedPacket.ack && !lastReceivedPacket.rej && freshMessage(lastReceivedPacket)) {
                                    saveNewMessage(0, lastReceivedPacket.sender, lastReceivedPacket.payload);
                                }
                            } else if (winlinkStatus == 1 && ackNumberRequest == lastReceivedPacket.payload.substring(lastReceivedPacket.payload.indexOf("ack") + 3)) {
                                logger.log(logging::LoggerLevel::LOGGER_LEVEL_DEBUG, "Winlink", "---> Waiting Challenge");
                                lastMsgRxTime = millis();
                                winlinkStatus = 2;
                                menuDisplay = 500;
                            } else if ((winlinkStatus >= 1 && winlinkStatus <= 3) && lastReceivedPacket.payload.indexOf("Login [") == 0) {
                                WINLINK_Utils::processWinlinkChallenge(lastReceivedPacket.payload.substring(lastReceivedPacket.payload.indexOf("[") + 1, lastReceivedPacket.payload.indexOf("]")));
                                logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Winlink", "---> Challenge Received/Processed/Sent");
                                lastMsgRxTime = millis();
                                winlinkStatus = 3;
                                menuDisplay = 501;
                            } else if (winlinkStatus == 3 && ackNumberRequest == lastReceivedPacket.payload.substring(lastReceivedPacket.payload.indexOf("ack") + 3)) {
                                logger.log(logging::LoggerLevel::LOGGER_LEVEL_DEBUG, "Winlink", "---> Challenge Ack Received");
                                lastMsgRxTime = millis();
                                winlinkStatus = 4;
                                menuDisplay = 502;
                            } else if (lastReceivedPacket.payload.indexOf("Login valid for") > 0) {
                                logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Winlink", "---> Login Succesfull");
                                lastMsgRxTime = millis();
                                winlinkStatus = 5;
                                displayShow(" WINLINK>", "", " LOGGED !!!!", 2000);
                                cleanOutputAckRequestBuffer("WLNK-1");
                                menuDisplay = 5000;
                            } else if (winlinkStatus == 5 && lastReceivedPacket.payload.indexOf("Log off successful") == 0) {
                                logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "Winlink", "---> Log Out");
                                lastMsgRxTime = millis();
                                displayShow(" WINLINK>", "", "    LOG OUT !!!", 2000);
                                cleanOutputAckRequestBuffer("WLNK-1");
                                lastChallengeTime = 0;
                                winlinkStatus = 0;
                            } else if ((winlinkStatus == 5) && (lastReceivedPacket.payload.indexOf("Log off successful") == -1) && (lastReceivedPacket.payload.indexOf("Login valid") == -1) && (lastReceivedPacket.payload.indexOf("Login [") == -1) && (lastReceivedPacket.payload.indexOf("ack") == -1)) {
                                lastMsgRxTime = millis();
                                displayShow("<WLNK Rx >", "", lastReceivedPacket.payload, 3000);
                                saveNewMessage(1, lastReceivedPacket.sender, lastReceivedPacket.payload);
                            }
                        } else {
                            if (!Config.simplifiedTrackerMode) {
                                lastMsgRxTime = millis();

                                #ifdef HAS_TFT
                                    displayShow("< MSG Rx >", "From --> " + lastReceivedPacket.sender, lastReceivedPacket.payload, 3000);
                                #else
                                    displayShow("< MSG Rx >", "From --> " + lastReceivedPacket.sender, lastReceivedPacket.payload, "", "", "", 3000);
                                #endif

                                if (!lastReceivedPacket.ack && !lastReceivedPacket.rej && freshMessage(lastReceivedPacket)) {
                                    saveNewMessage(0, lastReceivedPacket.sender, lastReceivedPacket.payload);
                                }
                            }
                        }
                    } else {
                        rxBlink();
                        #ifdef HAS_APRS_PAGES
                            PAGES_Utils::onAprsPacket(lastReceivedPacket, millis());
                        #endif
                        if (lastReceivedPacket.hasPosition && !Config.simplifiedTrackerMode) {
                            GPS_Utils::calculateDistanceCourse(lastReceivedPacket.sender, lastReceivedPacket.latitude, lastReceivedPacket.longitude);
                        }
                        // Boletines y mensajes de grupo (BLNn, ALL, QST, CQ, NWS, SKY): se muestran y se guardan, sin acuse nunca.
                        // El mismo boletin se repite cada pocos minutos: solo una vez cada 30.
                        if (lastReceivedPacket.type == 1 && !Config.simplifiedTrackerMode && APRS_Rules::isGroupAddressee(lastReceivedPacket.addressee.c_str())) {
                            static APRS_Rules::BulletinSeen bulletinsSeen;
                            String group = lastReceivedPacket.addressee;
                            group.trim();
                            String body = lastReceivedPacket.payload;
                            int idAt = body.lastIndexOf('{');
                            if (idAt >= 0) body = body.substring(0, idAt);           // un identificador en un boletin no se confirma
                            body.trim();
                            if (body.length() > 0 && bulletinsSeen.fresh(lastReceivedPacket.sender.c_str(), group.c_str(), body.c_str(), millis())) {
                                #ifdef HAS_TFT
                                    displayShow("< " + group + " >", "From --> " + lastReceivedPacket.sender, body, 3000);
                                #else
                                    displayShow("< " + group + " >", "From --> " + lastReceivedPacket.sender, body, "", "", "", 3000);
                                #endif
                                saveNewMessage(0, lastReceivedPacket.sender, "[" + group + "] " + body);
                            }
                        }
                        if (Config.notification.buzzerActive && Config.notification.stationBeep && !digipeaterActive) {
                            if (Config.notification.bellRings && lastReceivedPacket.type == 1) {                      // mensaje para otra estacion o boletin
                                const bool bulletin = lastReceivedPacket.addressee.startsWith("BLN") || lastReceivedPacket.addressee.startsWith("NWS");
                                NOTIFICATION_Utils::bell(bulletin ? Bell::BELL_BULLETIN : Bell::BELL_MSG_OTHER);
                            } else {
                                NOTIFICATION_Utils::stationHeardBeep();
                            }
                        }
                    }
                }
            }
        }
    }

}