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

#ifndef CONFIGURATION_H_
#define CONFIGURATION_H_

#include <Arduino.h>
#include <vector>
#include <FS.h>
#include "ssdv_config.h"                                            // HAS_SSDV / HAS_RTTY / NO_IMAGE_MODES segun la placa


class WiFiAP {
public:
    bool    active;
    String  password;
    int     webMode;                            // acceso a la WebUI: 0 = solo su punto de acceso (actual); 1 = en modo config se une a la red local (usa las credenciales de KISS/OTA) y se abre por http://aprs-lora-plus.local; 2 = WebUI siempre accesible en la red local (mas consumo) (EA7JRS)
};

// Actualizacion del firmware (5.3.1): WiFi de casa para buscar versiones nuevas y opciones automaticas
// KISS por WiFi (5.3.2): servidor TCP (y UDP opcional) en la red WiFi a la que se une el tracker (la misma de la actualizacion de firmware)
class KissNetConfig {
public:
    bool    enabled;            // apagado por defecto (la WiFi consume y impide el sueno profundo)
    int     tcpPort;            // puerto TCP KISS (8001 por defecto, como Dire Wolf)
    int     udpPort;            // puerto UDP; 0 = sin UDP
    String  allowed;            // direcciones IP permitidas (o prefijos acabados en punto); vacio = cualquiera de la red
};

// CAT por WiFi (Hamlib/rigctld): servidor TCP compatible con el modelo "NET rigctl" de Hamlib, en la misma red WiFi que KISS
class CatConfig {
public:
    bool    enabled;            // WiFi: apagado por defecto
    bool    usb;                // CAT por el puerto USB (serie), apagado por defecto; aplica al reiniciar (silencia el log)
    int     port;               // puerto TCP (4532 por defecto, como rigctld)
    String  allowed;            // direcciones IP permitidas (o prefijos acabados en punto); vacio = cualquiera de la red
    bool    pttBeacon;          // PTT 1 emite una baliza APRS (apagado por defecto)
    int     tuneKHz;            // ventana de sintonia en kHz alrededor de la frecuencia del perfil (0 = el cliente no puede cambiar la frecuencia)
};

// Salida NMEA por UART hacia un conversor TTL->RS422 (plotter Garmin): pin TX y velocidad. Solo las placas con NMEA_OUTPUT (T-Beam S3 Supreme); aplica al reiniciar
class NmeaUartConfig {
public:
    int     txPin;              // GPIO TX; -1 = sin salida por UART
    int     baud;               // 4800, 9600 o 38400 (velocidad de AIS)
};

// Vigilancia de grupo (estilo ARTS) y emergencia remota (estilo EAI)
class TeamConfig {
public:
    bool    watchActive;        // vigila a las estaciones de la lista y avisa al entrar/salir de alcance
    String  watchCalls;         // indicativos separados por comas o espacios (maximo 5); sin SSID = cualquier SSID
    int     timeoutMin;         // minutos sin oirla para darla por fuera de alcance
    int     maxKm;              // distancia maxima en km (0 = sin limite)
    int     pollSec;            // 0 = solo escucha; >= 60: envia "ping" a quien no se oye desde hace ese tiempo
    bool    eaiActive;          // permite la emergencia remota por mensaje APRS
    String  eaiCalls;           // quien puede activarla (maximo 5 indicativos)
    String  eaiCode;            // codigo (4-12 caracteres) que debe llevar el mensaje "EAI <codigo>"
    int     eaiMinutes;         // duracion de la emergencia remota (1-50 min)
};

class FwUpdate {
public:
    bool    enabled;                    // interruptor maestro del WiFi domestico (STA): off = el equipo no se une a la red local aunque KISS/CAT/rotor/WebUI-LAN lo pidan (ahorro de bateria, permite sueno profundo). On por defecto (EA7JRS)
    String  ssid;                       // red WiFi (cliente) de casa: la usan el KISS por WiFi, el rotor y la descarga de satelites (el nombre de la clase es historico)
    String  password;
};

class Beacon {
public:
    String  callsign;
    String  symbol;
    String  overlay;
    String  micE;
    String  comment;
    bool    smartBeaconActive;
    byte    smartBeaconSetting;
    bool    gpsEcoMode;
    String  profileLabel;
    String  status;
    int     interval            = 20;       // intervalo de baliza fija de este perfil (min); con SmartBeacon desactivado. Minimo 20 en los perfiles APRS (EA7JRS). El perfil AIS no lo usa (ritmo ITU-R M.1371)

    // Perfil nautico AIS (solo el perfil con aisProfile = true; ver ais_vessel.h)
    bool        aisProfile      = false;
    uint8_t     aisVesselType   = 0;        // indice de la tabla de embarcaciones (clase AIS, SSID y simbolo salen de ahi)
    String      aisName;                    // nombre de la embarcacion (max. 20 caracteres)
    String      aisCall;                    // distintivo de llamada maritimo del MMSI (max. 7; vacio = el indicativo APRS)
    uint8_t     aisCallOk       = 0;        // distintivo comprobado: 0 no, 1 MarineTraffic, 2 MARS de la UIT (mtcheck)
    String      aisCallPair;                // par comprobado "224123456/EBXY"; si cambia el MMSI o el distintivo, deja de valer
    bool        aisCallUnverified = false;  // emitir el distintivo sin comprobar (con aviso)
    String      aisMtKey;                   // clave de la API de MarineTraffic (40 hex)
    uint32_t    aisMmsi         = 0;        // 9 digitos; 0 = no definido (no se envian datos estaticos)
    uint16_t    aisLength       = 0;        // eslora (m)
    uint16_t    aisBeam         = 0;        // manga (m)
    float       aisDraft        = 0.0f;     // calado (m)
};

