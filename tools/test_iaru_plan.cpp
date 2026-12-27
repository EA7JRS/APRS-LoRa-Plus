// Prueba en el PC del modulo de regiones IARU (sin Arduino): g++ -std=c++11 -Iinclude -Isrc tools/test_iaru_plan.cpp src/iaru_plan.cpp -o /tmp/test_iaru
// Copyright (C) 2026 Manuel - EA7JRS   (GPL-3.0-or-later)
//   ./test_iaru           -> pruebas
//   ./test_iaru --tables  -> vuelca las tablas de canales en JSON (tools/check_iaru_tables.py las compara con la WebUI)
#include "iaru_plan.h"
#include <cstdio>
#include <cstring>
using namespace IARU_Plan;

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FALLO linea %d: %s\n", __LINE__, #c); fails++; } } while (0)

int main(int argc, char** argv) {
    if (argc > 1 && !strcmp(argv[1], "--tables")) {
        const char* names[] = {"lora", "fsk", "cw", "cwb", "vhf", "uhf", "ft8", "wspr", "dapnet", "m17"};
        printf("{");
        for (int k = 0; k < KIND_COUNT; k++) for (int r = 1; r <= 3; r++) {
            printf("%s\"%s%d\":[", (k || r > 1) ? "," : "", names[k], r);
            for (int i = 0; i < channelCount((Kind)k, r); i++) printf("%s%ld", i ? "," : "", channelHz((Kind)k, r, i));
            printf("]");
        }
        printf("}\n");
        return 0;
    }
    // regiones por posicion
    CHECK(regionAt(40.4f, -3.7f) == 1);       // Madrid
    CHECK(regionAt(40.7f, -74.0f) == 2);      // Nueva York
    CHECK(regionAt(35.7f, 139.7f) == 3);      // Tokio
    CHECK(regionAt(21.3f, -157.9f) == 2);     // Honolulu
    CHECK(regionAt(52.9f, 173.2f) == 2);      // Attu (longitud este, region 2)
    CHECK(regionAt(64.1f, -21.9f) == 1);      // Reikiavik
    CHECK(regionAt(35.7f, 51.4f) == 3);       // Teheran
    CHECK(regionAt(33.3f, 44.4f) == 1);       // Bagdad
    CHECK(regionAt(-33.9f, 151.2f) == 3);     // Sidney
    CHECK(regionAt(40.4f, -3.7f + 360.0f) == 1);   // longitud fuera de rango se normaliza
    // bandas
    CHECK(allowed(1, 433775000L) && allowed(3, 439100000L) && !allowed(1, 446000000L));
    CHECK(allowed(2, 446000000L) && allowed(2, 915000000L) && !allowed(2, 600000000L));
    // equivalencias de frecuencia
    CHECK(mapFrequency(LORA, 1, 2, 433775000L) == 433775000L);        // canal comun
    CHECK(mapFrequency(LORA, 1, 2, 433625000L) == 433775000L);        // canal sin equivalente -> por defecto
    CHECK(mapFrequency(LORA, 3, 1, 439100000L) == 433775000L);
    CHECK(mapFrequency(LORA, 1, 2, 446000000L) == 446000000L);        // Custom dentro de la banda de R2 (R1 no la permitia): se respeta
    CHECK(mapFrequency(LORA, 2, 1, 446000000L) == 433775000L);        // Custom fuera de la banda de R1 -> por defecto
    CHECK(mapFrequency(LORA, 2, 1, 915000000L) == 433775000L);        // 33 cm no existe en R1
    CHECK(mapFrequency(LORA, 1, 3, 434123000L) == 434123000L);        // Custom valido en ambas
    CHECK(mapFrequency(FSK, 1, 2, 432500000L) == 433775000L);         // 432.500 es solo de R1
    CHECK(defaultHz(FSK, 1) == 432500000L);                           // APRS FSK en R1 = 432,500 (plan de 70 cm IARU R1)
    CHECK(mapFrequency(CW, 1, 2, 432075000L) == 432050000L);
    CHECK(mapFrequency(CW, 2, 3, 902100000L) == 432050000L);
    CHECK(mapFrequency(CWB, 1, 2, 432410000L) == 432320000L);
    CHECK(mapFrequency(CWB, 2, 1, 432350000L) == 432410000L);
    CHECK(mapFrequency(CWB, 1, 3, 432050000L) == 432050000L);
    // 2 m APRS (T-TWR)
    CHECK(allowed(1, 144800000L) && !allowed(1, 147000000L) && allowed(2, 147000000L) && allowed(3, 145175000L));
    CHECK(mapFrequency(VHF, 1, 2, 144800000L) == 144390000L);         // Europa -> Norteamerica
    CHECK(mapFrequency(VHF, 2, 1, 145570000L) == 144800000L);         // Brasil -> Region 1
    CHECK(mapFrequency(VHF, 2, 3, 144390000L) == 144390000L);         // 144,390 existe en R2 y R3
    CHECK(mapFrequency(VHF, 3, 1, 145175000L) == 144800000L);         // Australia -> Region 1
    CHECK(mapFrequency(VHF, 1, 3, 145500000L) == 145500000L);         // Custom valido en R3: se respeta
    CHECK(mapFrequency(VHF, 2, 1, 147000000L) == 144800000L);         // Custom fuera de la banda de R1 -> por defecto
    CHECK(mapFrequency(VHF, 1, 2, 432500000L) == 432500000L);         // modulo de UHF: frecuencia propia dentro de la banda
    CHECK(channelCount(VHF, 3) == 5 && defaultHz(VHF, 2) == 144390000L);
    // 70 cm APRS (T-TWR de UHF)
    CHECK(mapFrequency(UHF, 1, 3, 432500000L) == 439100000L);         // R1 -> Australia (por defecto de R3)
    CHECK(mapFrequency(UHF, 3, 1, 431040000L) == 432500000L);         // Japon -> R1
    CHECK(mapFrequency(UHF, 1, 2, 432500000L) == 432500000L);         // R2 no tiene lista: se conserva
    CHECK(mapFrequency(UHF, 2, 1, 445925000L) == 432500000L);         // fuera de la banda de R1 -> por defecto
    CHECK(channelCount(UHF, 2) == 0 && defaultHz(UHF, 2) == 0L && channelHz(UHF, 2, 0) == 0L);
    CHECK(mapFrequency(LORA, 2, 2, 12345L) == 12345L);                // misma region: no se toca
    CHECK(mapFrequency(LORA, 1, 2, 0L) == 0L);
    // FT8 / WSPR: mismo canal en las tres regiones
    CHECK(channelCount(FT8, 1) == 1 && channelHz(FT8, 1, 0) == 432174000L && channelHz(FT8, 3, 0) == 432174000L);
    CHECK(channelCount(WSPR, 2) == 1 && channelHz(WSPR, 2, 0) == 432301500L);
    CHECK(isPreset(FT8, 1, 432174000L) && !isPreset(FT8, 1, 432175000L));
    CHECK(mapFrequency(FT8, 1, 2, 432174000L) == 432174000L);     // valido en las tres
    // DAPNET / M17: solo R1
    CHECK(channelCount(DAPNET, 1) == 2 && channelCount(DAPNET, 2) == 0);
    CHECK(defaultHz(DAPNET, 1) == 439987500L && defaultHz(DAPNET, 2) == 0L);
    CHECK(channelCount(M17, 1) == 2 && channelHz(M17, 1, 0) == 433475000L && channelHz(M17, 1, 1) == 144875000L);
    // avisos del plan de bandas
    CHECK(txWarning(1, 432174000L) == WARN_OK);
    CHECK(txWarning(1, 432450000L) == WARN_BEACON);             // dentro del segmento de balizas R1 (432,400-432,490)
    CHECK(txWarning(1, 432500000L) == WARN_OK);                 // 432,500 es la frecuencia APRS FSK, no segmento de balizas
    CHECK(txWarning(1, 445000000L) == WARN_OUTSIDE);             // fuera de 430-440 en R1
    CHECK(txWarning(2, 445000000L) == WARN_OK);                  // dentro de 420-450 en R2
    CHECK(txWarning(1, 432450000L) == WARN_BEACON);              // R1 balizas 432,4-432,5
    CHECK(txWarning(2, 432350000L) == WARN_BEACON);              // R2 balizas 432,3-432,4
    CHECK(txWarning(1, 436000000L) == WARN_SATELLITE);           // 435-438 satelite
    CHECK(txWarning(3, 437000000L) == WARN_SATELLITE);
    printf(fails ? "%d fallos\n" : "OK\n", fails);
    return fails ? 1 : 0;
}
