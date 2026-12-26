/* Copyright (C) 2026 Manuel - EA7JRS
 * Morse (CW) encoder with PARIS timing. Pure C++ (no Arduino dependencies) so it can be unit tested on a PC.
 * Part of AIS/LoRa APRS Tracker - Manuel Canca EA7JRS (based on LoRa APRS Tracker by Ricardo Guzman CA2RXU, GPL-3.0)
 */
#ifndef CW_MORSE_H_
#define CW_MORSE_H_

#include <stddef.h>
#include <stdint.h>

namespace CWMorse {

    const uint8_t WPM_MIN = 5;
    const uint8_t WPM_MAX = 40;

    // ".-" style pattern of a character (case insensitive); nullptr if it has no Morse code
    const char* pattern(char c);

    // Milliseconds of one dot at the given speed (PARIS standard: 1200 / wpm)
    uint32_t dotMs(uint8_t wpm);

    // Character for a ".-" pattern; 0 if unknown
    char charForPattern(const char* pattern);

    // CW beacon with stepped-power dashes, as the NCDXF / IARU beacons do: after the text, [dashes] carriers of DASH_MS each,
    // every one DASH_STEP_DB below the one before and never under [minDbm]. Power of dash [index] (0 = the first, at full power).
    const uint8_t  DASHES_MAX   = 4;
    const uint16_t DASH_MS      = 1000;
    const uint16_t DASH_GAP_MS  = 500;
    const int      DASH_STEP_DB = 10;
    int dashPowerDbm(int baseDbm, uint8_t index, int minDbm);

    // Total on-air time of a text in ms (including the final letter gap)
    uint32_t totalMs(const char* text, uint8_t wpm);

    struct Hooks {
        void  (*key)(void* ctx, bool on);                       // carrier on / off
        bool  (*wait)(void* ctx, uint32_t ms);                  // wait ms (accumulated schedule). false = abort the transmission
        void  (*progress)(void* ctx, size_t done, size_t total, const char* pattern, uint8_t element);   // called with the key up
        void*  ctx;
    };

    // Sends the text. Characters without Morse code are skipped. Returns true if it finished, false if aborted
    // gapWpm (Farnsworth): speed used for letter and word gaps; 0 or >= wpm = same speed as the characters
    bool send(const char* text, uint8_t wpm, const Hooks& hooks, uint8_t gapWpm = 0);

    // Koch method order (LCWO): the first N characters are the ones to learn at level N
    const char* const KOCH_ORDER = "KMRSUAPTLOWI.NJEF0Y,VG5/Q9ZH38B?427C1D6X";
    const uint8_t KOCH_COUNT = 41;

    // ---- Keyer: paddles -> timed carrier (iambic A / B). Call update() often (every ms) ----------------------------------
    enum KeyerMode : uint8_t { KEYER_IAMBIC_A = 0, KEYER_IAMBIC_B = 1 };

    // (Manuel - EA7JRS, 2026-12-26) The keyer itself is the one of EA7JRS/aprs-core (lib/aprs_core/src/cwkeyer.c), the same
    // code and the same test cases as the DM-32 (WAVE-X+) and the RT-880G: one state for the whole firmware, so one Keyer
    // at a time. weight10 = dash / dot in tenths (25..45, 30 = 3:1); acs = auto character spacing (a new character waits
    // until three dots have passed since the last element).
    constexpr int WEIGHT_MIN = 25, WEIGHT_MAX = 45, WEIGHT_STD = 30;

    class Keyer {
    public:
        void begin(uint8_t wpm, KeyerMode mode, int weight10 = WEIGHT_STD, bool acs = false);
        bool update(uint32_t now, bool dit, bool dah);      // returns true while the carrier must be on
    private:
        uint32_t  last;
        bool      started;
    };