class Display {
public:
    bool    showSymbol;
    bool    ecoMode;
    int     timeout;
    bool    turn180;
    uint8_t theme       = 0;    // pantallas a color: 0 oscuro, 1 claro, 2 automatico (claro de dia, oscuro de noche; sol en la posicion del GPS)
    uint8_t splash      = 1;    // bienvenida en las pantallas a color (Heltec Wireless Tracker, T-Deck): 1 logo de la app a todo color (de serie), 0 logo de las OLED en color
    uint8_t alertPopup  = 1;    // avisos oficiales (meteorologia, tsunamis, terremotos, tiempo espacial, SAME): ventana desde este nivel (1 amarillo, 2 naranja, 3 rojo, 4 nunca) (EA7JRS)
    uint8_t alertBuzz   = 3;    // y zumbador desde este nivel (4 = nunca)
    uint8_t rgbLed      = 1;    // LED RGB de la placa (T-TWR Plus): 0 apagado, 1 bajo, 2 medio, 3 alto (EA7JRS)
};

class Battery {
public:
    bool    sendVoltage;
    bool    voltageAsTelemetry;
    bool    sendVoltageAlways;
    bool    monitorVoltage;
    float   sleepVoltage;
    uint8_t saveBelow   = 15;   // ahorro automatico: descargando y por debajo de este % la pantalla se apaga sola (0 = no) (EA7JRS)
};

class Winlink {
public:
    String  password;
};

class Telemetry {
public:
    bool    active;
    bool    sendTelemetry;
    float   temperatureCorrection;
};

class Notification {
public:
    bool    ledTx;
    int     ledTxPin;
    bool    ledMessage;                         // LED verde (Rx): parpadea mientras haya mensajes sin leer (y alarma de emergencia)
    int     ledMessagePin;
    bool    ledRxBeacon;                        // LED verde (Rx): destello corto por cada paquete recibido de otra estacion (balizas...)
    bool    ledTxCw;                            // modo CW: LED rojo (Tx) = portadora emitida (tecla pulsada, macros, baliza CW)
    bool    ledRxCw;                            // modo CW: LED verde (Rx) = senal CW recibida
    bool    flashCw;                            // modo CW: flash blanco = lampara Morse (manipulador y entrenador)
    bool    flashEmergency;                     // flash blanco: estroboscopio con una alarma de emergencia o la baliza SOS propia (necesita el flash activo)
    bool    ledFlashlight;
    int     ledFlashlightPin;
    bool    buzzerActive;
    int     buzzerPinTone;
    int     buzzerPinVcc;
    bool    bootUpBeep;
    bool    txBeep;
    bool    messageRxBeep;
    bool    stationBeep;
    bool    lowBatteryBeep;
    bool    shutDownBeep;
    bool    bellRings;                          // melodias de campana APRS (estilo Yaesu FTM-400DR) en lugar de pitidos simples
};

class LoraType {
public:
    long    frequency;
    int     spreadingFactor;
    long    signalBandwidth;
    int     codingRate4;
    int     power;
    bool    ais             = false;        // perfil LoRa fijo del perfil nautico AIS (siempre SF9 / CR 4/5)
    bool    fsk             = false;        // true = packet AX.25 FSK G3RUH (9600 bd) en lugar de LoRa (no disponible en LLCC68)
    float   fskBitRate      = 9.6f;         // kbps (9.6 = G3RUH estandar)
    float   fskFreqDev      = 3.0f;         // kHz (desviacion de frecuencia)
    float   fskRxBandwidth  = 39.0f;        // kHz (ancho de banda del receptor; valor valido en SX126x y SX127x)
    int     iaruRegion      = 1;            // region IARU (1, 2, 3) usada por la WebUI para el plan de bandas
    long    fskFrequency    = 0;            // APRS FSK: frecuencia propia del perfil (Hz); 0 = la del perfil LoRa (configuraciones anteriores)
    int     fskPower        = 0;            // APRS FSK: potencia propia del perfil (dBm); 0 = la del perfil LoRa
    int     fskIaruRegion   = 1;            // region IARU del perfil FSK (plan de bandas de la WebUI)
    int     fskShaping      = 1;            // filtro gaussiano del transmisor FSK: 0 sin filtro (FSK), 1 BT 0,5 (GFSK, G3RUH), 2 BT 0,3 (GMSK), 3 BT 0,7, 4 BT 1,0
    int     fskFec          = 0;            // protocolo de emision FSK: 0 AX.25, 1 FX.25 (16 bytes de control), 2 FX.25 (32), 3 FX.25 (64), 4 IL2P. La recepcion entiende AX.25 y FX.25 siempre
};

// Region IARU automatica: la region (1, 2, 3) de todos los perfiles se ajusta sola segun la posicion GPS (plan de bandas incluido)
class IaruAutoConfig {
public:
    int     mode;               // 0 = apagada (por defecto, region a mano en la WebUI), 1 = al arrancar y bajo peticion, 2 = ademas en marcha (al cruzar un limite)
    bool    confirm;            // true = pide confirmacion en pantalla antes de cambiar una frecuencia; false = la aplica directamente
};

class PTT {
public:
    bool    active;
    int     io_pin;
    int     preDelay;
    int     postDelay;
    bool    reverse;
};

// Modo de funcionamiento, elegido al arrancar tras el mensaje de bienvenida
// Nombre del modo APRS principal: en la T-TWR (radio FM SA868) MODE_APRS_LORA es APRS analogico AFSK 1200
#ifdef HAS_SA868
    #define APRS_MAIN_MODE_NAME "APRS AFSK 1200"
#else
    #define APRS_MAIN_MODE_NAME "APRS LoRa"
#endif
enum { MODE_APRS_LORA = 0, MODE_APRS_FSK = 1, MODE_MORSE = 2, MODE_WSPR = 3, MODE_LRFHSS = 4, MODE_DAPNET = 5, MODE_FT8 = 6, MODE_FT4 = 7, MODE_FST4W = 8, MODE_SAT = 9, MODE_M17 = 10, MODE_FM = 11, MODE_AIS = 12, MODE_SSDV = 13, MODE_RTTY = 14 };
#ifdef HAS_SA868
    #define DEFAULT_MODE MODE_FM                // T-TWR: emisora de voz de serie (Manuel, 2026-11-10)
#else
    #define DEFAULT_MODE MODE_APRS_LORA
#endif

// Modos que emiten APRS (balizas, mensajes, KISS...): LoRa (AFSK 1200 en la T-TWR), FSK 9600, M17 (T-TWR) y FM (T-TWR: voz;
// el APRS sale por la frecuencia APRS y vuelve al canal de voz, sin digipeater)
inline bool isAprsMode(int mode) { return mode == MODE_APRS_LORA || mode == MODE_APRS_FSK || mode == MODE_M17 || mode == MODE_FM; }

