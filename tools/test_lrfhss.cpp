// Prueba en PC de las utilidades de la baliza LR-FHSS (Manuel - EA7JRS). Compilar: g++ -std=c++17 -Iinclude tools/test_lrfhss.cpp src/lrfhss.cpp -o t && ./t
#include "lrfhss.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FALLO linea %d: %s\n", __LINE__, #c); fails++; } } while (0)
int main() {
    using namespace LRFHSS;
    // comprobacion de frecuencia
    CHECK(freqCheck(434000000, 0) == 0);          // 434,000 MHz con 39,06 kHz: permitida
    CHECK(freqCheck(433900000, 0) == 0);
    CHECK(freqCheck(434000000, 2) == 1);          // 136,72 kHz > 125 kHz: aviso
    CHECK(freqCheck(434000000, 9) == 1 || freqCheck(434000000, 9) < 0);   // 1,5 MHz: aviso o bloqueo segun invada otros segmentos
    CHECK(freqCheck(432301500, 0) == -2);         // segmento WSPR / senales debiles
    CHECK(freqCheck(432450000, 0) == -2);         // balizas exclusivas
    CHECK(freqCheck(436500000, 0) == -3);         // satelites
    CHECK(freqCheck(435000000, 0) == -3);
    CHECK(freqCheck(868000000, 0) == -1);
    CHECK(freqCheck(429990000, 0) == -1);
    CHECK(freqCheck(439990000, 0) == -1);         // el borde ocupado sale de la banda
    CHECK(freqCheck(439900000, 0) == 0);
    CHECK(freqCheck(433000000, 4) == 1);          // 335,94 kHz: permitida con aviso (dentro de 430-440 y fuera de lo prohibido)
    CHECK(strcmp(freqCheckText(-2), "Overlaps 432.0-432.5") == 0);
    // mensaje
    char msg[40];
    CHECK(beaconEncode("EA7JRS", "IM67NG", 14, msg, sizeof(msg)) == strlen("PB1 EA7JRS IM67NG 14"));
    CHECK(strcmp(msg, "PB1 EA7JRS IM67NG 14") == 0);
    CHECK(beaconEncode("EA7JRS", "IM67", 14, msg, sizeof(msg)) == strlen("PB1 EA7JRS IM67 14") && strcmp(msg, "PB1 EA7JRS IM67 14") == 0);   // locator de 4
    CHECK(beaconEncode("EA7JRS", "IM67NG45", 14, msg, sizeof(msg)) == strlen("PB1 EA7JRS IM67NG45 14") && strcmp(msg, "PB1 EA7JRS IM67NG45 14") == 0);   // locator de 8
    CHECK(beaconEncode("EA7JRS", "IM6", 14, msg, sizeof(msg)) == 0);        // longitudes invalidas
    CHECK(beaconEncode("EA7JRS", "IM67N", 14, msg, sizeof(msg)) == 0);
    CHECK(beaconEncode("EA7JRS", "IM67NG4", 14, msg, sizeof(msg)) == 0);
    CHECK(beaconEncode("EA7JRS", "IM67NG4X", 14, msg, sizeof(msg)) == 0);   // los dos ultimos deben ser digitos
    CHECK(beaconEncode("EA7JRS", "IM67YY", 14, msg, sizeof(msg)) == 0);     // subcuadro fuera de A-X
    CHECK(beaconEncode("EA7JRS", "SM67", 14, msg, sizeof(msg)) == 0);       // campo fuera de A-R
    CHECK(beaconEncode("EA7JRS", "im67ng", 14, msg, sizeof(msg)) == 0);     // solo mayusculas
    CHECK(beaconEncode("EA7JRS", "IM67NG", 99, msg, sizeof(msg)) == 0);
    CHECK(beaconEncode("ABC", "IM67NG", 14, msg, sizeof(msg)) == 0);        // sin digito
    char c[11], g[9]; int p;
    CHECK(beaconParse("PB1 EA7JRS IM67NG 14", c, sizeof(c), g, sizeof(g), &p) && !strcmp(c, "EA7JRS") && !strcmp(g, "IM67NG") && p == 14);
    CHECK(!beaconParse("XX1 EA7JRS IM67NG 14", c, sizeof(c), g, sizeof(g), &p));
    CHECK(beaconParse("PB1 EA7JRS IM67 14", c, sizeof(c), g, sizeof(g), &p) && !strcmp(g, "IM67") && p == 14);
    CHECK(beaconParse("PB1 EA7JRS IM67NG45 14", c, sizeof(c), g, sizeof(g), &p) && !strcmp(g, "IM67NG45") && p == 14);
    CHECK(!beaconParse("PB1 EA7JRS IM67NG45 14", c, sizeof(c), g, 7, &p));  // buffer pequeno para 8 caracteres
    // duracion: el mensaje tipico dura unos 2 s y cabe en el hueco tras el WSPR
    CHECK(airtimeMs(20, 3) > 1500 && airtimeMs(26, 3) < 3200);
    // ranuras: segundo 114 del minuto par
    CHECK(msUntilBeacon(114000, 2, 0) == 0);
    CHECK(msUntilBeacon(0, 2, 0) == 114000);
    CHECK(msUntilBeacon(114500, 2, 0) == 0);                                // 0,5 s tarde: aun se emite
    CHECK(msUntilBeacon(116000, 2, 0) == 118000);                           // pasada: siguiente en 234 s
    CHECK(msUntilBeacon(0, 10, 2) == 354000);
    CHECK(msUntilBeacon(86399000UL, 2, 0) == 115000);                       // cruce de medianoche
    // todas las ranuras caen a segundo 114 de minuto par y no antes de que acabe el WSPR (111,6 s)
    for (uint32_t t = 0; t < 86400000UL; t += 37000UL) {
        for (int iv : {2, 4, 10, 60}) {
            uint32_t w = msUntilBeacon(t, (uint16_t)iv, slotOffset("EA7JRS", (uint16_t)iv));
            uint32_t at = (t + w) % 86400000UL;
            if (w == 0) CHECK(at % 120000UL >= BEACON_PHASE_MS && at % 120000UL <= BEACON_PHASE_MS + 800UL);   // ranura en curso (hasta 0,8 s tarde)
            else CHECK(at % 120000UL == BEACON_PHASE_MS);
            CHECK(w <= (uint32_t)iv * 60000UL + 120000UL);
        }
    }
    CHECK(slotOffset("EA7JRS", 10) < 5);
    // cabeceras: cada copia anade ~233 ms; fuera de 1..4 se recorta
    CHECK(airtimeMs(20, 3) == airtimeMs(20, 3, 3));
    CHECK(airtimeMs(20, 3, 4) - airtimeMs(20, 3, 3) >= 233 && airtimeMs(20, 3, 4) - airtimeMs(20, 3, 3) <= 234);
    CHECK(airtimeMs(20, 3, 1) < airtimeMs(20, 3, 2) && airtimeMs(20, 3, 0) == airtimeMs(20, 3, 1) && airtimeMs(20, 3, 9) == airtimeMs(20, 3, 4));
    CHECK(airtimeMs(26, 3, 4) < 6000);                                      // con 4 cabeceras sigue cabiendo antes del WSPR siguiente (segundo 114 + 6 s)
    // secuencias de salto: mismas cuentas que RadioLib (SX126x::resetLRFHSS) y Semtech (lr_fhss_get_hop_sequence_count)
    CHECK(hopSeqCount(0, true) == 384 && hopSeqCount(1, true) == 384 && hopSeqCount(2, true) == 384 && hopSeqCount(3, true) == 384);
    CHECK(hopSeqCount(4, true) == 512 && hopSeqCount(5, true) == 512 && hopSeqCount(6, true) == 512 && hopSeqCount(9, true) == 512);
    CHECK(hopSeqCount(0, false) == 0 && hopSeqCount(5, false) == 0);        // rejilla ancha: no existe por debajo de 722,66 kHz
    CHECK(hopSeqCount(6, false) == 384 && hopSeqCount(7, false) == 384 && hopSeqCount(8, false) == 384 && hopSeqCount(9, false) == 384);
    CHECK(hopSeqCount(10, true) == 0);
    for (uint8_t bw = 0; bw < BW_COUNT; bw++) for (int narrow = 0; narrow < 2; narrow++) {
        const uint16_t cnt = hopSeqCount(bw, narrow != 0);
        for (const char* cs : { "EA7JRS", "EA7JRT", "EB7ABC", "K1ABC", "DL1XYZ/P", "A" }) {
            const uint16_t s = hopSeqFor(cs, bw, narrow != 0);
            CHECK(cnt == 0 ? s == 0 : s < cnt);
            CHECK(hopSeqPick(-1, cs, bw, narrow != 0) == s);
        }
        CHECK(cnt == 0 ? hopSeqPick(500, "EA7JRS", bw, narrow != 0) == 0 : hopSeqPick(500, "EA7JRS", bw, narrow != 0) == 500 % cnt);
    }
    CHECK(hopSeqFor("EA7JRS", 0, true) == hopSeqFor("EA7JRS", 0, true));    // estable
    CHECK(hopSeqFor("EA7JRS", 0, true) != hopSeqFor("EA7JRT", 0, true));    // indicativos vecinos, secuencias distintas
    CHECK(hopSeqPick(314, "EA7JRS", 0, true) == 314 && hopSeqPick(0, "EA7JRS", 0, true) == 0);   // fija: la de serie de RadioLib (0x13A) u otra
    {   // reparto: 2000 indicativos sobre 384 secuencias, ninguna con mas de 4 veces la media
        int hist[384] = {0}; char cs[8];
        for (int i = 0; i < 2000; i++) { snprintf(cs, sizeof(cs), "EA%d%c%c%c", i % 10, 'A' + i % 26, 'A' + (i / 26) % 26, 'A' + (i / 676) % 26); hist[hopSeqFor(cs, 0, true)]++; }
        int mx = 0; for (int v : hist) if (v > mx) mx = v;
        CHECK(mx <= 21);
    }
    // potencia escalonada: depende solo de la hora UTC de la ranura
    CHECK(stepPowerDbm(22, 1, 0, 10) == 22 && stepPowerDbm(22, 0, 600000, 10) == 22);
    CHECK(stepPowerDbm(22, 3, 114000, 10) == 22 && stepPowerDbm(22, 3, 714000, 10) == 12 && stepPowerDbm(22, 3, 1314000, 10) == 2 && stepPowerDbm(22, 3, 1914000, 10) == 22);
    CHECK(stepPowerDbm(22, 2, 114000, 2) == 22 && stepPowerDbm(22, 2, 234000, 2) == 12 && stepPowerDbm(22, 2, 354000, 2) == 22);
    CHECK(stepPowerDbm(5, 3, 1314000, 10) == -9 && stepPowerDbm(-9, 3, 714000, 10) == -9);     // nunca por debajo del minimo del chip
    CHECK(stepPowerDbm(22, 7, 1314000, 10) == 2);                           // mas de 3 escalones = 3
    for (int iv : {2, 4, 6, 8, 10, 12, 20, 30, 60}) {                        // el ciclo cierra a medianoche: tras la ultima ranura del dia vuelve la potencia base
        const uint32_t cycles = 1440u / (uint32_t)iv;
        CHECK(cycles % 2 == 0 && cycles % 3 == 0);
        CHECK(stepPowerDbm(22, 3, 0, (uint16_t)iv) == 22 && stepPowerDbm(22, 3, 86400000UL - 1, (uint16_t)iv) == 2);
        const uint8_t off = slotOffset("EA7JRS", (uint16_t)iv);              // y las balizas sucesivas de una estacion recorren los escalones en orden
        uint32_t t = msUntilBeacon(0, (uint16_t)iv, off);
        int prev = stepPowerDbm(22, 3, t, (uint16_t)iv);
        for (int k = 0; k < 6; k++) {
            t += msUntilBeacon(t + 1000, (uint16_t)iv, off) + 1000;
            const int now = stepPowerDbm(22, 3, t % 86400000UL, (uint16_t)iv);
            CHECK(now == (prev == 22 ? 12 : prev == 12 ? 2 : 22));
            prev = now;
        }
    }
    // el mensaje lleva la potencia de cada baliza, tambien negativa
    CHECK(beaconEncode("EA7JRS", "IM67NG", -8, msg, sizeof(msg)) == strlen("PB1 EA7JRS IM67NG -8") && beaconParse(msg, c, sizeof(c), g, sizeof(g), &p) && p == -8);
    printf("fails=%d\n", fails);
    return fails != 0;
}
