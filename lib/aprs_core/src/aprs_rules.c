// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Manuel - EA7JRS
// aprs-core: station settings checked the same way everywhere (see aprs_rules.h)
#include "aprs_rules.h"

static int up(char c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }
static int digit(int c) { return c >= '0' && c <= '9'; }
static int letter(int c) { return c >= 'A' && c <= 'Z'; }
static int blank(char c) { return c == ' ' || c == '\t'; }
// the text without the blanks around it: where it starts, how long it is
static const char *trim(const char *s, int *n)
{
	while (blank(*s)) s++;
	int k = 0;
	while (s[k]) k++;
	while (k && blank(s[k - 1])) k--;
	*n = k;
	return s;
}
static int same(const char *s, int n, const char *w)
{
	for (int i = 0; i < n; i++) if (!w[i] || up(s[i]) != w[i]) return 0;
	return !w[n];
}

uint16_t aprs_passcode(const char *call)
{
	int n, k = 0;
	const char *s = trim(call, &n);
	uint16_t h = 0x73E2;
	while (k < n && s[k] != '-') k++;
	while (k && blank(s[k - 1])) k--;
	for (int i = 0; i < k; i++) h ^= (uint16_t)((unsigned char)up(s[i]) << (i & 1 ? 0 : 8));
	return h & 0x7FFF;
}

// an SSID of AX.25: 0 to 15 with no leading zero; -1 if it is not one
static int ssid_ax25(const char *s, int n)
{
	if (n == 1 && digit(s[0])) return s[0] - '0';
	if (n == 2 && s[0] == '1' && s[1] >= '0' && s[1] <= '5') return 10 + s[1] - '0';
	return -1;
}
int aprs_call_check(const char *call, int ssid_kind)
{
	int n, b = 0, letters = 0, digits = 0;
	const char *s = trim(call, &n);
	while (b < n && s[b] != '-') b++;
	if (!b) return APRS_CALL_EMPTY;
	if (same(s, b, "NOCALL") || same(s, b, "N0CALL")) return APRS_CALL_NOCALL;
	for (int i = 0; i < b; i++) {
		const int c = up(s[i]);
		if (letter(c)) letters++; else if (digit(c)) digits++; else return APRS_CALL_CHARS;
	}
	if (b < 3) return APRS_CALL_SHORT;
	if (b > 6) return APRS_CALL_LONG;
	if (!letters || !digits) return APRS_CALL_FORM;
	if (b == n) return APRS_CALL_OK;
	const char *q = s + b + 1;
	const int m = n - b - 1;
	if (ssid_kind == APRS_SSID_AX25) return ssid_ax25(q, m) < 0 ? APRS_CALL_SSID : APRS_CALL_OK;
	if (m < 1 || m > 2) return APRS_CALL_SSID;
	for (int i = 0; i < m; i++) if (!letter(up(q[i])) && !digit(q[i])) return APRS_CALL_SSID;
	return APRS_CALL_OK;
}

static uint8_t level_of(int reason)
{
	return reason >= APRS_PR_SYNTAX ? APRS_PATH_BAD : reason >= APRS_PR_WIDE_BIG ? APRS_PATH_WARN : reason ? APRS_PATH_NOTE : APRS_PATH_OK;
}
static void found(aprs_path_t *r, int reason, int at)
{
	const uint8_t l = level_of(reason);
	if (l > r->level) { r->level = l; r->reason = (uint8_t)reason; r->at = (uint8_t)at; }
}
// one element, n characters with no blanks around: what is wrong with it (APRS_PR_*), and the hops it asks for
static int element(const char *s, int n, int *hops, int *wide1)
{
	int b = 0, ssid = 0;
	*hops = 1; *wide1 = 0;
	while (b < n && s[b] != '-') b++;
	if (b < 1 || b > 6) return APRS_PR_SYNTAX;
	for (int i = 0; i < b; i++) if (!letter(up(s[i])) && !digit(s[i])) return APRS_PR_SYNTAX;
	if (b < n && (ssid = ssid_ax25(s + b + 1, n - b - 1)) < 0) return APRS_PR_SYNTAX;
	if (same(s, b, "TCPIP") || same(s, b, "TCPXX") || (b == 3 && up(s[0]) == 'Q' && up(s[1]) == 'A' && letter(up(s[2])))) return APRS_PR_INTERNET;
	if (same(s, b, "NOGATE") || same(s, b, "RFONLY")) { *hops = 0; return APRS_PR_NONE; }
	if (same(s, b, "RELAY") || same(s, b, "WIDE") || same(s, b, "TRACE")) return APRS_PR_OLD;
	// an alias and a digit, "WIDE2" or "SP3": the digit is n and the SSID the hops left, N
	int alias = b >= 2 && s[b - 1] >= '1' && s[b - 1] <= '7';
	for (int i = 0; alias && i < b - 1; i++) if (!letter(up(s[i]))) alias = 0;
	if (!alias) return APRS_PR_NONE;
	const int nn = s[b - 1] - '0';
	if (same(s, b - 1, "TRACE")) return APRS_PR_OLD;
	if (!same(s, b - 1, "WIDE")) { if (ssid) *hops = ssid; return APRS_PR_NONE; }
	*wide1 = nn == 1;
	*hops = ssid;
	if (!ssid) return APRS_PR_NO_HOP;
	if (ssid > nn) return APRS_PR_N_OVER;
	return nn > 2 ? APRS_PR_WIDE_BIG : APRS_PR_NONE;
}
void aprs_path_check(const char *path, int medium, aprs_path_t *r)
{
	const int limit = medium == APRS_MEDIUM_LORA ? 2 : 3;
	int count = 0, hops = 0, late = -1;
	r->level = APRS_PATH_OK; r->reason = APRS_PR_NONE; r->at = APRS_PATH_WHOLE; r->hops = 0;
	for (const char *s = path; ; ) {
		int n = 0, h, w1;
		while (s[n] && s[n] != ',') n++;
		const char *e = s;
		int k = n;
		while (k && blank(*e)) { e++; k--; }
		while (k && blank(e[k - 1])) k--;
		if (k) {
			const int at = count < 255 ? count : 254;
			found(r, element(e, k, &h, &w1), at);
			if (w1 && count && late < 0) late = at;
			hops += h;
			if (hops > 99) hops = 99;
			if (count < 1000) count++;
		}
		if (!s[n]) break;
		s += n + 1;
	}
	if (count > 8) found(r, APRS_PR_TOO_MANY, APRS_PATH_WHOLE);
	if (hops > limit) found(r, APRS_PR_HOPS_OVER, APRS_PATH_WHOLE);
	else if (hops == limit && medium != APRS_MEDIUM_LORA) found(r, APRS_PR_HOPS_LIMIT, APRS_PATH_WHOLE);
	if (late >= 0) found(r, APRS_PR_WIDE1_LATE, late);
	r->hops = r->level == APRS_PATH_BAD ? 0 : (uint8_t)hops;
}