// Baliza WSPR (modo WSPR): mensaje tipo 1 con el indicativo del perfil de baliza (sin SSID), locator de 4 caracteres y potencia
class WSPRConfig {
public:
    int     freqHz;                             // frecuencia central (dial + 1500 Hz); 70 cm: dial 432,300 MHz -> 432301500
    int     corrHz;                             // correccion medida del oscilador (Hz, se suma a la frecuencia)
    bool    useGlobalPpm;                       // true: la correccion es la global en ppm (radioPpm1000) aplicada a la frecuencia WSPR; false: corrHz
    int     powerDbm;                           // potencia del mensaje y de la radio: 0, 3, 7, 10, 13, 17 o 20
    int     intervalMin;                        // una emision cada N minutos (par: 2, 4, 6, 10, 12, 20, 30, 60)
    String  locator;                            // locator fijo de 4 o 6 caracteres; vacio = el del GPS
    String  callsign;                           // indicativo del mensaje WSPR; vacio = el de la baliza sin SSID. Admite compuestos (EA8/EA7JRS, EA7JRS/P): tipos 2 y 3
    bool    locator6;                           // locator de 6 caracteres: alterna el mensaje tipo 1 (locator de 4) con el tipo 3 (hash del indicativo + locator de 6)
    bool    dither;                             // afinado de tonos: cada simbolo en dos tramos (dos pasos del PLL) para acercar la separacion a 1,4648 Hz
    bool    screenOff;                          // apaga la pantalla durante la emision (menos consumo y calor junto al TCXO)
    int     driftTenths;                        // compensacion de deriva en decimas de Hz/min (-200..200); positivo = la frecuencia sube durante la emision
    bool    perPower;                           // usa la tabla por potencia en lugar de corrHz y driftTenths
    int     ppCorrHz[7];                        // offset (Hz) para 0, 3, 7, 10, 13, 17 y 20 dBm
    int     ppDriftTenths[7];                   // compensacion de deriva (0,1 Hz/min) para 0, 3, 7, 10, 13, 17 y 20 dBm
};

// GPS: ajustes del receptor GNSS. u-blox M10 (MAX-M10S): todos; L76K (CASIC): solo constelaciones GPS/BeiDou/GLONASS y tasa. Se aplican al arrancar.
class GPSConfig {
public:
    int     gnssMask;                           // bits: 1 GPS, 2 Galileo, 4 BeiDou, 8 GLONASS, 16 QZSS, 32 SBAS
    bool    assistNow;                          // AssistNow Autonomous (A-GPS offline del M10)
    int     dynModel;                           // modelo dinamico: 0 portatil, 2 estacionario, 3 peaton, 4 automovil, 5 mar, 6/7/8 aereo <1/2/4 g, 9 muneca
    int     rateMs;                             // periodo entre medidas (ms): M10 500, 1000, 2000, 5000 o 10000; L76K 200, 250, 500 o 1000 (maximo 5 Hz)
    int     minElev;                            // elevacion minima de satelite (grados, 0-30)
    int     staticHoldCms;                      // static hold: velocidad (cm/s); 0 = valor del firmware del receptor
    int     staticHoldDistM;                    // static hold: distancia de salida (m)
    bool    posHold;                            // congelar por software la posicion de la baliza con el equipo parado (red de seguridad para GPS sin static hold)
    bool    sbasDiffCorr;                       // SBAS: usar correcciones diferenciales
    bool    sbasRanging;                        // SBAS: usar los satelites GEO como fuente de medida
    bool    sbasIntegrity;                      // SBAS: usar informacion de integridad
    bool    ppsEnabled;                         // salida de pulso (timepulse TP1)
    int     ppsFreqHz;                          // frecuencia del pulso (Hz): 1, 2, 5 o 10
    int     ppsLenMs;                           // anchura del pulso (ms)
    bool    ppsRising;                          // true: flanco de subida al inicio del segundo; false: de bajada
    int     ppsCableDelayNs;                    // retardo del cable de antena (ns)
    int     ppsUserDelayNs;                     // retardo de usuario del pulso (ns)
    int     cnMask;                             // receptor CASIC (Quectel L76K): constelaciones, bits 1 GPS, 4 BeiDou, 8 GLONASS (QZSS siempre activo; sin Galileo ni SBAS)
    bool    nmeaLean;                           // L76K: salida NMEA reducida (GGA, RMC, GSV, antena): menos trafico serie, imprescindible por encima de 1 Hz
};

// Baliza LR-FHSS de propagacion, modo propio, independiente del WSPR; DESACTIVADO por defecto y reservado en la WebUI hasta su autorizacion (solo SX1262/SX1268; solo transmision): "PB1 indicativo locator-de-6 potencia"
// Receptor de buscapersonas DAPNET (modo DAPNET): POCSAG, solo recepcion
class DAPNETConfig {
public:
    int     freqHz;                             // frecuencia de recepcion (Hz); DAPNET: 439,9875 MHz en la mayor parte de Europa
    int     baud;                               // velocidad POCSAG: 512, 1200 o 2400 baudios
    int     devTenthsKHz;                       // desviacion FSK en decimas de kHz (POCSAG: +-4,5 kHz = 45)
    int     rxBwTenthsKHz;                      // ancho de banda de recepcion en decimas de kHz (valores del SX126x: 117, 146, 195, 234, 293)
    String  rics;                               // RIC propios separados por coma (0 a 2097151); el 8 (identificacion de transmisores) se muestra siempre
    bool    monitorAll;                         // mostrar todos los mensajes que se reciban, sean para ti o no
    bool    timeSync;                           // poner el reloj con la hora UTC que difunde DAPNET cuando no hay hora GPS
    int     charset;                            // 0 = ASCII, 1 = aleman ISO 646 (DIN 66003)
};

