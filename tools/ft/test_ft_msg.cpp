// Prueba en PC de los mensajes de la baliza FT8 / FT4 (Manuel - EA7JRS): que cada "CQ" salga de forma que lo pueda leer cualquiera.
// Compilar: for f in lib/ft8lib/ft8/*.c; do gcc -O2 -Ilib/ft8lib -c $f -o /tmp/ft8_$(basename $f .c).o; done
//           g++ -std=c++17 -Iinclude -Ilib/ft8lib tools/ft/test_ft_msg.cpp src/ft_beacon.cpp /tmp/ft8_*.o -o t && ./t
#include "ft_beacon.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>
extern "C" {
#include "ft8/message.h"
#include "ft8/encode.h"
}
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FALLO linea %d: %s\n", __LINE__, #c); fails++; } } while (0)

// Lo que leeria un receptor sin tabla de indicativos: tonos de referencia de ese texto con ft8_lib, y el texto que resulta al decodificar
static bool tonesOf(const ftx_message_t& m, FTX::Proto p, uint8_t* tones) { if (p == FTX::PROTO_FT4) ft4_encode(m.payload, tones); else ft8_encode(m.payload, tones); return true; }
static void expect(const char* text, const char* onAir) {
    for (FTX::Proto p : { FTX::PROTO_FT8, FTX::PROTO_FT4 }) {
        uint8_t got[FTX::MAX_SYMBOLS], ref[FTX::MAX_SYMBOLS];
        memset(got, 0xEE, sizeof(got)); memset(ref, 0xDD, sizeof(ref));
        if (onAir == nullptr) { CHECK(!FTX::encode(p, text, got)); continue; }
        CHECK(FTX::encode(p, text, got));
        // el mensaje de referencia: el que al decodificarse sin tabla da exactamente onAir
        ftx_message_t m; ftx_message_init(&m);
        char to[8] = "", de[16] = "", extra[8] = "";
        sscanf(onAir, "%7s %15s %7s", to, de, extra);
        ftx_message_rc_t rc = ftx_message_encode(&m, nullptr, onAir);
        char back[FTX_MAX_MESSAGE_LENGTH + 1] = ""; ftx_message_offsets_t off;
        if (rc == FTX_MESSAGE_RC_OK) ftx_message_decode(&m, nullptr, back, &off);
        if (rc != FTX_MESSAGE_RC_OK || strcmp(back, onAir) != 0) {                 // no sale con el empaquetado normal: tipo 4
            ftx_message_init(&m);
            CHECK(ftx_message_encode_nonstd(&m, nullptr, to, de, extra) == FTX_MESSAGE_RC_OK);
            back[0] = '\0'; ftx_message_decode(&m, nullptr, back, &off);
        }
        if (strcmp(back, onAir) != 0) { printf("FALLO: '%s' se leeria '%s', se esperaba '%s'\n", text, back, onAir); fails++; }
        tonesOf(m, p, ref);
        const int n = FTX::symbols(p);
        // FT4 lleva un simbolo de rampa delante y otro detras en la tabla del firmware: se comparan los 103 del mensaje donde esten
        bool same = memcmp(got, ref, (size_t)(p == FTX::PROTO_FT4 ? 103 : n)) == 0 || (p == FTX::PROTO_FT4 && memcmp(got + 1, ref, 103) == 0);
        if (!same) { printf("FALLO: tonos de '%s' (%s) distintos de los de '%s'\n", text, FTX::name(p), onAir); fails++; }
    }
}
int main() {
    expect("CQ EA7JRS IM67", "CQ EA7JRS IM67");                 // estandar
    expect("CQ EA7JRS/P IM67", "CQ EA7JRS/P IM67");             // /P y /R caben en el estandar, con locator
    expect("CQ EA7JRS/R IM67", "CQ EA7JRS/R IM67");
    expect("CQ EA8/EA7JRS IL18", "CQ EA8/EA7JRS");              // compuesto: tipo 4, sin locator
    expect("CQ EA8/EA7JRS", "CQ EA8/EA7JRS");
    expect("CQ EA7JRS/QRP IM67", "CQ EA7JRS/QRP");
    expect("CQ EA7JRS/MM", "CQ EA7JRS/MM");
    expect("CQ EG7XYZAB IM67", "CQ EG7XYZAB");                  // no estandar sin barra: antes salia "CQ <...> IM67", ilegible
    expect("CQ EG7XYZAB", "CQ EG7XYZAB");
    expect("CQ EA25URE IM67", "CQ EA25URE");                    // indicativo de evento con dos cifras
    expect("CQ ABCDEFGHIJK", "CQ ABCDEFGHIJK");                 // 11 caracteres: el maximo del tipo 4
    expect("CQ TOOLONGCALLSIGN IM67", nullptr);                 // no cabe ni en el tipo 4 (11 caracteres): no se emite
    expect("EA7JRS HELLO WORLD AND MORE", nullptr);             // ni mensaje estandar ni texto libre (13 caracteres): antes salia un mensaje sin sentido
    {   // texto libre corto: sale tal cual
        uint8_t a[FTX::MAX_SYMBOLS], b[FTX::MAX_SYMBOLS];
        ftx_message_t m; ftx_message_init(&m);
        CHECK(ftx_message_encode_free(&m, "HELLO WORLD 1") == FTX_MESSAGE_RC_OK);
        ft8_encode(m.payload, b);
        CHECK(FTX::encode(FTX::PROTO_FT8, "HELLO WORLD 1", a) && !memcmp(a, b, 79));
        char back[FTX_MAX_MESSAGE_LENGTH + 1] = ""; ftx_message_offsets_t off;
        CHECK(ftx_message_decode(&m, nullptr, back, &off) == FTX_MESSAGE_RC_OK && !strcmp(back, "HELLO WORLD 1"));
    }
    // el texto por defecto
    char t[FTX::MAX_TEXT];
    CHECK(FTX::buildText("", "EA7JRS", "IM67", t, sizeof(t)) == strlen("CQ EA7JRS IM67") && !strcmp(t, "CQ EA7JRS IM67"));
    CHECK(FTX::buildText("cq ea8/ea7jrs", "EA7JRS", "IM67", t, sizeof(t)) > 0 && !strcmp(t, "CQ EA8/EA7JRS"));
    printf("fails=%d\n", fails);
    return fails != 0;
}
