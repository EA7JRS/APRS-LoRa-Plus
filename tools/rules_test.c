// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
// aprs-core: vectors/rules.tsv through aprs_rules.c, and any text at all through it without harm.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aprs_rules.h"

static int checks, fails;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL "); printf(__VA_ARGS__); printf("\n"); } } while (0)
static const char *const calls[APRS_CALL_N] = { "ok", "empty", "nocall", "chars", "short", "long", "form", "ssid" };
static const char *const levels[] = { "ok", "note", "warn", "bad" };
static const char *const reasons[APRS_PR_N] = { "none", "limit", "wide1", "big", "over", "syntax", "internet", "old", "nohop", "nover", "many" };

int main(int argc, char **argv)
{
	FILE *f = fopen(argc > 1 ? argv[1] : "vectors/rules.tsv", "r");
	if (!f) { printf("no vectors\n"); return 1; }
	char line[600]; int cases = 0;
	while (fgets(line, sizeof line, f)) {
		if (line[0] == '#' || line[0] == '\n') continue;
		line[strcspn(line, "\r\n")] = 0;
		char *c[4]; int nc = 0;
		for (char *s = line; s && nc < 4; ) { c[nc++] = s; s = strchr(s, '\t'); if (s) *s++ = 0; }
		CHECK(nc == 4, "%s: %d columns", c[0], nc);
		if (nc != 4) continue;
		char in[300]; int n = 0;
		if (strcmp(c[2], "-")) for (const char *s = c[2]; *s; s++) in[n++] = *s == '_' ? ' ' : *s;
		in[n] = 0; cases++;
		if (!strcmp(c[0], "passcode")) { CHECK(aprs_passcode(in) == atoi(c[3]), "passcode '%s': %d, not %s", in, aprs_passcode(in), c[3]); continue; }
		if (!strcmp(c[0], "call")) {
			int r = aprs_call_check(in, !strcmp(c[1], "is") ? APRS_SSID_IS : APRS_SSID_AX25);
			CHECK(!strcmp(c[1], "is") || !strcmp(c[1], "ax25"), "call: mode %s", c[1]);
			CHECK(!strcmp(calls[r], c[3]), "call %s '%s': %s, not %s", c[1], in, calls[r], c[3]);
			continue;
		}
		CHECK(!strcmp(c[0], "path") && (!strcmp(c[1], "vhf") || !strcmp(c[1], "lora")), "%s %s?", c[0], c[1]);
		aprs_path_t p; aprs_path_check(in, !strcmp(c[1], "lora") ? APRS_MEDIUM_LORA : APRS_MEDIUM_VHF, &p);
		char *w = strtok(c[3], " ");
		CHECK(w && !strcmp(w, levels[p.level]), "path %s '%s': %s (%s), not %s", c[1], in, levels[p.level], reasons[p.reason], w);
		while ((w = strtok(0, " "))) {
			if (!strncmp(w, "reason=", 7)) CHECK(!strcmp(w + 7, reasons[p.reason]), "path %s '%s': reason %s, not %s", c[1], in, reasons[p.reason], w + 7);
			else if (!strncmp(w, "hops=", 5)) CHECK(atoi(w + 5) == p.hops, "path %s '%s': %d hops, not %s", c[1], in, p.hops, w + 5);
			else if (!strncmp(w, "at=", 3)) CHECK(!strcmp(w + 3, "all") ? p.at == APRS_PATH_WHOLE : atoi(w + 3) == p.at, "path %s '%s': at %d, not %s", c[1], in, p.at, w + 3);
			else CHECK(0, "path '%s': %s?", in, w);
		}
	}
	fclose(f);
	// any text: an answer within range, and the same one for the same text in small letters
	unsigned r = 7; static const char abc[] = "WIDETRACERELAYwide012345679-,-, *qAxZ/\tNOGATCPIPSXEA7JRS\xF1";
	for (int i = 0; i < 300000; i++) {
		char a[80], b[80]; int n;
		r = r * 1103515245u + 12345u; n = (int)(r >> 16) % 40;
		for (int k = 0; k < n; k++) { r = r * 1103515245u + 12345u; a[k] = abc[(r >> 16) % (sizeof abc - 1)]; b[k] = (char)(a[k] >= 'A' && a[k] <= 'Z' ? a[k] + 32 : a[k]); }
		a[n] = b[n] = 0;
		aprs_path_t p, q; aprs_path_check(a, i & 1, &p); aprs_path_check(b, i & 1, &q);
		int c1 = aprs_call_check(a, i & 1), c2 = aprs_call_check(b, i & 1);
		if (p.level > APRS_PATH_BAD || p.reason >= APRS_PR_N || memcmp(&p, &q, sizeof p) || (unsigned)c1 >= APRS_CALL_N || c1 != c2 || aprs_passcode(a) != aprs_passcode(b) || aprs_passcode(a) > 0x7FFF
		    || (p.level == APRS_PATH_OK) != (p.reason == APRS_PR_NONE)) { CHECK(0, "'%s'", a); break; }
	}
	printf("%s: %d cases, %d checks, %d failures\n", argc > 1 ? argv[1] : "vectors/rules.tsv", cases, checks, fails);
	return fails != 0;
}