// Radio FM SA868 de la LilyGO T-TWR Plus (Manuel - EA7JRS): APRS AFSK 1200 baudios en VHF (o UHF). Solo se lee y se guarda en las
// placas con HAS_SA868; en el resto el grupo no aparece en el fichero
class Sa868Config {
public:
    int     rxFreqHz;                           // frecuencia de recepcion (Hz); APRS: 144,800 MHz en Europa, 144,390 MHz en Norteamerica
    int     txFreqHz;                           // frecuencia de emision (Hz); normalmente la misma
    bool    highPower;                          // potencia alta (Rev2.0: pin H/L del modulo; la Rev2.1 no la puede cambiar)
    bool    wide;                               // ancho de banda: true = Wide 25 kHz, false = Narrow 12,5 kHz (por defecto, APRS)
    int     volume;                             // volumen del altavoz y del audio hacia el ESP32 (1..8)
    int     squelch;                            // silenciador del modulo (0 = abierto .. 8); con 0 el demodulador oye tambien las senales mas debiles
    int     txLevel;                            // nivel del audio AFSK hacia el modulo (1..100 %): ajusta la desviacion
    int     txLevel9600;                        // nivel de la banda base G3RUH en el modo APRS FSK 9600 (1..100 %): unos 3 kHz de desviacion
    int     fec;                                // protocolo en AFSK 1200: 0 AX.25, 1..3 FX.25 (16 / 32 / 64 bytes de control), 4 IL2P (en 9600, el del perfil FSK)
    int     txDelayMs;                          // banderas delante de la trama (TXDELAY)
    int     txTailMs;                           // banderas detras de la trama
    bool    filters;                            // filtros de voz del modulo (pre/desenfasis, paso alto y paso bajo) activos
    bool    speaker;                            // se oye por el altavoz lo que entra por la radio
    int     revision;                           // placa: 0 = deteccion automatica, 20 = Rev2.0, 21 = Rev2.1
    int     iaruRegion;                         // region IARU de las frecuencias (canales de 2 m de cada region; la region automatica la cambia)
    int     m17FreqHz;                          // modo M17: frecuencia (Hz; 0 = la sugerida por la IARU R1: 144,875 MHz en VHF, 433,475 MHz en UHF)
    int     m17Can;                             // modo M17: Channel Access Number (0..15)
    int     txLevelM17;                         // modo M17: nivel de la banda base 4FSK (1..100 %): unos 2,4 kHz de desviacion en los simbolos +-3
    int     dapnetFreqHz;                       // modo DAPNET: frecuencia POCSAG (Hz; 0 = 144,8625 MHz en VHF, 439,9875 MHz en UHF)
    int     dapnetHpfHz;                        // modo DAPNET: corte del acoplo de alterna de la entrada de audio que se compensa (Hz; 0 = sin compensar)
    bool    cwMcw;                              // modo MORSE: false = A1A (portadora on / off), true = MCW (tono por el microfono del modulo)
    int     cwToneHz;                           // tono del MCW (Hz)
};

// Receptor AIS (VHF marino): modo AIS de la T-TWR (SA868) y modulo externo por UART (!AIVDM) en cualquier placa (Manuel - EA7JRS)
class AisConfig {
public:
    bool    module;                             // modulo AIS externo (dAISy, Quark-elec...) en el UART 2
    int     rxPin;                              // RX del ESP32 <- TX del modulo (-1 = sin modulo)
    int     baud;                               // 38400 (el habitual de AIS)
    int     channel;                            // T-TWR: 0 canal A (161,975), 1 canal B (162,025), 2 alternar
    int     altSec;                             // segundos en cada canal al alternar
    bool    cpaAlarm;                           // alarma de colision (CPA / TCPA)
    int     cpaTenthNm;                         // CPA minimo (decimas de milla)
    int     tcpaMin;                            // en los proximos minutos
    int     guardTenthNm;                       // zona de guardia (decimas de milla; 0 = sin zona)
    bool    distressAlarm;                      // AIS-SART, MOB y EPIRB
    int     maxAgeMin;                          // se borran los barcos que no se oyen en estos minutos
    bool    forwardNmea;                        // !AIVDM a la salida NMEA (USB, TCP, UART) y a la app (BLE)
    int     hpfHz;                              // T-TWR: acoplo de alterna de la entrada de audio a compensar (320 Hz)
};

// Tiempo de internet (OpenWeatherMap / IQAir) que baja el navegador de la WebUI y manda al tracker (/api/wxnet); la app usa sus claves
// o, si las suyas estan vacias, estas (Manuel - EA7JRS)
class NetWxConfig {
public:
    bool    on;                                 // la WebUI lo descarga mientras esta abierta
    String  owmKey;                             // OpenWeatherMap (plan gratuito)
    String  iqairKey;                           // IQAir AirVisual (Community)
    int     minutes;                            // cada cuanto (10..120)
};

// Radio comercial con un receptor I2C externo (RDA5807M, Si4703, Si4735): include/bcast_radio.h (Manuel - EA7JRS)
class BcastConfig {
public:
    static constexpr int PRESETS = 10;
    bool    enabled;                            // buscar el receptor al arrancar
    int     resetPin;                           // GPIO del RST del modulo (Si4703 y Si4735; -1 = sin conectar)
    int     band;                               // 0 FM, 1 onda media, 2 onda corta, 3 onda larga (AM solo con el Si4735)
    int     fmKHz, mwKHz, swKHz, lwKHz;         // ultima frecuencia de cada banda (kHz)
    int     volume;                             // 0..15
    bool    mono;
    bool    deemph75;                           // desenfasis de 75 us (America); si no, 50 us (Europa)
    bool    fmWide;                             // FM desde 76 MHz (Japon / Europa del Este); si no, 87,5..108
    bool    mw10k;                              // onda media en pasos de 10 kHz (America); si no, 9 kHz
    int     presets[PRESETS];                   // kHz; 0 = libre
};

// Modo FM (voz) de la T-TWR: canal del VFO, opciones y memorias (Manuel - EA7JRS)
class FmMemory {
public:
    String  name;                               // 8 caracteres
    int     rxHz;                               // 0 = memoria vacia
    int     shift;                              // -1, 0, +1
    int     offsetHz;
    int     toneMode;                           // 0 sin tono, 1 TONE, 2 TSQL, 3 DCS, 4 1750 Hz
    int     tone;                               // CTCSS en decimas de Hz
    int     dcs;                                // 23 = "023"
    bool    dcsInv;
    bool    wide;
    bool    high;
};

