// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
// aprs-core: what a station is set up with, checked the same way everywhere: the APRS-IS passcode of a callsign, whether a
// callsign can be used, and what a digipeater path asks for (the New-N paradigm, aprs.org/fix14439.html). No tables, no C
// library. vectors/rules.tsv has the cases every implementation runs.
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

// The APRS-IS passcode of a callsign. Read without the spaces around it, in capitals, up to the first '-' (no SSID).
uint16_t aprs_passcode(const char *call);

// Can this be a station's callsign? The text as typed, without spaces around it; capitals or not is the same.
// The first of these that applies, in this order:
enum {
	APRS_CALL_OK,
	APRS_CALL_EMPTY,	// nothing before the SSID
	APRS_CALL_NOCALL,	// NOCALL or N0CALL: the factory setting
	APRS_CALL_CHARS,	// something that is not a letter or a digit
	APRS_CALL_SHORT,	// fewer than 3
	APRS_CALL_LONG,		// more than 6
	APRS_CALL_FORM,		// no letter or no digit: not a callsign
	APRS_CALL_SSID,		// the SSID is not one this kind takes
	APRS_CALL_N
};
// The SSID: on the air in AX.25, 0 to 15, written without a leading zero; as an APRS-IS login or in the text frames of
// LoRa APRS, one or two letters or digits
enum { APRS_SSID_AX25, APRS_SSID_IS };
int aprs_call_check(const char *call, int ssid_kind);

// A path, as written in a setting: "WIDE1-1,WIDE2-1" ("" is no digipeaters). Spaces and empty elements are passed over.
enum { APRS_PATH_OK, APRS_PATH_NOTE, APRS_PATH_WARN, APRS_PATH_BAD };	// works / works, worth a remark / loads the network / does not work
enum {
	APRS_PR_NONE,
	// a remark
	APRS_PR_HOPS_LIMIT,	// as many hops as the medium takes: for remote places
	APRS_PR_WIDE1_LATE,	// WIDE1-N only works as the first element
	// loads the network
	APRS_PR_WIDE_BIG,	// WIDEn-N with n above 2
	APRS_PR_HOPS_OVER,	// more hops than the medium takes
	// does not work
	APRS_PR_SYNTAX,		// an element is not a callsign or an alias with an SSID from 0 to 15
	APRS_PR_INTERNET,	// TCPIP, TCPXX or a q construct: those belong to APRS-IS
	APRS_PR_OLD,		// RELAY, WIDE, TRACE or TRACEn-N: digipeaters no longer answer to them
	APRS_PR_NO_HOP,		// WIDEn with no hops left
	APRS_PR_N_OVER,		// WIDEn-N with N above n
	APRS_PR_TOO_MANY,	// more than 8 digipeaters: it does not fit in a frame
	APRS_PR_N
};
enum { APRS_MEDIUM_VHF, APRS_MEDIUM_LORA };	// 1200 / 9600 baud packet: up to 3 hops; LoRa (300 baud or less, one shared channel): up to 2
#define APRS_PATH_WHOLE 0xFF
typedef struct {
	uint8_t level;		// APRS_PATH_*, the worst there is
	uint8_t reason;		// APRS_PR_*: the first of that level, the elements in their order and then the path as a whole
	uint8_t at;		// the element it is about, from 0 (empty ones not counted); APRS_PATH_WHOLE: the path as a whole
	uint8_t hops;		// digipeaters it can go through: WIDEn-N and other alias-digit pairs ask for N, anything else for one,
				// NOGATE and RFONLY for none. Not counted when the path does not work
} aprs_path_t;
void aprs_path_check(const char *path, int medium, aprs_path_t *r);

#ifdef __cplusplus
}
#endif
