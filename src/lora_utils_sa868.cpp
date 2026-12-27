/* Copyright (C) 2026 Manuel - EA7JRS
 *
 * This file is part of APRS LoRa+ (LoRa APRS Tracker fork).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * LoRa_Utils para la LilyGO T-TWR Plus: la misma interfaz que usa el resto del firmware, pero la radio es el SA868 (FM) con los
 * modems del ESP32-S3: APRS AFSK 1200 (modo 0, el analogico de VHF), APRS FSK 9600 G3RUH (modo 1) y M17 (modo 10: el APRS va en
 * paquetes M17 de protocolo APRS, y se oyen los SMS y los indicativos / posiciones de las emisiones M17), DAPNET, CW, FM de voz y
 * satelites de FM / APRS (modo SAT: el VFO de FM sigue al satelite, FM_Utils::sat*). No hay LoRa, WSPR ni LR-FHSS.
 */

#ifdef HAS_SA868

#include "rgb_led.h"
#include <Arduino.h>
#include <SPI.h>          // RadioLib se sigue compilando (otras partes lo incluyen) y necesita SPI en el buscador de librerias
#include <logger.h>
#include "notification_utils.h"
#include "ble_control.h"
#include "configuration.h"
#include "board_pinout.h"
#include "pages_utils.h"
#include "lora_utils.h"
#include "sa868_radio.h"
#include "display.h"
#include "dapnet_utils.h"
#include "fm_utils.h"
#include "sat_config.h"
#include "sat_rx.h"
#include "ais_utils.h"

extern logging::Logger  logger;
extern Configuration    Config;

bool operationDone   = true;
bool transmitFlag    = true;

namespace LoRa_Utils {

    static constexpr int POWER_LOW_DBM  = 30;       // ~1 W
    static constexpr int POWER_HIGH_DBM = 32;       // ~1,6 W (la placa admite 1,8 W, pero se calienta)
    static long catRxHz = 0, catTxHz = 0;           // CAT (Hamlib): frecuencia en RAM; 0 = la de la configuracion

    void setFlag() { operationDone = true; }

    int  validPower(int requested) { return requested > (POWER_LOW_DBM + POWER_HIGH_DBM) / 2 ? POWER_HIGH_DBM : POWER_LOW_DBM; }
    int  getPower()                 { return Config.sa868.highPower ? POWER_HIGH_DBM : POWER_LOW_DBM; }
    int  powerMin()                 { return POWER_LOW_DBM; }
    int  powerMax()                 { return POWER_HIGH_DBM; }

    int  setProfilePower(int requested) {
        const bool high = validPower(requested) == POWER_HIGH_DBM;
        if (high != Config.sa868.highPower) {
            Config.sa868.highPower = high;
            SA868::applyConfig();
            Config.writeFile();
        }
        return getPower();
    }

    bool fskAvailable()             { return true; }        // APRS FSK 9600 (G3RUH) por el audio plano del SA868
    bool m17Available()             { return true; }        // M17 (4FSK 4800 simbolos/s) por el mismo audio plano
    bool dapnetAvailable()          { return true; }        // POCSAG de banda base por el audio plano (144,8625 VHF / 439,9875 UHF)
    bool fmAvailable()              { return true; }        // modo FM (voz)
    bool aisAvailable()             { return !SA868::ready() || !SA868::uhf(); }     // AIS (161,975 / 162,025 MHz): con el modulo de VHF
    bool cwAvailable()              { return true; }        // CW A1A (portadora con el PTT) o MCW en VHF / UHF: modo MORSE
    bool wsprAvailable()            { return false; }       // WSPR, FT8, FT4, FST4W: el SA868 no hace pasos de 1,46 Hz
    void cwSelect(bool beacon)      { SA868::cwSelect(beacon); }
    void cwKey(bool on) {
        NOTIFICATION_Utils::lightTx(on);
        NOTIFICATION_Utils::lightMorse(on);
        SA868::cwKey(on);
    }
    void cwEnd()                    { SA868::cwEnd(); transmitFlag = true; operationDone = true; }
    bool cwSetPower(int)            { return false; }       // el SA868 solo tiene potencia alta / baja
    int  cwMinPower()               { return 0; }
    bool wsprBegin(uint32_t, int)   { return false; }
    bool wsprStart(uint32_t)        { return false; }
    void wsprTone(uint32_t)         {}
    void wsprEnd()                  {}
    bool lrfhssAvailable()          { return false; }
    int  lrfhssSend(const uint8_t*, size_t, int, uint8_t, uint16_t) { return -1; }
    bool cwRxBegin()                { return SA868::cwRxBegin(); }
    float cwRxLevel()               { return SA868::cwRxLevel(); }
    int   cwRxShift(int)            { return 0; }                   // sin busqueda de centro: la T-TWR tiene el ZIN
    int   cwRxTone()                { return SA868::cwRxTone(); }   // ZIN para sintonizar sobre el pitch (solo T-TWR)
    void cwRxEnd()                  { SA868::cwRxEnd(); }
    bool satRxAvailable()           { return false; }
    bool satRxBegin(const SatRxParams&) { return false; }
    bool satRxTune(int64_t)         { return false; }
    float satRxLevel()              { return -200.0f; }
    int  satRxPoll(uint8_t*, size_t, size_t& len, int&, float&, int&) { len = 0; return 0; }
    void satRxEnd()                 {}
    bool satTxBegin(const SatTxParams&) { return false; }
    bool satTxCarrier(bool, int64_t) { return false; }
    int  satTxAx25(const char*)     { return -1; }
    int  satTxLora(const uint8_t*, size_t, uint32_t& airMs) { airMs = 0; return -1; }
    uint32_t satTxLoraAirMs(size_t) { return 0; }
    void satTxEnd()                 {}