class FmConfig {
public:
    static constexpr int MEMORIES = 32;
    FmMemory vfo;                               // el VFO (sin nombre)
    int     stepIndex;                          // paso del VFO (FmCore::STEPS)
    bool    memMode;                            // true = memoria, false = VFO
    int     memIndex;
    int     scanResume;                         // 0 portadora, 1 tiempo (5 s), 2 parar
    bool    scanMemories;                       // true = escanea las memorias, false = la banda (scanLoHz .. scanHiHz)
    int     scanLoHz, scanHiHz;
    int     artsInterval;                       // ARTS: 15 o 25 s
    int     artsDcs;                            // ARTS: codigo DCS del grupo
    bool    cwId;                               // indicativo en CW cada 10 minutos (ARTS) y en la EAI
    int     cwWpm;
    int     eaiMode;                            // 1 intervalo (pitidos), 2 continuo (microfono abierto)
    int     eaiMinutes;                         // 1..50
    int     manDownMin;                         // hombre caido: minutos sin tocar nada (0 = apagado) -> EAI
    int     totSec;                             // tiempo maximo de emision con el PTT (0 = sin limite)
    bool    aprsBeacon;                         // balizas APRS en la frecuencia APRS (sa868.txFreqHz) durante el modo FM
    bool    qsyInBeacon;                        // anade la frecuencia, el tono y el desplazamiento del canal a la baliza (QSY de Kenwood)
    bool    squelchAuto;                        // silenciador automatico (Rev2.1: por software; Rev2.0: ajusta el nivel del modulo)
    int     nrLevel;                            // reduccion de ruido del audio recibido (Rev2.1): 0 apagada, 1 suave, 2 media, 3 fuerte
    bool    satOn;                              // el VFO sigue al satelite elegido (Config.sat.noradId): Doppler y tono del transmisor satTx
    int     satTx;                              // transmisor del satelite (indice en el archivo de datos)
    FmMemory mem[MEMORIES];
};

// Modo SAT (satelites en 70 cm): prediccion de pasos y Doppler. Los TLE y las frecuencias se descargan por WiFi (la red de Firmware update)
class SatConfig {
public:
    int     noradId;                            // satelite elegido (numero NORAD; 0 = el primero de la lista)
    int     category;                           // filtro de la lista: 0 todos, 1 70 cm, 2 LoRa / LR-FHSS / TinyGS, 3 geoestacionarios (Inmarsat: solo seguimiento), 4 favoritos, 5 2 m, 6 los de la banda de esta radio
    String  favorites;                          // favoritos: numeros NORAD separados por comas (hasta 32)
    String  groups;                             // grupos de CelesTrak que se descargan (letras de SatCore::groupName; vacio = todos): lo usan la app y la WebUI al bajar el archivo
    String  aprsPath;                           // ruta de las tramas APRS por satelite (digipetidores: ISS "ARISS", "APRSAT"...)
    int     posSource;                          // posicion de la estacion: 0 = GPS del tracker (referencia; sin fix, el movil), 1 = fusion tracker + movil, 2 = solo el movil
    int     minEl;                              // elevacion minima de un paso util (grados)
    double  lat, lon;                           // posicion fija de la estacion cuando no hay GPS (0,0 = sin definir)
    // ---- Fase 3: emision hacia el satelite (apagada por defecto; la responsabilidad de la licencia es del operador) ----
    bool    txEnabled;                          // permite emitir
    int     txMinEl;                            // no se emite por debajo de esta elevacion (grados)
    int     txPower;                            // dBm en el chip (lo limita la placa)
    int     txMinIntervalS;                     // segundos minimos entre dos emisiones
    String  txText;                             // mensaje (CW: el texto; FSK: informacion de la trama AX.25 UI; LoRa: la carga util)
    // Secuenciador de conmutacion para preamplificador / amplificador / equipo externo (-1 = no se usa)
    int     lnaPin;                             // preamplificador de RX: activo mientras se escucha, se corta antes de emitir
    int     paPin;                              // rele / amplificador: activo solo durante la emision
    int     pttPin;                             // PTT de un equipo externo: activo durante la emision
    bool    lnaRev, paRev, pttRev;              // true = activo a nivel bajo
    int     seqLeadMs;                          // preamplificador cortado y rele / PA activos -> PTT
    int     seqPreMs;                           // PTT -> portadora de RF
    int     seqPostMs;                          // fin de la RF -> PTT suelto
    int     seqTailMs;                          // PTT suelto y PA desactivado -> preamplificador de nuevo en RX
};

// Control de rotor de antenas (modo SAT): cliente de rotctld de Hamlib por TCP / WiFi, GS-232 por Bluetooth SPP, o evento BLE para la app
class RotorConfig {
public:
    bool    enabled;
    int     transport;                          // 0 = TCP (rotctld), 1 = Bluetooth SPP (GS-232)
    String  host;                               // rotctld: nombre o IP
    int     port;                               // rotctld: 4533 por defecto
    String  btName;                             // nombre Bluetooth del controlador (transporte 1)
    int     stepTenths;                         // paso minimo entre ordenes (decimas de grado)
    int     preSec;                             // segundos antes del AOS en que se coloca el rotor
    int     azOffset, elOffset;                 // correcciones (grados)
    bool    park;                               // ir a la posicion de reposo al terminar el paso
    int     parkAz, parkEl;
    bool    bleEvents;                          // enviar el evento "rot" a la app por BLE
    bool    serverEnabled;                      // servidor rotctld (Hamlib) por WiFi para GPredict: el tracker reenvia el acimut / elevacion a su rotor
    int     serverPort;                         // puerto TCP del servidor (4533 por defecto)
    int     tilt;                               // compensacion de cabeceo y alabeo: 0 = no, 1 = con el inclinometro externo (orden BLE "att")
    int     mount;                              // montaje: 0 = fijo (el azimut del rotor va referido al norte), 1 = movil (en un vehiculo: el azimut va relativo al rumbo del vehiculo)
    int     source;                             // que sigue el rotor (include/rotor_follow.h): 0 = el satelite (modo SAT), 1 = el objetivo APRS de la brujula (GO TO), 2 = un objetivo fijo guardado,
                                                // 4 = la ultima estacion APRS oida con posicion (LoRa o FSK), 5 = la ultima baliza CW con locator. Calculo desde el GPS del tracker
    String  followFilter;                       // fuente 4: indicativos que se siguen ("EA7JRS", "EA7JRS-9", "EA7*"; vacio = todos)
    int     followMaxMin;                       // fuente 4: antiguedad maxima de la estacion (minutos)
    bool    predict;                            // fuentes 1 y 4: estimar la posicion actual de una estacion en movimiento (velocidad y rumbo de su ultima posicion)
    int     predictMaxS;                        // tope de la estimacion (segundos desde la ultima posicion)
    int     targetIndex;                        // objetivo fijo elegido (0..ROTOR_TARGETS-1)
    static const int TARGETS = 8;
    struct Target {
        String  name;                           // nombre (repetidor, baliza...)
        double  lat, lon;
        int     alt;                            // m
        long    freqHz;                         // informativo (repetidor)
    };
    Target  targets[TARGETS];
};