    // ---- Envelope: instantaneous RSSI (dBm, ~1 kHz sampling) -> keyed on/off with adaptive threshold ----------------------
    // (Manuel - EA7JRS, 2026-12-26) The level is averaged in power over about a third of a dot before deciding (setDotMs, from the
    // decoder's speed), so a weak signal stands out of the receiver's noise by several dB more than with a fixed smoothing;
    // the threshold sits low in power between noise and signal, so a fade of a few dB does not lose it; and a change
    // only counts once it has held for a moment, on both edges alike, so clicks and short dropouts do not split an element.
    class Envelope {
    public:
        void  begin();
        bool  update(float rssiDbm);                    // one call per millisecond
        bool  update(float rssiDbm, uint32_t nowMs);    // any pace: the time of each reading
        void  setDotMs(uint32_t dotMs);                 // the decoder's dot length: sets the averaging and the debounce
        float noise() const { return noiseDb; }
        float peak() const { return peakDb; }
        float threshold() const;
        // What the detector adds to every element (the average rises to the threshold sooner than it falls back to it), in ms.
        // Take it off the key-up time given to the decoder: keyUp(now - stretchMs()).
        uint32_t stretchMs() const { return (uint32_t)winMs * 2u / 5u; }
        bool  valid() const { return peakDb - noiseDb >= MIN_SNR_DB; }
        float level() const { return smooth; }
        static constexpr float MIN_SNR_DB = 6.0f;
    private:
        static const uint8_t RING = 64;
        float    ring[RING];
        uint8_t  head, count;
        float    smooth, noiseDb, peakDb, dtAvg;
        uint32_t last, clock, changeAt;
        uint16_t winMs, holdMs;
        bool     on, raw, init;
    };

    // ---- Decoder: key up/down timing -> characters ------------------------------------------------------------------------
    // (Manuel - EA7JRS, 2026-12-26) The elements of a letter are kept with their lengths and the gaps between them, and are only
    // turned into dots and dashes when the letter ends, with the speed known by then: the first letters of a station sending
    // faster or slower than expected come out right, and letters that ran together while the speed was still wrong are split
    // again by their gaps. Dot and dash lengths come from the last elements heard, not from a running average of each.
    class Decoder {
    public:
        void begin(uint8_t wpm, bool adaptive);
        void keyDown(uint32_t now);
        void keyUp(uint32_t now);
        // Call often. Returns a character when a letter is complete, ' ' for a word gap, 0 otherwise
        char tick(uint32_t now);
        const char* pending() const { return pat; }         // elements of the letter in progress
        uint8_t wpm() const;                                // current speed estimate
        uint32_t dotLen() const;                            // duracion estimada del punto (ms)
        uint32_t dashLen() const;                           // duracion estimada de la raya (ms)
    private:
        static const uint8_t MAX_EL = 24, HIST = 8;
        uint32_t unit, downAt, upAt;
        uint32_t dotAvg, dashAvg;                           // punto y raya (ms): umbral de division y peso del fist
        bool     down, spacePending;
        char     pat[10];
        uint16_t dur[MAX_EL], gap[MAX_EL];                  // de la letra (o letras) en curso: duracion de cada elemento y hueco anterior
        uint8_t  len;
        uint16_t hist[HIST];                                // ultimas duraciones, para estimar punto y raya
        uint8_t  histN, histAt;
        char     queue[MAX_EL + 4];                         // caracteres ya decididos, por entregar
        uint8_t  qHead, qTail;
        bool     adaptive;
        void     learn(uint32_t d);
        void     preview();
        void     finish();
        void     push(char c);
    };

    // ---- CentreSearch: looks for a keyed signal off the listening frequency (Manuel - EA7JRS, 2026-12-26) -----------------
    // The LoRa chips listen to CW through a 4.8 kHz filter: a station more than about 2 kHz off (a few ppm at 432 MHz) is not
    // heard at all. While nothing is being received the receiver steps round the frequency (0, +step, -step, +2 step ... up
    // to +-span), staying DWELL_MS on each; a step counts when the level there both rises well over the noise and falls
    // back (a keyed signal: a steady carrier does not count). After a full round it moves to the middle of the steps that
    // heard the strongest one and stays; when that goes quiet for idleMs, it looks again. It only moves the receiver.
    class CentreSearch {
    public:
        static constexpr uint32_t DWELL_MS = 700, SETTLE_MS = 30;
        static constexpr float    MIN_OVER_NOISE_DB = 10.0f, MIN_SWING_DB = 8.0f;
        static constexpr int      MAX_STEPS = 17;
        void begin(int stepHz = 1500, int spanHz = 6000, uint32_t idleMs = 15000);
        // One call per reading. signal = the detector has the key down now. Returns the offset to listen on (Hz).
        int  update(float levelDbm, uint32_t nowMs, bool signal);
        bool sweeping() const { return sweep; }         // while true the readings are for the search, not for the decoder
        int  offsetHz() const { return offset; }
        int  heldHz()   const { return held; }
    private:
        int      step, steps, offset, held, idx;
        uint32_t idle, lastSignal, stepAt;
        bool     sweep, started;
        float    sm, maxDb[MAX_STEPS], minDb[MAX_STEPS];
        int      stepOffset(int i) const { return i == 0 ? 0 : ((i + 1) / 2) * step * ((i & 1) ? 1 : -1); }
        void     enter(int i, uint32_t now);
        void     finish(uint32_t now);
    };

}

#endif