    long profileFreqHz()            { return Config.sa868.rxFreqHz; }
    long liveFreqHz()               { return catRxHz > 0 ? catRxHz : SA868::rxFreqHz(); }
    void rxModemInfo(uint8_t& modem, long& bitrate) {           // T-TWR: AFSK 1200 / G3RUH 9600 son AX.25; M17, 9600 bit/s
        if (SA868::modeM17()) { modem = 9; bitrate = 9600; return; }
        modem = 1; bitrate = SA868::mode9600() ? 9600 : 1200;
    }       // la del modo (9600: perfil FSK; M17, DAPNET, FM: la suya)
    long ppmCorrectionHz(long hz)   { return SA868::ppmCorrectionHz(hz); }     // el cristal del SA868: emision y recepcion
    double ppmCorrectionHzExact(long hz) { return (double)hz * (double)Config.radioPpm1000 / 1e9; }

    void retune() {
        catRxHz = catTxHz = 0;
        SA868::applyConfig();
    }

    // El SA868 (T-TWR) no usa el perfil FSK del SX126x (su G3RUH 9600 lo da el modem FM): el conmutador 4800/9600 no aplica aqui.
    float setFskRate(bool)  { return 0.0f; }
    float toggleFskRate()   { return 0.0f; }

    bool setLiveFreqHz(long hz) {
        if (!SA868::validFreq(hz)) return false;
        if (SA868::modeFm()) return FM_Utils::setVfoHz(hz);     // CAT (Hamlib) en FM: sintoniza el VFO
        if (!SA868::setFrequencies(hz, hz)) return false;
        catRxHz = catTxHz = hz;
        return true;
    }

    bool selectLoraIndex(uint8_t)   { return false; }
    void syncAisProfile()           {}
    bool isAisActive()              { return false; }

    void changeFreq() {
        char f[24];
        snprintf(f, sizeof(f), "%.4f MHz", liveFreqHz() / 1e6);
        displayShow("VHF FREQ>", "", f, "Change it in", "the WebUI (SA868)", "", 2000);
    }