// Balizas FT8 y FT4 (modos FT8 y FT4; solo emision, SX1262/SX1268): mensaje estandar con el indicativo del perfil de baliza, ranuras de 15 s (FT8) o 7,5 s (FT4) sincronizadas con el GPS
class FTConfig {
public:
    int     ft8FreqHz;                          // frecuencia de DIAL de FT8 (Hz); el tono 0 sale a dial + 1500 Hz. 70 cm: 432,174 MHz (WSJT-X)
    int     ft4FreqHz;                          // frecuencia de DIAL de FT4 (Hz); 0 = sin definir (el plan IARU no fija canal): no emite hasta que se rellene
    int     ft8Region;                          // region IARU (1, 2, 3) del perfil FT8 (aviso de segmento en la WebUI)
    int     ft4Region;                          // region IARU del perfil FT4
    int     fstFreqHz;                          // frecuencia de DIAL de FST4W (Hz); 0 = sin definir (no hay canal de FST4W en 70 cm en WSJT-X ni en el plan IARU): no emite hasta que se rellene
    int     fstRegion;                          // region IARU del perfil FST4W
    int     fstSeconds;                         // periodo T/R de FST4W: 120 o 300 s
    int     fstEvery;                           // una emision de FST4W cada N periodos (2..240)
    int     corrHz;                             // desplazamiento adicional (Hz) sobre la correccion global en ppm
    int     powerDbm;                           // potencia de salida (dBm), 0..22
    int     everyCycles;                        // una emision cada N ciclos (15 s en FT8, 7,5 s en FT4), 2..240
    String  locator;                            // locator fijo de 4 caracteres; vacio = el del GPS
    String  text;                               // mensaje libre (hasta 35 caracteres); vacio = "CQ indicativo locator"
    bool    screenOff;                          // pantalla apagada durante la emision (la actualizacion de la pantalla interrumpiria el PLL)
};

class LRFHSSConfig {
public:
    bool    enabled;                            // DESACTIVADA por defecto
    int     freqHz;                             // frecuencia central (Hz): debe estar en 430-440 MHz y fuera de 432,0-432,5 y 435-438 MHz (ver lrfhss.h)
    int     bwIdx;                              // anchura de rejilla LR-FHSS: indice 0..9 (39,06 ... 1574,2 kHz); 0 = 39,06 kHz (dentro de los 125 kHz del plan IARU R1)
    int     crIdx;                              // velocidad de codigo: 0 = 5/6, 1 = 2/3, 2 = 1/2, 3 = 1/3
    bool    narrowGrid;                         // true: rejilla de 3,9 kHz; false: 25,4 kHz
    int     powerDbm;                           // potencia de salida (dBm); es la que se anuncia en el mensaje
    int     intervalMin;                        // una emision cada N minutos (par: 2, 4, 6, 8, 10, 12, 20, 30, 60)
    String  locator;                            // locator fijo de 4, 6 u 8 caracteres; vacio = el del GPS
    int     locatorLen;                         // precision del locator que se emite: 4, 6 (por defecto) u 8 caracteres (8 = unos 700 x 460 m: revela la posicion casi exacta)
    int     hdrCount;                           // copias de la cabecera, 1 a 4 (3 por defecto); cada una anade unos 233 ms y hace mas facil la sincronia
    int     hopSeq;                             // secuencia de saltos: -1 = repartida por el indicativo (por defecto); 0..511 = fija
    int     powerSteps;                         // potencia escalonada: 1 = fija (por defecto); 2 o 3 = balizas sucesivas a powerDbm, -10 y -20 dB
};

// Modo SSDV (Slow Scan Digital Video): transmision de imagenes JPEG en paquetes SSDV (UKHAS) y recepcion/decodificacion.
// Usa el SSDVClient de RadioLib 8.0.x. FEC Reed-Solomon en FSK; en LoRa sin RS (la propia LoRa lleva FEC). (EA7JRS)
class SSDVConfig {
public:
    bool    enabled;                            // DESACTIVADO por defecto
    int     source;                             // origen de la imagen a emitir: 0 = patron de prueba, 1 = URL por WiFi, 2 = subida por BLE (app), 3 = camara OV2640
    bool    useLora;                            // true: SSDV por LoRa (sin RS, 237 B utiles); false: FSK con Reed-Solomon (205 B utiles)
    int     freqHz;                             // frecuencia central (Hz)
    int     bwIdx;                              // LoRa: indice de ancho de banda del perfil (como loraTypes); se usa el perfil LoRa activo si vale -1
    int     sf;                                 // LoRa: factor de ensanchado (solo si useLora)
    int     cr;                                 // LoRa: 4/N (5..8)
    int     brHz;                               // FSK: velocidad en baudios; 4800 (o 2400) con +-1200 Hz = perfil comun con la app y el DM-32
    int     devHz;                              // FSK: desviacion de frecuencia (Hz)
    int     powerDbm;                           // potencia de salida (dBm)
    int     quality;                            // calidad SSDV 0..7 (JPEG 13..100)
    int     intervalMin;                        // reemision automatica de la imagen cada N minutos (0 = solo a peticion)
    bool    rxSave;                             // guardar en SPIFFS las imagenes recibidas (/ssdv_rx.jpg)
    int     camResolution;                      // camara OV2640: framesize (0 = QVGA 320x240); multiplo de 16
    String  url;                                // URL del JPEG a descargar por WiFi (source = 1)
};

