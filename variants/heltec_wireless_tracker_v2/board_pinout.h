/* Copyright (C) 2026 Manuel - EA7JRS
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

// Heltec Wireless Tracker V2 (ESP32-S3, 8 MB): electricamente como la V1.1 (mismos pines de SX1262, TFT ST7735,
// GNSS UC6580, boton, bateria, Vext, ADC_Ctrl, LED e I2C), MAS un front-end de RF KCT8103L (U10) en GPIO4/5/46.
// Datos de la hoja de datos oficial "Wireless Tracker v2" y del esquema HTIT-Tracker-FEM_V2.3 (Manuel, EA7JRS).
// Sin sensores a bordo (ni IMU, ni giroscopio, ni magnetometro, ni BME280). Sin probar en placa. (EA7JRS)
#ifndef BOARD_PINOUT_H_
#define BOARD_PINOUT_H_

    //  LoRa Radio (igual que la V1.1)
    #define HAS_SX1262
    #define HAS_TCXO
    #define RADIO_SCLK_PIN      9
    #define RADIO_MISO_PIN      11
    #define RADIO_MOSI_PIN      10
    #define RADIO_CS_PIN        8
    #define RADIO_RST_PIN       12
    #define RADIO_DIO1_PIN      14
    #define RADIO_BUSY_PIN      13
    #define RADIO_WAKEUP_PIN    RADIO_DIO1_PIN
    #define WAKEUP_RADIO        GPIO_SEL_14

    //  Front-end de RF KCT8103L (U10): lo NUEVO de la V2 frente a la V1.1.
    //  CSD = habilitacion del chip, CPS = seleccion de camino de RX (LNA / bypass), CTX = habilitacion de TX.
    //  CSD y CPS se fijan en lora_utils::setup(); CTX lo conmuta RadioLib (setRfSwitchPins) en cada TX/RX.
    //  OJO: la hoja de datos del KCT8103L no es publica; las POLARIDADES y el pin de CTX son best-effort y hay que
    //  confirmarlos en banco (ver nota en lora_utils.cpp applyBoardRadioSettings). Hoja de datos V2: CSD=GPIO4,
    //  CPS=GPIO46; CTX=GPIO5 segun el mapa de pines (sin confirmar en el esquema).
    #define RADIO_FEM_CSD       4
    #define RADIO_FEM_CPS       46
    #define RADIO_FEM_CTX       5

    //  Display (TFT ST7735 80x160, igual que la V1.1; los pines concretos van en platformio.ini con TFT_eSPI)
    #undef  OLED_SDA
    #undef  OLED_SCL
    #undef  OLED_RST

    #define HAS_TFT
    #define BOARD_BL_PIN        21

    //  GPS (Unicore UC6580, igual que la V1.1)
    #define HAS_GPS_CTRL
    #define GPS_RX              34
    #define GPS_TX              33
    #define GPS_PPS             36
    #define GPS_RESET           35
    #define GPS_BAUDRATE        115200
    #define GNSS_UC6580
    #define GPS_USE_GPS             1
    #define GPS_USE_GALILEO         1
    #define GPS_USE_BEIDOU          1
    #define GPS_USE_GLONASS         1
    #define GPS_USE_QZSS            1
    #define GPS_USE_SBAS            1
    #define GPS_RESET_ACTIVE    LOW

    //  OTHER (igual que la V1.1)
    #define BUTTON_PIN          0
    #define WAKEUP_BUTTON       GPIO_NUM_0
    #define BATTERY_PIN         1
    #define ADC_CTRL            2   // ADC_CTRL = HIGH alimenta el divisor para leer BatteryPin
    #define VEXT_CTRL           3   // enciende GPS y TFT

    #define BOARD_USER_LED      18  // LED de usuario de la placa: LED de mensajes por defecto

    #define BOARD_I2C_SDA       7   // libre en la V2 (el FEM no ocupa el I2C); sin sensores a bordo
    #define BOARD_I2C_SCL       6

#endif