    void setup() {
        if (!SA868::begin()) {
            displayShow("SA868 ERROR", "", "Radio module", "not answering", "", "", 3000);
            return;
        }
        logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, "SA868", "%s ready", SA868::modemName());
        FM_Utils::encoderBegin();                           // encoder: pagina FM y radio comercial (BCAST)
        if (SA868::modeFm()) FM_Utils::begin();
    }

    // Cada modo emite solo lo suyo: en esta placa, APRS AFSK 1200 (modo 0), APRS FSK 9600 G3RUH (modo 1) y M17 (modo 10)
    bool aprsTxAllowed() {
        if (Config.operatingMode == MODE_FM) return Config.fm.aprsBeacon;      // FM: solo si se piden balizas APRS durante la voz
        if (Config.operatingMode == MODE_SAT) return FM_Utils::satAprs();      // SAT: mensajes y acuses por un digipetidor APRS (ISS)
        return isAprsMode(Config.operatingMode);
    }

    // Escuchar antes de transmitir: silenciador abierto o datos AFSK en el aire. Espera con reintentos aleatorios hasta el tope
    // de la WebUI (cadWaitSec) y emite igualmente al agotarlo, como en LoRa
    static void waitClearChannel() {
        const uint32_t start = millis(), maxWait = (uint32_t)Config.cadWaitSec * 1000UL;
        bool shown = false;
        while (SA868::channelBusy()) {
            if (millis() - start > maxWait) {
                logger.log(logging::LoggerLevel::LOGGER_LEVEL_WARN, "SA868 Tx", "Channel busy for too long, transmitting anyway");
                return;
            }
            if (!shown) { displayShow("<<< DCD >>>", "Waiting for", "free channel...", 0); shown = true; }
            delay(random(50, 250));
        }
        delay(random(0, 100));                      // persistencia: no emitir todos a la vez cuando el canal se libera
    }

    void sendNewPacket(const String& newPacket) {
        if (!aprsTxAllowed()) {
            logger.log(logging::LoggerLevel::LOGGER_LEVEL_WARN, "SA868 Tx", "APRS packet dropped: mode %d is not an APRS mode", (int)Config.operatingMode);
            return;
        }
        if (!SA868::ready()) {
            logger.log(logging::LoggerLevel::LOGGER_LEVEL_ERROR, "SA868 Tx", "Radio module not ready: %s", newPacket.c_str());
            return;
        }
        if (Config.cadActive) waitClearChannel();
        logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, SA868::modemName(), "Tx ---> %s", newPacket.c_str());

        if (Config.ptt.active) {                    // PTT externo (amplificador)
            digitalWrite(Config.ptt.io_pin, Config.ptt.reverse ? LOW : HIGH);
            delay(Config.ptt.preDelay);
        }
        if (Config.notification.ledTx) digitalWrite(Config.notification.ledTxPin, HIGH);
        if (Config.notification.buzzerActive && Config.notification.txBeep) NOTIFICATION_Utils::beaconTxBeep();

        BLE_Control::rfEvent('t');                  // luz TX de la app (EA7JRS)
        RGB_LED::tx(true);
        const bool sent = SA868::modeFm() ? FM_Utils::aprsTransmit(newPacket.c_str()) : SA868::transmit(newPacket.c_str());
        BLE_Control::rfEvent('i');
        RGB_LED::tx(false);
        transmitFlag = true;
        if (sent) {
            #ifdef HAS_APRS_PAGES
                PAGES_Utils::onTx((int)newPacket.length());
            #endif
        } else {
            logger.log(logging::LoggerLevel::LOGGER_LEVEL_ERROR, "SA868 Tx", "Packet not valid for AX.25 or too long: %s", newPacket.c_str());
        }

        if (Config.notification.ledTx) digitalWrite(Config.notification.ledTxPin, LOW);
        if (Config.ptt.active) {
            delay(Config.ptt.postDelay);
            digitalWrite(Config.ptt.io_pin, Config.ptt.reverse ? HIGH : LOW);
        }
    }

    void wakeRadio()  { SA868::wake(); }
    void sleepRadio() { SA868::sleep(); }

    // Las tramas llegan ya decodificadas de la tarea de recepcion; se repone la cabecera LoRa APRS que espera el resto de la aplicacion
    ReceivedLoRaPacket receivePacket() {
        ReceivedLoRaPacket rx;
        rx.rssi = 0; rx.snr = 0; rx.freqError = 0;
        if (Config.operatingMode == MODE_AIS) {            // AIS: los mensajes al receptor AIS (lista de barcos, alarmas, NMEA)
            uint8_t m[AisCore::MAX_MSG_BYTES];
            size_t n = 0; char ch = 'A';
            while (SA868::popAis(m, n, ch)) AIS_Utils::onMessage(m, n * 8, ch, AIS_Utils::SRC_RADIO);
            return rx;
        }
        if (Config.operatingMode == MODE_DAPNET) {         // POCSAG: los bytes del demodulador al decodificador de siempre
            uint8_t block[128];
            const size_t n = SA868::popDapnet(block, sizeof(block));
            if (n) DAPNET_Utils::feed(block, n, SA868::rssi());
            return rx;
        }
        String tnc2;
        int rssi = 0;
        if (SA868::popFrame(tnc2, rssi)) {
            logger.log(logging::LoggerLevel::LOGGER_LEVEL_INFO, SA868::modemName(), "Rx ---> %s", tnc2.c_str());
            rx.text = String("\x3c\xff\x01") + tnc2;
            rx.rssi = rssi;
            if (FM_Utils::satOn()) {                        // APRS por satelite (ISS): al registro del modo SAT y a la lista de estaciones
                FM_Utils::satOnFrame();
                SATRX_Utils::logExternal(tnc2.c_str(), rssi);
            }
        }
        return rx;
    }

    ReceivedLoRaPacket receiveFromSleep() { return receivePacket(); }
}

#endif