// Modo RTTY (radioteletipo FSK): baliza de telemetria tipo UKHAS ($$CALL,...*CRC) o texto libre, con el RTTYClient de RadioLib. Solo TX. (EA7JRS)
class RTTYConfig {
public:
    bool    enabled;                            // DESACTIVADO por defecto
    int     freqHz;                             // frecuencia de la marca (Hz)
    int     shiftHz;                            // separacion marca-espacio (Hz); HAB tipico 425 o 450
    int     baud;                               // velocidad en baudios (45, 50, 75, 100, 300)
    int     enc;                                // 0 = ASCII (7 bits), 1 = ASCII extendido (8), 2 = Baudot ITA2 (5)
    int     stopBits;                           // bits de parada (1 o 2); HAB tipico 2
    int     powerDbm;                           // potencia de salida (dBm)
    int     intervalMin;                        // una baliza cada N minutos (0 = solo a peticion)
    bool    telemetry;                          // true: sentencia UKHAS con GPS; false: texto libre
    String  text;                               // texto libre (telemetry = false); {CALL} = indicativo
    int     locatorLen;                         // reservado para formatos que usen locator
};

// Transmision POCSAG (buscapersonas / DAPNET por RF) con el PagerClient de RadioLib. El tracker ya recibe POCSAG en modo DAPNET. (EA7JRS)
class POCSAGConfig {
public:
    int     freqHz;                             // frecuencia (Hz)
    int     bps;                                // velocidad: 512, 1200 o 2400
    int     shiftHz;                            // desviacion FSK (Hz); POCSAG estandar 4500
    bool    invert;                             // invertir el sentido de la FSK
    int     powerDbm;                           // potencia de salida (dBm)
    int     address;                            // RIC de destino por defecto (0..2097151)
    bool    numeric;                            // true: mensaje numerico (BCD); false: alfanumerico (ASCII)
};

#define CW_MESSAGE_COUNT    5
class CWConfig {
public:
    int     wpm;                                // 5-40 palabras por minuto
    int     keyMode;                            // 0 = manipulador vertical, 1 = iambico A, 2 = iambico B
    int     keyPin;                             // GPIO del jack (punta): manipulador vertical / punto; -1 = sin manipulador
    int     dahPin;                             // GPIO del jack (anillo): raya; -1 = sin
    bool    swapPaddles;                        // intercambia punto y raya (zurdos)
    int     weight;                             // manipulador yambico: raya / punto en decimas (25 a 45; 30 = 3:1)
    bool    rxSearch;                           // escucha CW en placas LoRa: sin senal, busca estaciones a +-6 kHz de la frecuencia y se centra en la que encuentre
    bool    acs;                                // manipulador yambico: espaciado automatico entre letras (una letra nueva espera a que pasen 3 puntos)
    int     keypadPin;                          // GPIO con ADC del teclado Yaesu FH-2 (escalera de resistencias + pull-up a 3V3); -1 = sin teclado
    int     keypadMv[CW_MESSAGE_COUNT];         // milivoltios medidos al pulsar las teclas 1-5 (calibracion); 0 = sin calibrar
    bool    keyTx;                              // el manipulador tambien emite la portadora RF
    bool    sidetone;                           // tono local en el zumbador al manipular
    int     trainerLevel;                       // nivel Koch del trainer (cuantos caracteres, 2-41)
    int     squelchDbm;                         // CW por RF en recepcion: la portadora solo cuenta si supera este nivel (dBm, -130..-40); 0 = sin squelch (solo deteccion automatica)
    int     trainerGapWpm;                      // Farnsworth: velocidad efectiva de los espacios en el trainer (0 = igual que wpm)
    int     beaconMin;                          // baliza CW autonoma: minutos entre emisiones (0 = desactivada)
    int     fox;                                // zorro ARDF en lugar de la baliza de texto: 0 no; 1 MO (baliza de llegada, cada beaconMin); 2 a 6 = MOE, MOI, MOS, MOH, MO5 en su minuto de cada cinco
    int     beaconDashes;                       // rayas de 1 s a potencia escalonada tras el texto de la baliza (0 = ninguna; 2 a 4: P, P-10, P-20, P-30 dB), como las balizas del IBP
    // Dos perfiles de radio: baliza CW (perfil 1) y telegrafia con manipulador / mensajes / trainer (perfil 2)
    long    beaconFreq;                         // perfil CW Beacon: frecuencia (Hz)
    int     beaconPower;                        // perfil CW Beacon: potencia (dBm)
    int     beaconRegion;                       // perfil CW Beacon: region IARU (1, 2, 3)
    long    keyFreq;                            // perfil Telegrafia: frecuencia (Hz)
    int     keyPower;                           // perfil Telegrafia: potencia (dBm)
    int     keyRegion;                          // perfil Telegrafia: region IARU (1, 2, 3)
    String  beaconText;                         // texto de la baliza; {CALL}, {LOC} (locator 6) y {VBAT} (voltios de bateria)
    String  messages[CW_MESSAGE_COUNT];         // texto de los mensajes; macros {CALL} {LOC}/{GRID} {VBAT} {RST} {CNT} (serie de concurso)
    String  rstSent;                            // control RST que envia la macro {RST} (por defecto 599)
    int     contestNr;                          // numero de serie de concurso actual para la macro {CNT}; se incrementa al enviar un mensaje que la use
};

class BLUETOOTH {
public:
    bool    active;
    String  deviceName;
    bool    useBLE;
    bool    useKISS;
    bool    sppNmea;                            // Bluetooth clasico: NMEA 0183 (AIS !AIVDM / !AIVDO, GNSS) en lugar de KISS / TNC2 (plotter, OpenCPN)
    int     controlPin;                         // PIN (0-999999) de emparejamiento del servicio de control BLE de la app (EA7JRS)
};


class Configuration {
public:

    WiFiAP                  wifiAP;
    FwUpdate                fwUpdate;
    TeamConfig              team;
    KissNetConfig           kissNet;
    CatConfig               cat;
    IaruAutoConfig          iaruAuto;
    NmeaUartConfig          nmeaUart;
    std::vector<Beacon>     beacons;
    Display                 display;
    Battery                 battery;
    Winlink                 winlink;
    Telemetry               telemetry;
    Notification            notification;
    std::vector<LoraType>   loraTypes;
    PTT                     ptt;
    BLUETOOTH               bluetooth;
    CWConfig                cw;
    WSPRConfig              wspr;
    FTConfig                ft;
    LRFHSSConfig            lrfhss;
    #ifndef NO_IMAGE_MODES
    SSDVConfig              ssdv;
    RTTYConfig              rtty;
    POCSAGConfig            pocsag;
    #endif
    DAPNETConfig            dapnet;
    Sa868Config             sa868;
    FmConfig                fm;
    BcastConfig             bcast;
    NetWxConfig             netWx;
    AisConfig               ais;
    SatConfig               sat;
    RotorConfig             rotor;
    GPSConfig               gps;
    int                     radioPpm1000;       // correccion del oscilador en milesimas de ppm (-50000..50000), global: TX y RX de todos los modos
    int                     operatingMode;      // modo en curso: MODE_APRS_LORA / MODE_APRS_FSK / MODE_MORSE / MODE_WSPR / MODE_LRFHSS / MODE_DAPNET / MODE_FT8 / MODE_FT4 / MODE_FST4W / MODE_SAT (MORSE, WSPR, LRFHSS, FT8, FT4 y FST4W solo si se elige a mano en el arranque)
    int                     savedMode;          // ultimo modo APRS elegido (LoRa o FSK): es el que arranca solo si no se pulsa nada; MORSE nunca se guarda

    bool    simplifiedTrackerMode;
    bool    pingReply;                  // contestar "pong" a un mensaje "ping" (apagado de serie: APRS desaconseja las respuestas automaticas por radio)
    int     sendCommentAfterXBeacons;
    String  path;                       // ruta digi en LoRa (iGates LoRa toman directo): WIDE1-1 de serie
    String  fskPath;                    // EA7JRS: ruta digi en FSK G3RUH (terrestre, como en 2 m FM): WIDE1-1,WIDE2-1 de serie; vacia = usar path
    // EA7JRS: ruta de la baliza segun el modem. La T-TWR (SA868) es FM monobanda sin LoRa: toda su APRS (AFSK 1200 y
    // FSK) es terrestre, asi que siempre la ruta completa. En placas LoRa: FSK terrestre -> WIDE1-1,WIDE2-1; LoRa -> path.
    String  beaconPath() const {
#ifdef HAS_SA868
        return fskPath.length() ? fskPath : path;
#else
        return (operatingMode == MODE_APRS_FSK && fskPath.length()) ? fskPath : path;
#endif
    }
    String  email;
    int     nonSmartBeaconRate;
    // Extension de datos APRS PHG / PHGR / DFS (solo perfiles fijos, SmartBeacon desactivado). Fuentes: aprs.org/phg.html, newN/probes.txt, APRS101. (EA7JRS)
    int     phgMode;                    // 0 apagada, 1 PHG, 2 PHGR (PHG + ritmo), 3 DFS (Omni-DF)
    int     phgPowerW;                  // PHG: potencia (W); dígito = round(sqrt(W))
    int     phgHeightFt;                // PHG/DFS: altura de antena sobre el terreno medio (pies); dígito = round(log2(ft/10))
    int     phgGainDbi;                 // PHG/DFS: ganancia (dBi, 0-9)
    int     phgDir;                     // PHG/DFS: directividad (0 omni, 1-8 = 45° × n)
    int     dfsStrength;                // DFS: fuerza de la señal recibida (0-9, puntos S)
    int     rememberStationTime;
    int     standingUpdateTime;
    int     minBeaconIntervalSec;       // suelo global anti-inundacion: nunca dos balizas de posicion automaticas mas juntas que esto (s); 0 = sin suelo (solo el perfil). Evita saturar APRS por RF o internet (EA7JRS)
    bool    sendAltitude;
    bool    disableGPS;
    bool    cadActive;                  // escuchar antes de transmitir: CAD en LoRa, deteccion de portadora por RSSI en FSK
    int     cadWaitSec;                 // espera maxima por un canal libre (s); pasado el tiempo se transmite igualmente
    int     cadFskRssi;                 // FSK: nivel (dBm) por encima del cual el canal se considera ocupado

    void setDefaultValues();
    void setCwDefaults();
    void setWsprDefaults();
    void setGpsDefaults();
    void setLrfhssDefaults();
    #ifndef NO_IMAGE_MODES
    void setSsdvDefaults();
    void setRttyDefaults();
    void setPocsagDefaults();
    #endif
    void setFtDefaults();
    void setDapnetDefaults();
    void setSa868Defaults();
    void setFmDefaults();
    void setBcastDefaults();
    void setNetWxDefaults();
    void setAisDefaults();
    void enforceAisBeacon(Beacon& beacon);              // SSID, simbolo, SmartBeacon y datos AIS coherentes con el tipo de embarcacion
    bool ensureAisProfiles();                           // anade el perfil nautico y el perfil LoRa AIS si faltan (true si cambio algo)
    int  aisLoraIndex() const;                          // -1 si no hay perfil LoRa AIS
    int  aisBeaconIndex() const;                        // -1 si no hay perfil nautico AIS
    bool callsignMissing() const;                       // indicativo sin poner (NOCALL): se abre la WebUI al arrancar
    // Distintivo maritimo que se emite en los datos estaticos AIS: el comprobado (MarineTraffic / MARS) o, con
    // aisCallUnverified, el escrito; si no, vacio (AIS lleva el indicativo APRS)
    String aisCallToSend(const Beacon& b) const;
    bool   aisCallVerified(const Beacon& b) const;
    bool writeFile();
    bool saveConfigText(const String& text);       // guardado seguro (copia temporal comprobada, libera sitio, nunca deja sin configuracion)
    Configuration();
    void init();                // montar SPIFFS y leer/crear la configuracion; llamar desde setup()
    bool storagePending = false;    // SPIFFS sin sistema de archivos al arrancar: configuracion de serie en memoria hasta prepareStorage()
    void prepareStorage();          // prepara el SPIFFS con la pantalla ya encendida (progreso), lo monta y guarda la configuracion

private:
    bool readFile();
};

void consoleLog(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

#endif
