
// ---- IARU band plans (70 cm / 33 cm) used by the LoRa / FSK profile cards ----
// Amateur allocation limits (MHz) per IARU region. National rules always prevail.
const IARU_REGIONS = {
    1: { name: "Region 1 (Europe, Africa, Middle East)", bands: [[430.0, 440.0]] },
    2: { name: "Region 2 (Americas)",                    bands: [[420.0, 450.0], [902.0, 928.0]] },
    3: { name: "Region 3 (Asia-Pacific)",                bands: [[430.0, 440.0]] }
};
// Channel presets: [label, MHz]. Region 1 digital segments from the IARU R1 UHF band plan; Region 3 from the WIA 70 cm plan.
const IARU_CHANNELS = {
    1: [
        ["433.625  Digital communications", 433.625], ["433.650  Digital communications", 433.65],
        ["433.675  Digital communications", 433.675], ["433.700  Digital communications", 433.7],
        ["433.725  Digital communications", 433.725], ["433.750  Digital communications", 433.75],
        ["433.775  LoRa APRS / Digital communications", 433.775],
        ["434.450  Digital communications", 434.45], ["434.475  Digital communications", 434.475],
        ["434.500  Digital communications", 434.5], ["434.525  Digital communications", 434.525],
        ["434.550  Digital communications", 434.55], ["434.575  Digital communications", 434.575],
        ["434.855  LoRa APRS Poland", 434.855],
        ["438.025  Digital communications", 438.025], ["438.050  Digital communications", 438.05],
        ["438.075  Digital communications", 438.075], ["438.100  Digital communications", 438.1],
        ["438.125  Digital communications", 438.125], ["438.150  Digital communications", 438.15],
        ["438.175  Digital communications", 438.175],
        ["439.9125 LoRa APRS UK", 439.9125]
    ],
    2: [
        ["433.775  LoRa APRS (check local plan)", 433.775]
    ],
    3: [
        ["433.775  LoRa APRS (check local plan)", 433.775],
        ["439.100  APRS (Australia)", 439.1],
        ["439.125  Internet gateways (Australia)", 439.125],
        ["439.150  Internet gateways (Australia)", 439.15]
    ]
};
// APRS FSK 9600 (G3RUH, ~12 kHz): same digital channels plus the IARU R1 narrow-band APRS frequency 432.500.
const IARU_CHANNELS_FSK = {
    1: [["432.500  APRS (IARU R1, 12 kHz)", 432.5]].concat(IARU_CHANNELS[1].filter(c => c[1] < 439)),
    2: IARU_CHANNELS[2], 3: IARU_CHANNELS[3]
};
// CW / telegraphy per region, from the official plans: R1 UHF-Bandplan (432.000-432.100 MGM and telegraphy, centre 432.050),
// R2 Band plan (432.000-432.100 CW EME / weak signal, calling 432.100; 33 cm weak-signal calling 902.100 / 903.100),
// R3-004 (431.9-432.24 EME / weak signal; no CW or beacon sub-segments are defined).
const IARU_CHANNELS_CW = {
    1: [["432.025  CW (weak-signal / EME)", 432.025], ["432.050  Telegraphy centre of activity (IARU R1)", 432.05],
        ["432.075  CW / telegraphy", 432.075], ["432.100  CW / SSB calling", 432.1]],
    2: [["432.025  CW (EME / weak signal, IARU R2)", 432.025], ["432.050  CW weak signal (IARU R2)", 432.05],
        ["432.100  CW / SSB calling (IARU R2)", 432.1], ["902.100  33 cm CW / SSB calling (IARU R2)", 902.1],
        ["903.100  33 cm CW / SSB calling (IARU R2)", 903.1]],
    3: [["432.050  CW weak signal (IARU R3 431.9-432.24)", 432.05], ["432.100  CW / SSB weak signal (IARU R3)", 432.1]]
};
// CW Beacon profile = telegraphy channels + beacon segments. The plans fix no channels inside the beacon segments,
// so these points are suggestions; ask your national beacon coordinator (e.g. URE) before choosing one.
//   R1: 432.400-432.490 beacons exclusive.  R2: 432.300-432.400 CW beacons, 432.400-432.420 digital beacons, 903.000-903.100 (33 cm).  R3: none defined.
const IARU_CHANNELS_CWB = {
    1: [["432.410  Beacon segment (IARU R1, exclusive)", 432.41], ["432.430  Beacon segment (IARU R1, exclusive)", 432.43],
        ["432.450  Beacon segment (IARU R1, exclusive)", 432.45], ["432.470  Beacon segment (IARU R1, exclusive)", 432.47]].concat(IARU_CHANNELS_CW[1]),
    2: [["432.320  CW beacon segment (IARU R2 432.3-432.4)", 432.32], ["432.350  CW beacon segment (IARU R2 432.3-432.4)", 432.35],
        ["432.380  CW beacon segment (IARU R2 432.3-432.4)", 432.38], ["903.050  33 cm beacon segment (IARU R2 903.0-903.1)", 903.05]].concat(IARU_CHANNELS_CW[2]),
    3: IARU_CHANNELS_CW[3]
};
// APRS AFSK 1200 on 2 m (LilyGO T-TWR, SA868 radio), per country: sigidwiki.com/wiki/APRS, VK2KFJ (VK / ZL), Japanese APRS frequency table.
const IARU_VHF_BANDS = { 1: [144.0, 146.0], 2: [144.0, 148.0], 3: [144.0, 148.0] };
const IARU_CHANNELS_VHF = {
    1: [["144.800  APRS (Europe, Africa, Russia)", 144.8]],
    2: [["144.390  APRS (North America, Chile, Colombia)", 144.39], ["144.930  APRS (Argentina, Uruguay)", 144.93], ["145.570  APRS (Brazil)", 145.57]],
    3: [["144.390  APRS (Indonesia, Malaysia, Thailand)", 144.39], ["145.175  APRS (Australia)", 145.175], ["144.575  APRS (New Zealand)", 144.575],
        ["144.640  APRS (China)", 144.64], ["144.660  APRS 1200 baud (Japan)", 144.66]]
};
// 70 cm (T-TWR UHF): 432.500 IARU R1 70 cm plan ("APRS frequency"), 439.100 WIA 70 cm plan (Australia), 431.040 Japanese table. Region 2: no common channel.
const IARU_CHANNELS_UHF = {
    1: [["432.500  APRS (IARU Region 1)", 432.5]],
    2: [],
    3: [["439.100  APRS (Australia)", 439.1], ["431.040  APRS 1200 baud (Japan)", 431.04]]
};
// FT8 on 70 cm: 432.174 MHz dial from the WSJT-X frequency list, valid in all three regions.
const IARU_CHANNELS_FT8 = {
    1: [["432.174  FT8 (WSJT-X, 70 cm)", 432.174]], 2: [["432.174  FT8 (WSJT-X, 70 cm)", 432.174]], 3: [["432.174  FT8 (WSJT-X, 70 cm)", 432.174]]
};
// WSPR on 70 cm: dial 432.300 MHz -> 432.3015 central (dial + 1500 Hz), WSJT-X list, all regions.
const IARU_CHANNELS_WSPR = {
    1: [["432.300  WSPR dial (70 cm)", 432.3015]], 2: [["432.300  WSPR dial (70 cm)", 432.3015]], 3: [["432.300  WSPR dial (70 cm)", 432.3015]]
};
// DAPNET (POCSAG) common network frequencies (hampager.de); the network is Europe-centric (Region 1). Elsewhere use the local one.
const IARU_CHANNELS_DAPNET = {
    1: [["439.9875  DAPNET (70 cm, Europe)", 439.9875], ["144.8625  DAPNET (2 m, Europe)", 144.8625]], 2: [], 3: []
};
// M17 suggested simplex frequencies (M17 project); match the IARU R1 plan: 433.475 (70 cm), 144.875 (2 m).
const IARU_CHANNELS_M17 = {
    1: [["433.475  M17 (70 cm)", 433.475], ["144.875  M17 (2 m)", 144.875]], 2: [], 3: []
};
// RTTY en 70 cm (IARU R1 / Espana): referencia clasica AFSK 433.600 dentro del tramo de modos digitales/todos los modos
// (433.600-434.000); 432.600 aparece en planes historicos (tramo de todos los modos 432.500-432.975). Modo raro en UHF (la
// actividad RTTY esta en HF). R2/R3 sin referencia fija -> Custom + aviso de segmento. Fuentes: planes de banda URE (EA7JRS).
const IARU_CHANNELS_RTTY = {
    1: [["433.600  RTTY reference (70 cm, IARU R1)", 433.6], ["432.600  RTTY (historical, 70 cm, R1)", 432.6]], 2: [], 3: []
};
// T-TWR (SA868): band of the module and the transmit ranges fixed in the firmware (FmCore::txAllowed, region from the GPS)
const TTWR_TX = { VHF: { 1: [[144.0, 146.0]], 2: [[144.0, 148.0]], 3: [[144.0, 148.0]] },
                  UHF: { 1: [[430.0, 440.0]], 2: [[430.0, 450.0]], 3: [[430.0, 440.0]] } };
const TTWR_RX = { VHF: [136, 174], UHF: [400, 480] };
// CW on 2 m (T-TWR VHF): IARU R1 VHF plan (144.000-144.110 telegraphy, centre 144.050; beacons 144.400-144.490 exclusive),
// R2 (ARRL plan: 144.000-144.050 EME CW, 144.050-144.100 general CW; beacons 144.275-144.300), R3 (144.050 CW).
const IARU_CHANNELS_CW_VHF = {
    1: [["144.025  CW (weak-signal / EME)", 144.025], ["144.050  Telegraphy centre of activity (IARU R1)", 144.05], ["144.075  CW / telegraphy", 144.075]],
    2: [["144.025  CW (EME, IARU R2)", 144.025], ["144.060  CW general (IARU R2 144.05-144.10)", 144.06], ["144.075  CW general (IARU R2)", 144.075]],
    3: [["144.050  CW (IARU R3)", 144.05]]
};
const IARU_CHANNELS_CWB_VHF = {
    1: [["144.410  Beacon segment (IARU R1, exclusive)", 144.41], ["144.430  Beacon segment (IARU R1, exclusive)", 144.43],
        ["144.450  Beacon segment (IARU R1, exclusive)", 144.45], ["144.470  Beacon segment (IARU R1, exclusive)", 144.47]].concat(IARU_CHANNELS_CW_VHF[1]),
    2: [["144.280  Beacon segment (IARU R2 144.275-144.300)", 144.28], ["144.290  Beacon segment (IARU R2 144.275-144.300)", 144.29]].concat(IARU_CHANNELS_CW_VHF[2]),
    3: IARU_CHANNELS_CW_VHF[3]
};
let RADIO_BAND = "";                                        // "" LoRa boards; "VHF" / "UHF" on the T-TWR (SA868), from /api/info
const IARU_WIRES = [];                                      // refill of every IARU profile card when the band becomes known
let SA868_BAND = "";                                        // "VHF" / "UHF" from /api/info; until then, from the frequency
let sa868Refill = null;
function sa868IaruWire() {
    const g = id => document.getElementById(id);
    const reg = g("sa868.iaruRegion"), preset = g("sa868.preset"), rx = g("sa868.rxMHz"), tx = g("sa868.txMHz"), info = g("sa868.bandinfo");
    const key = v => String(Math.round(parseFloat(v) * 1e4));
    const uhf = () => SA868_BAND ? SA868_BAND === "UHF" : parseFloat(rx.value) >= 300;
    const table = () => uhf() ? IARU_CHANNELS_UHF : IARU_CHANNELS_VHF;
    const refresh = () => {
        const r = parseInt(reg.value, 10), f = parseFloat(rx.value);
        const bands = TTWR_TX[uhf() ? "UHF" : "VHF"][r];
        const ok = bands.some(b => f >= b[0] && f <= b[1]);
        info.className = ok ? "text-muted" : "text-danger fw-semibold";
        info.textContent = (uhf() ? "70 cm" : "2 m") + " transmit range, " + IARU_REGIONS[r].name + ": " + bands.map(b => b[0] + "\u2013" + b[1]).join(" / ") + " MHz"
            + (ok ? "" : " \u2014 the frequency is OUTSIDE it") + ". National rules prevail."
            + (table()[r].length ? "" : " No common APRS channel in this region: enter the local one.");
    };
    const fill = () => {
        const r = parseInt(reg.value, 10);
        preset.innerHTML = ['<option value="">Custom</option>'].concat(table()[r].map(c => '<option value="' + c[1] + '">' + c[0] + '</option>')).join("");
        const cur = [...preset.options].find(o => o.value && key(o.value) === key(rx.value));
        preset.value = cur ? cur.value : "";
    };
    preset.addEventListener("change", () => { if (preset.value) { rx.value = preset.value; tx.value = preset.value; } refresh(); });
    reg.addEventListener("change", () => {
        // a channel of the old region that does not exist in the new one becomes the new region's first channel (as the automatic region does)
        const t = table(), all = [].concat(...Object.values(t)).map(c => key(c[1])), next = t[parseInt(reg.value, 10)];
        if (next.length && all.includes(key(rx.value)) && !next.some(c => key(c[1]) === key(rx.value))) { rx.value = next[0][1].toFixed(4); tx.value = rx.value; }
        fill(); refresh();
    });
    rx.addEventListener("input", () => { fill(); refresh(); });
    sa868Refill = () => { fill(); refresh(); };
    fill(); refresh();
}
function iaruList(o, region) {
    const vhf = RADIO_BAND === "VHF";
    const t = o && o.kind === "cwb" ? (vhf ? IARU_CHANNELS_CWB_VHF : IARU_CHANNELS_CWB) : o && o.kind === "cw" ? (vhf ? IARU_CHANNELS_CW_VHF : IARU_CHANNELS_CW)
            : (o && o.kind === "fsk" ? IARU_CHANNELS_FSK : IARU_CHANNELS);
    const list = t[region] || [];
    if (!RADIO_BAND) return list;
    const rx = TTWR_RX[RADIO_BAND];                         // T-TWR: only what the module can tune (no 33 cm, no 70 cm on the VHF module)
    return list.filter(c => c[1] >= rx[0] && c[1] <= rx[1]);
}
function iaruBands(region) {
    if (RADIO_BAND) return TTWR_TX[RADIO_BAND][region] || TTWR_TX[RADIO_BAND][1];
    return (IARU_REGIONS[region] || IARU_REGIONS[1]).bands;
}
function iaruCheckFrequency(region, hz) {
    const mhz = hz / 1e6;
    return iaruBands(region).some(b => mhz >= b[0] && mhz <= b[1]);
}
function iaruBandText(region) {
    return iaruBands(region).map(b => b[0] + "–" + b[1] + " MHz").join(" / ");
}
// Reusable "IARU region + band plan channel + frequency + power" group (FSK profiles and the two CW profiles).
// o: { regionName, freqName, powerName, region, freq, power }  (ids = names)
function iaruProfileHtml(o) {
    return `
        <div class="form-floating col-6 col-md-4 px-1 mb-2">
            <select class="form-select form-select-sm" name="${o.regionName}" id="${o.regionName}">
                ${[1, 2, 3].map(r => `<option value="${r}" ${(o.region || 1) == r ? 'selected' : ''}>${IARU_REGIONS[r].name}</option>`).join('')}
            </select>
            <label for="${o.regionName}">IARU region</label>
        </div>
        <div class="form-floating col-12 col-md-4 px-1 mb-2">
            <select class="form-select form-select-sm" id="${o.regionName}.preset"></select>
            <label for="${o.regionName}.preset">IARU band plan channel</label>
        </div>
        <div class="col-12 px-1 mb-1"><small class="text-muted" id="${o.regionName}.bandinfo"></small></div>
        <div class="form-floating col-6 col-md-3 px-1 mb-2">
            <input type="number" class="form-control form-control-sm" name="${o.freqName}" id="${o.freqName}" min="137000000" max="1020000000" required value="${o.freq}">
            <label for="${o.freqName}">Frequency (Hz)</label>
        </div>
        <div class="form-floating col-4 col-md-2 px-1 mb-2">
            <input type="number" class="form-control form-control-sm" name="${o.powerName}" id="${o.powerName}" min="2" max="22" required value="${o.power}">
            <label for="${o.powerName}">Power (dBm)</label>
        </div>`;
}
function iaruProfileWire(root, o) {
    const $ = id => root.querySelector('[id="' + id + '"]');
    const regSel = $(o.regionName), preset = $(o.regionName + ".preset"), freq = $(o.freqName), info = $(o.regionName + ".bandinfo");
    const refresh = () => {
        const region = parseInt(regSel.value, 10);
        const ok = iaruCheckFrequency(region, parseFloat(freq.value));
        info.className = ok ? "text-muted" : "text-danger fw-semibold";
        info.textContent = (RADIO_BAND ? (RADIO_BAND === "UHF" ? "70 cm" : "2 m") + " transmit range of the T-TWR, " : "Amateur allocation, ") + IARU_REGIONS[region].name + ": " + iaruBandText(region)
            + (ok ? "" : " \u2014 the frequency is OUTSIDE this region's amateur allocation") + ". National rules prevail.";
    };
    const fillPresets = () => {
        const region = parseInt(regSel.value, 10);
        preset.innerHTML = ['<option value="">Custom</option>'].concat(iaruList(o, region).map(c => '<option value="' + Math.round(c[1] * 1e6) + '">' + c[0] + '</option>')).join("");
        const cur = String(Math.round(parseFloat(freq.value)));
        if ([...preset.options].some(x => x.value === cur)) preset.value = cur;
    };
    preset.addEventListener("change", () => { if (preset.value) freq.value = preset.value; refresh(); });
    regSel.addEventListener("change", () => { fillPresets(); refresh(); });
    const onBand = () => {                                  // band known (T-TWR): limits of the field, channel list and text
        if (RADIO_BAND && !(o.kind === "fsk" && RADIO_BAND === "VHF")) {   // the FSK card is hidden on the VHF module: left as it is
            const lo = TTWR_RX[RADIO_BAND][0] * 1e6, hi = TTWR_RX[RADIO_BAND][1] * 1e6, f = parseFloat(freq.value);
            // outside the module the firmware uses 144.050 / 432.050 MHz (SA868::cwFreqHz): show that instead of blocking Save
            if (!(f >= lo && f <= hi)) freq.value = o.kind === "fsk" ? 432500000 : (RADIO_BAND === "UHF" ? 432050000 : 144050000);
            freq.min = lo; freq.max = hi;
        }
        fillPresets(); refresh();
    };
    IARU_WIRES.push(onBand);
    if (RADIO_BAND) onBand();
    freq.addEventListener("input", () => {
        const cur = String(Math.round(parseFloat(freq.value)));
        preset.value = [...preset.options].some(x => x.value === cur) ? cur : "";
        refresh();
    });
    fillPresets();
    refresh();
}

// ---- Band-plan presets + segment warning for standalone mode frequency fields (FT8, M17, DAPNET, SSDV, RTTY, FT4, FST4W, LR-FHSS) ----
// Mirrors IARU_Plan::allowed / txWarning of the firmware. Region from the GPS (/api/info "region") or the chosen one; national rules prevail.
let IARU_REGION_INFO = 0;                                   // region detectada por GPS (0 = desconocida); la fija el handler de /api/info
const BANDPLAN_REFRESH = [];
function bandAllowed(region, hz) {                          // = IARU_Plan::allowed
    if (region === 2) return (hz >= 144e6 && hz <= 148e6) || (hz >= 420e6 && hz <= 450e6) || (hz >= 902e6 && hz <= 928e6);
    if (region === 3) return (hz >= 144e6 && hz <= 148e6) || (hz >= 430e6 && hz <= 440e6);
    return (hz >= 144e6 && hz <= 146e6) || (hz >= 430e6 && hz <= 440e6);
}
function bandPlanWarn(region, hz, known) {                 // mensaje de aviso ("" si bien); si la region es desconocida solo el satelite (global)
    if (hz >= 435e6 && hz <= 438e6) return "435–438 MHz is the satellite segment — avoid terrestrial transmission.";
    if (!known) return "";
    if (!bandAllowed(region, hz)) return "Outside the amateur band of " + IARU_REGIONS[region].name + " — national rules prevail.";
    if (region === 1 && hz >= 432.4e6 && hz <= 432.5e6) return "432.400–432.490 MHz is a beacon-only segment (IARU R1) — do not transmit here.";
    if (region === 2 && hz >= 432.3e6 && hz <= 432.4e6) return "432.300–432.400 MHz is a beacon segment (IARU R2) — do not transmit here.";
    return "";
}
// opt: { unit:'mhz'|'hz', kind:'ft8'|'wspr'|'dapnet'|'m17'|'' , presetRegion:()=>r, warnRegion:()=>r, warnKnown:()=>bool }
function attachModeBandPlan(freqId, opt) {
    const freq = document.getElementById(freqId);
    if (!freq || freq.dataset.bandplan) return;            // ausente o ya enganchado
    freq.dataset.bandplan = "1";
    const fc = freq.closest(".form-floating") || freq.parentElement;
    const toHz = () => opt.unit === "hz" ? Math.round(parseFloat(freq.value)) : Math.round(parseFloat(freq.value) * 1e6);
    const fromMHz = mhz => opt.unit === "hz" ? String(Math.round(mhz * 1e6)) : mhz.toFixed(6).replace(/0+$/, "").replace(/\.$/, "");
    const tables = { ft8: IARU_CHANNELS_FT8, wspr: IARU_CHANNELS_WSPR, dapnet: IARU_CHANNELS_DAPNET, m17: IARU_CHANNELS_M17, rtty: IARU_CHANNELS_RTTY };
    let preset = null;
    if (opt.kind && tables[opt.kind]) {                    // dropdown de presets delante del campo
        const wrap = document.createElement("div");
        wrap.className = "form-floating col-12 col-md-6 px-1 mb-2";
        preset = document.createElement("select");
        preset.className = "form-select form-select-sm";
        preset.id = freqId + ".preset";
        const lab = document.createElement("label");
        lab.setAttribute("for", preset.id);
        lab.textContent = "IARU band plan channel";
        wrap.appendChild(preset); wrap.appendChild(lab);
        fc.parentElement.insertBefore(wrap, fc);
        preset.addEventListener("change", () => { if (preset.value) { freq.value = fromMHz(parseFloat(preset.value)); freq.dispatchEvent(new Event("input", { bubbles: true })); } });
    }
    const warn = document.createElement("small");
    warn.className = "text-muted d-block px-1 mb-1";
    warn.id = freqId + ".bandwarn";
    fc.parentElement.insertBefore(warn, fc.nextSibling);
    const refresh = () => {
        if (preset) {
            const r = opt.presetRegion ? opt.presetRegion() : 1;
            const list = tables[opt.kind][r] || [];
            preset.innerHTML = ['<option value="">Custom</option>'].concat(list.map(c => '<option value="' + c[1] + '">' + c[0] + '</option>')).join("");
            const curHz = toHz();
            const match = [...preset.options].find(o => o.value && Math.round(parseFloat(o.value) * 1e6) === curHz);
            preset.value = match ? match.value : "";
        }
        const r = opt.warnRegion ? opt.warnRegion() : (IARU_REGION_INFO || 1);
        const known = opt.warnKnown ? opt.warnKnown() : (IARU_REGION_INFO > 0);
        const v = parseFloat(freq.value);
        const msg = isFinite(v) ? bandPlanWarn(r, toHz(), known) : "";
        warn.textContent = msg;
        warn.className = (msg ? "text-danger fw-semibold" : "text-muted") + " d-block px-1 mb-1";
    };
    freq.addEventListener("input", refresh);
    const regSel = opt.kind === "ft8" ? document.getElementById("ft.ft8Region") : opt.kind === "m17" ? document.getElementById("sa868.iaruRegion") : null;
    if (regSel) regSel.addEventListener("change", refresh);
    BANDPLAN_REFRESH.push(refresh);
    refresh();
}
function wireBandPlans() {                                  // llamado al cargar los ajustes (los campos ya tienen valor)
    attachModeBandPlan("ft.ft8FreqMHz", { unit: "mhz", kind: "ft8", presetRegion: () => parseInt(document.getElementById("ft.ft8Region").value, 10) || 1, warnRegion: () => parseInt(document.getElementById("ft.ft8Region").value, 10) || 1, warnKnown: () => true });
    attachModeBandPlan("ft.ft4FreqMHz", { unit: "mhz", kind: "", warnRegion: () => parseInt(document.getElementById("ft.ft8Region").value, 10) || 1, warnKnown: () => true });
    attachModeBandPlan("ft.fstFreqMHz", { unit: "mhz", kind: "", warnRegion: () => parseInt(document.getElementById("ft.ft8Region").value, 10) || 1, warnKnown: () => true });
    attachModeBandPlan("sa868.m17MHz", { unit: "mhz", kind: "m17", presetRegion: () => parseInt(document.getElementById("sa868.iaruRegion").value, 10) || 1, warnRegion: () => parseInt(document.getElementById("sa868.iaruRegion").value, 10) || 1, warnKnown: () => true });
    attachModeBandPlan("dapnet.freqMHz", { unit: "mhz", kind: "dapnet", presetRegion: () => 1 });
    attachModeBandPlan("ssdv.freqMHz", { unit: "mhz", kind: "" });
    attachModeBandPlan("rtty.freqMHz", { unit: "mhz", kind: "rtty", presetRegion: () => IARU_REGION_INFO || 1 });
    attachModeBandPlan("lrfhss.freqHz", { unit: "hz", kind: "" });
}

// Custom scripts

let currentSettings = null;

function backupSettings() {
    const data =
        "data:text/json;charset=utf-8," +
        encodeURIComponent(JSON.stringify(currentSettings));
    const a = document.createElement("a");
    a.setAttribute("href", data);
    a.setAttribute("download", "TrackerConfigurationBackup.json");
    a.click();
}

document.getElementById("backup").onclick = backupSettings;

document.getElementById("restore").onclick = function (e) {
    e.preventDefault();

    document.querySelector("input[type=file]").click();
};

document.querySelector("input[type=file]").onchange = function () {
    const files = document.querySelector("input[type=file]").files;

    if (!files.length) return;

    const file = files.item(0);

    const reader = new FileReader();
    reader.readAsText(file);
    reader.onload = () => {
        const data = JSON.parse(reader.result);

        loadSettings(data);
    };
};

function fetchSettings() {
    fetch("/configuration.json")
        .then((response) => response.json())
        .then((settings) => {
            console.log(settings);
            loadSettings(settings);
        })
        .catch((err) => {
            console.error(err);

            alert(`Failed to load configuration`);
        });
}

// AIS nautical profile (4th beacon): vessel types. Must match src/ais_vessel.cpp
const AIS_VESSELS = [
    { id: 0,  label: "Sailing yacht (recreational)",   cls: "B-CS", ssid: 5, overlay: "/",  symbol: "Y", group: "Recreational (AIS Class B)" },
    { id: 1,  label: "Power boat (recreational)",      cls: "B-SO", ssid: 8, overlay: "/",  symbol: "s", group: "Recreational (AIS Class B)" },
    { id: 2,  label: "Cargo ship",                     cls: "A",    ssid: 8, overlay: "C",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 3,  label: "Tanker",                         cls: "A",    ssid: 8, overlay: "\\", symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 4,  label: "Passenger ship / ferry",         cls: "A",    ssid: 8, overlay: "X",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 5,  label: "Fishing vessel",                 cls: "A",    ssid: 8, overlay: "F",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 6,  label: "Tug",                            cls: "A",    ssid: 8, overlay: "T",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 7,  label: "Pilot vessel",                   cls: "A",    ssid: 8, overlay: "P",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 8,  label: "High-speed craft",               cls: "A",    ssid: 8, overlay: "H",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 9,  label: "Law enforcement",                cls: "A",    ssid: 8, overlay: "L",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 10, label: "Search and rescue",              cls: "A",    ssid: 8, overlay: "S",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 11, label: "Emergency / medical transport",  cls: "A",    ssid: 8, overlay: "E",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 12, label: "Military",                       cls: "A",    ssid: 8, overlay: "M",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 13, label: "Diving vessel",                  cls: "A",    ssid: 8, overlay: "D",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 14, label: "Sailing ship (large)",           cls: "A",    ssid: 8, overlay: "Y",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 15, label: "Wing-in-ground / hovercraft",    cls: "A",    ssid: 8, overlay: "W",  symbol: "s", group: "Commercial (AIS Class A)" },
    { id: 16, label: "Other ship",                     cls: "A",    ssid: 8, overlay: "\\", symbol: "s", group: "Commercial (AIS Class A)" }
];

// Distintivo maritimo del MMSI: abre la ficha del barco en MarineTraffic (la comprobacion por API la hacen la app y el plotter,
// que mandan "mcok"; el equipo no hace TLS). El MARS de la UIT se confirma a mano con la casilla de abajo.
function mtOpen(index) {
    const e = document.getElementById("beacons." + index + ".aisMmsi");
    const mmsi = e ? e.value.replace(/[^0-9]/g, "") : "";
    // ficha publica (como plotter::mtcheck::webUrl); sus condiciones prohiben leerla de forma automatica: se mira y se confirma
    const url = mmsi ? "https://www.marinetraffic.com/es/ais/details/ships/mmsi:" + mmsi : "https://www.marinetraffic.com/";
    window.open(url, "_blank", "noopener");
}

// APRS LoRa+ MAPRS transponder (/api/info "maprs"): solo los dos tipos de clase B del perfil (B "CS" y B "SO")
let AIS_CLASS_B_ONLY = false;
// APRS LoRa+ MAPRS: WebUI propia de un transpondedor (Manuel, 2026-11-15): «My vessel», «Transmission» fija (solo la
// potencia), GPS, conexiones, pantalla y administracion. Lo demas se oculta (sus valores se siguen enviando sin cambios).
function maprsAisLoraIndex() {
    const l = (currentSettings && currentSettings.lora) || [];
    return l.findIndex(x => x.ais);
}
function maprsPowerChanged(v) {
    const e = document.getElementById("lora." + maprsAisLoraIndex() + ".power");
    if (e) e.value = v;
}
function maprsUi() {
    const sub = document.getElementById("brandSub");
    if (sub) sub.firstChild.textContent = "MAPRS ";
    document.title = "APRS LoRa+ MAPRS";
    const label = (id, text) => { const l = document.querySelector('.side-link[data-target="' + id + '"] .label'); if (l) l.textContent = text; };
    const hide = el => { if (el) el.classList.add("d-none"); };
    label("sec-beaconing", "My vessel");
    label("sec-lora", "MAPRS radio");
    label("sec-hardware", "Display");
    ["sec-station", "sec-telemetry"].forEach(id => {
        hide(document.querySelector('.side-link[data-target="' + id + '"]'));
        hide(document.getElementById(id));
    });
    const bsec = document.getElementById("sec-beaconing");
    if (bsec) bsec.querySelectorAll(":scope > .row").forEach((r, i) => { if (i > 0) hide(r); });    // «Beaconing» (ruta y tiempos)
    const lsec = document.getElementById("sec-lora");
    if (lsec) lsec.querySelectorAll(":scope > .row").forEach(r => { if (r.id !== "grp-maprs-tx") hide(r); });
    const hsec = document.getElementById("sec-hardware");
    if (hsec) hsec.querySelectorAll(":scope > .row").forEach(r => {
        const h = r.querySelector("h5");
        if (!h || h.textContent.trim() !== "Display") hide(r);
    });
    document.querySelectorAll('[id$=".profileLabel"]').forEach(e => hide(e.closest(".form-floating")));
    ["display.theme", "display.splash", "display.rgbLed", "display.alertBuzz"].forEach(id => {      // OLED monocromo, sin LED RGB ni zumbador
        const e = document.getElementById(id); if (e) hide(e.closest(".col-6"));
    });
    const cad = document.getElementById("cadActive");
    if (cad) cad.checked = true;
    const i = maprsAisLoraIndex();
    const lt = i >= 0 ? currentSettings.lora[i] : null;
    if (lt) {
        document.getElementById("maprsTxFreq").textContent = (lt.frequency / 1e6).toFixed(3) + " MHz";
        document.getElementById("maprsTxPower").value = lt.power;
    }
    const b = (currentSettings && currentSettings.beacons || []).find(x => x.aisProfile);
    const v = b && AIS_VESSELS.find(x => x.id == b.aisVesselType);
    document.getElementById("maprsTxRate").textContent = v && v.cls === "B-SO"
        ? 'SmartBeacon AIS class B "SO" (motor yacht)' : 'SmartBeacon AIS class B "CS" (sailing yacht)';
    const active = document.querySelector(".side-link.active");
    if (active && active.classList.contains("d-none")) document.querySelector('.side-link[data-target="sec-beaconing"]').click();
}

function aisClassBOnly() {
    AIS_CLASS_B_ONLY = true;
    document.querySelectorAll(".beacons.beacon-plain").forEach(e => e.classList.add("d-none"));   // los perfiles 1-3 no se usan
    document.querySelectorAll(".beacon-num").forEach(e => e.classList.add("d-none"));
    document.querySelectorAll(".maprs-only").forEach(e => e.classList.remove("d-none"));
    const h = document.querySelector("#sec-beaconing h5");
    if (h && h.lastChild) h.lastChild.textContent = " My vessel";
    const hs = h && h.parentElement.querySelector("small");
    if (hs) hs.textContent = "Identity sent in the AIS beacons. The APRS LoRa+ plotter (Settings > Vessel) sets the same data when it links.";
    document.querySelectorAll('select[id$=".aisVesselType"]').forEach(sel => {
        sel.querySelectorAll("option").forEach(o => {
            const v = AIS_VESSELS.find(x => x.id == o.value);
            if (v && v.cls === "A") o.remove();
        });
        sel.querySelectorAll("optgroup").forEach(g => { if (!g.children.length) g.remove(); });
        if (!sel.value) sel.value = "0";
        const m = sel.id.match(/^beacons\.(\d+)\./);
        if (m) aisVesselChanged(Number(m[1]));
    });
    if (currentSettings) maprsUi();
}

function aisVesselInfoText(vesselId) {
    const v = AIS_VESSELS.find(x => x.id == vesselId) || AIS_VESSELS[0];
    const clsText = v.cls === "A" ? "Class A" : (v.cls === "B-SO" ? 'Class B "SO"' : 'Class B "CS"');
    const symbolText = v.overlay === "/" ? "/" + v.symbol : (v.overlay === "\\" ? "\\" + v.symbol : "\\" + v.symbol + " (overlay " + v.overlay + ")");
    return `AIS ${clsText} &middot; SSID -${v.ssid} &middot; APRS symbol ${symbolText} &middot; SmartBeacon AIS ${clsText}<span class="lora-only"> &middot; LoRa profile: AIS (SF9, CR 4/5)</span>`;
}

function aisVesselChanged(index) {
    const select = document.getElementById(`beacons.${index}.aisVesselType`);
    const v = AIS_VESSELS.find(x => x.id == select.value) || AIS_VESSELS[0];
    document.getElementById(`beacons.${index}.ssidLabel`).textContent = "-" + v.ssid;
    document.getElementById(`beacons.${index}.aisInfo`).innerHTML = aisVesselInfoText(select.value);
    const len = document.getElementById(`beacons.${index}.aisLength`);
    if (len) {
        const b = v.cls !== "A";
        len.min = b ? 6 : 0;
        len.max = b ? 24 : 999;
        const n = Number(len.value) || 0;
        if (n > 0) len.value = Math.min(Math.max(n, len.min), len.max);
    }
}

function renderAisBeacon(beacons, index) {
    const baseCall = String(beacons.callsign || "").replace(/-.*$/, "");
    const v = AIS_VESSELS.find(x => x.id == beacons.aisVesselType) || AIS_VESSELS[0];
    let options = "";
    let group = "";
    AIS_VESSELS.forEach(item => {
        if (AIS_CLASS_B_ONLY && item.cls === "A") return;
        if (item.group !== group) {
            if (group !== "") options += "</optgroup>";
            options += `<optgroup label="${item.group}">`;
            group = item.group;
        }
        options += `<option value="${item.id}" ${item.id == v.id ? "selected" : ""}>${item.label}</option>`;
    });
    options += "</optgroup>";
    return `
            <div class="d-flex align-items-start pt-3 beacon-num" style="flex: 0 0 50px; width: 50px;">
                <strong>${index + 1})</strong>
            </div>
            <div class="col">
                <div class="row g-2 mb-2">
                    <div class="col-12"><span class="badge text-bg-primary">AIS nautical profile</span>
                        <small class="text-muted ms-1">Callsign, SSID, symbol, SmartBeacon<span class="lora-only"> and LoRa profile</span> follow the vessel type.</small></div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="col-12 col-md-6">
                        <div class="input-group input-group-sm">
                            <div class="form-floating">
                                <input type="text" class="form-control form-control-sm"
                                    name="beacons.${index}.callsign" id="beacons.${index}.callsign"
                                    required maxlength="6" pattern="[A-Za-z0-9]{3,6}"
                                    value="${baseCall}"
                                    oninput="this.value = this.value.toUpperCase().replace(/[^A-Z0-9]/g, '');">
                                <label for="beacons.${index}.callsign">Callsign (amateur radio)</label>
                            </div>
                            <span class="input-group-text" id="beacons.${index}.ssidLabel">-${v.ssid}</span>
                        </div>
                    </div>
                    <div class="col-12 col-md-6">
                        <label for="beacons.${index}.aisVesselType" class="form-label"><small>Vessel type</small></label>
                        <select name="beacons.${index}.aisVesselType" id="beacons.${index}.aisVesselType" class="form-control" onchange="aisVesselChanged(${index})">${options}</select>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="form-floating col-12 col-md-6">
                        <input type="text" class="form-control form-control-sm" maxlength="20"
                            name="beacons.${index}.aisName" id="beacons.${index}.aisName"
                            value="${beacons.aisName || ""}"
                            oninput="this.value = this.value.toUpperCase().replace(/[^A-Z0-9 .\\/&'()+#-]/g, '');">
                        <label for="beacons.${index}.aisName">Vessel name (max. 20)</label>
                    </div>
                    <div class="form-floating col-12 col-md-6">
                        <input type="text" inputmode="numeric" class="form-control form-control-sm" maxlength="9" pattern="(|[2-7][0-9]{8})"
                            name="beacons.${index}.aisMmsi" id="beacons.${index}.aisMmsi"
                            value="${beacons.aisMmsi ? beacons.aisMmsi : ""}"
                            oninput="this.value = this.value.replace(/[^0-9]/g, '');">
                        <label for="beacons.${index}.aisMmsi">MMSI (9 digits; empty = not sent)</label>
                    </div>
                </div>
                <div class="row g-2 mb-2 align-items-center">
                    <div class="form-floating col-12 col-md-6">
                        <input type="text" class="form-control form-control-sm" maxlength="7"
                            name="beacons.${index}.aisCall" id="beacons.${index}.aisCall"
                            value="${beacons.aisCall || ""}"
                            oninput="this.value = this.value.toUpperCase().replace(/[^A-Z0-9]/g, '');">
                        <label for="beacons.${index}.aisCall">Maritime call sign (max. 7)</label>
                    </div>
                    <div class="col-12 col-md-6"><small class="text-muted">Call sign of the ship station licence that goes with the MMSI; AIS sends it in the static data once it is verified. Empty = the APRS callsign.</small></div>
                </div>
                <div class="row g-2 mb-2 align-items-center">
                    <div class="col-12 d-flex gap-2 flex-wrap">
                        <button type="button" class="btn btn-sm btn-outline-primary" onclick="mtOpen(${index})">Look up in MarineTraffic</button>
                        <a class="btn btn-sm btn-outline-secondary" href="https://www.itu.int/mmsapp/ShipStation/list" target="_blank" rel="noopener">Open ITU MARS</a>
                        <small class="text-muted align-self-center">Check the call sign registered for your MMSI on its page, then tick the box below, or verify it from the app / plotter.</small>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="col-12 col-md-6">
                        <div class="form-check form-switch">
                            <input type="checkbox" class="form-check-input" name="beacons.${index}.aisCallMt" id="beacons.${index}.aisCallMt" value="1" ${beacons.aisCallOk == 1 ? 'checked' : ''}
                                onchange="if (this.checked) document.getElementById('beacons.${index}.aisCallMars').checked = false;">
                            <label class="form-check-label" for="beacons.${index}.aisCallMt">Confirmed in MarineTraffic (MMSI and call sign match)</label>
                        </div>
                        <div class="form-check form-switch">
                            <input type="checkbox" class="form-check-input" name="beacons.${index}.aisCallMars" id="beacons.${index}.aisCallMars" value="1" ${beacons.aisCallOk == 2 ? 'checked' : ''}
                                onchange="if (this.checked) document.getElementById('beacons.${index}.aisCallMt').checked = false;">
                            <label class="form-check-label" for="beacons.${index}.aisCallMars">Confirmed in the ITU MARS (MMSI and call sign match)</label>
                        </div>
                        <div class="form-check form-switch">
                            <input type="checkbox" class="form-check-input" name="beacons.${index}.aisCallUnverified" id="beacons.${index}.aisCallUnverified" value="1" ${beacons.aisCallUnverified ? 'checked' : ''}>
                            <label class="form-check-label" for="beacons.${index}.aisCallUnverified">Send it even if not verified (with a warning)</label>
                        </div>
                    </div>
                    <div class="col-12 col-md-6"><small id="mtStatus" class="text-muted">${beacons.aisCallOk == 1 ? "Verified in MarineTraffic" : (beacons.aisCallOk == 2 ? "Confirmed in the ITU MARS" : "Not verified: confirm it in MarineTraffic or the ITU MARS")}</small></div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="form-floating col-4">
                        <input type="number" class="form-control form-control-sm" min="${v.cls !== "A" ? 6 : 0}" max="${v.cls !== "A" ? 24 : 999}" step="1"
                            name="beacons.${index}.aisLength" id="beacons.${index}.aisLength" value="${beacons.aisLength || 0}">
                        <label for="beacons.${index}.aisLength">Length (m) - Class B: 6-24</label>
                    </div>
                    <div class="form-floating col-4">
                        <input type="number" class="form-control form-control-sm" min="0" max="126" step="1"
                            name="beacons.${index}.aisBeam" id="beacons.${index}.aisBeam" value="${beacons.aisBeam || 0}">
                        <label for="beacons.${index}.aisBeam">Beam (m)</label>
                    </div>
                    <div class="form-floating col-4">
                        <input type="number" class="form-control form-control-sm" min="0" max="25.5" step="0.1"
                            name="beacons.${index}.aisDraft" id="beacons.${index}.aisDraft" value="${Number(beacons.aisDraft || 0).toFixed(1)}">
                        <label for="beacons.${index}.aisDraft">Draft (m)</label>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="col-12"><small class="text-muted" id="beacons.${index}.aisInfo">${aisVesselInfoText(v.id)}</small></div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="form-floating col-12">
                        <input type="text" class="form-control form-control-sm"
                            name="beacons.${index}.comment" id="beacons.${index}.comment" value="${beacons.comment}">
                        <label for="beacons.${index}.comment">Comment</label>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="col-12 col-sm-6">
                        <div class="form-check form-switch">
                            <input class="form-check-input" type="checkbox"
                                name="beacons.${index}.gpsEcoMode" id="beacons.${index}.gpsEcoMode" value="1" ${beacons.gpsEcoMode ? 'checked' : ''}>
                            <label class="form-check-label" for="beacons.${index}.gpsEcoMode">GPS Eco Mode</label>
                        </div>
                    </div>
                </div>
                <div class="row g-2">
                    <div class="form-floating col-12 col-sm-6">
                        <input type="text" class="form-control form-control-sm"
                            name="beacons.${index}.status" id="beacons.${index}.status" value="${beacons.status}">
                        <label for="beacons.${index}.status">Status</label>
                    </div>
                    <div class="form-floating col-12 col-sm-6">
                        <input type="text" class="form-control form-control-sm"
                            name="beacons.${index}.profileLabel" id="beacons.${index}.profileLabel" value="${beacons.profileLabel}">
                        <label for="beacons.${index}.profileLabel">Profile Label</label>
                    </div>
                </div>
            </div>
    `;
}

function loadSettings(settings) {
    currentSettings = settings;
    
    // BEACONS
    const beaconContainer = document.getElementById("beacon-settings");
    beaconContainer.innerHTML = ""; // Clear previous content

    settings.beacons.forEach((beacons, index) => {
        const beaconElement = document.createElement("div");
        beaconElement.classList.add("row", "g-0", "beacons", "border-bottom", "py-2");
        if (!beacons.aisProfile) beaconElement.classList.add("beacon-plain");   // MAPRS: oculto (solo el perfil nautico AIS)
        if (!beacons.aisProfile && AIS_CLASS_B_ONLY) beaconElement.classList.add("d-none");
        if (beacons.aisProfile && AIS_CLASS_B_ONLY) setTimeout(aisClassBOnly, 0);

        if (beacons.aisProfile) {
            beaconElement.innerHTML = renderAisBeacon(beacons, index);
            beaconContainer.appendChild(beaconElement);
            return;
        }

        beaconElement.innerHTML = `
            <div class="d-flex align-items-start pt-3" style="flex: 0 0 50px; width: 50px;">
                <strong>${index + 1})</strong>
            </div>
            <div class="col">
                <div class="row g-2 mb-2">
                    <div class="form-floating col-12 col-md-6">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.callsign" 
                            id="beacons.${index}.callsign" 
                            required
                            value="${beacons.callsign}"
                            oninput="this.value = this.value.toUpperCase();">
                        <label for="beacons.${index}.callsign">Callsign</label>
                    </div>
                    <div class="form-floating col-4 col-md-2">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.symbol" 
                            id="beacons.${index}.symbol" 
                            value="${beacons.symbol}">
                        <label for="beacons.${index}.symbol">Symbol</label>
                    </div>
                    <div class="form-floating col-4 col-md-2">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.overlay" 
                            id="beacons.${index}.overlay" 
                            value="${beacons.overlay}">
                        <label for="beacons.${index}.overlay">Overlay</label>
                    </div>
                    <div class="form-floating col-4 col-md-2">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.micE" 
                            id="beacons.${index}.micE" 
                            value="${beacons.micE}">
                        <label for="beacons.${index}.micE">Mic-E</label>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="form-floating col-12">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.comment" 
                            id="beacons.${index}.comment" 
                            value="${beacons.comment}">
                        <label for="beacons.${index}.comment">Comment</label>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="col-12 col-sm-6">
                        <div class="form-check form-switch">
                            <input 
                                class="form-check-input" 
                                type="checkbox" 
                                name="beacons.${index}.smartBeaconActive" 
                                id="beacons.${index}.smartBeaconActive" 
                                value="1" 
                                ${beacons.smartBeaconActive ? 'checked' : ''}>
                            <label class="form-check-label" for="beacons.${index}.smartBeaconActive">
                                Smart Beacon Active
                            </label>
                        </div>
                    </div>
                    <div class="col-12 col-sm-6">
                        <div class="form-check form-switch">
                            <input 
                                class="form-check-input" 
                                type="checkbox" 
                                name="beacons.${index}.gpsEcoMode" 
                                id="beacons.${index}.gpsEcoMode"
                                value="1"
                                ${beacons.gpsEcoMode ? 'checked' : ''}>
                            <label class="form-check-label" for="beacons.${index}.gpsEcoMode">
                                GPS Eco Mode
                            </label>
                        </div>
                    </div>
                </div>
                <div class="row g-2 mb-2">
                    <div class="col-12 col-md-6">
                        <label for="beacons.${index}.smartBeaconSetting" class="form-label"><small>Smart Beacon Setting</small></label>
                        <select name="beacons.${index}.smartBeaconSetting" id="beacons.${index}.smartBeaconSetting" class="form-control">
                            <optgroup label="SmartBeacon presets">
                                <option value="0" ${beacons.smartBeaconSetting == 0 ? 'selected' : ''}>Human/Runner (Slow Speed)</option>
                                <option value="1" ${beacons.smartBeaconSetting == 1 ? 'selected' : ''}>Bicycle (Mid Speed)</option>
                                <option value="2" ${beacons.smartBeaconSetting == 2 ? 'selected' : ''}>Car/Motorcycle (Fast Speed)</option>
                                <option value="3" ${beacons.smartBeaconSetting == 3 ? 'selected' : ''}>AIS Class A (ITU-R M.1371-6)</option>
                                <option value="4" ${beacons.smartBeaconSetting == 4 ? 'selected' : ''}>AIS Class B "SO" (ITU-R M.1371-6)</option>
                                <option value="5" ${beacons.smartBeaconSetting == 5 ? 'selected' : ''}>AIS Class B "CS" (ITU-R M.1371-6)</option>
                                <option value="6" ${beacons.smartBeaconSetting == 6 ? 'selected' : ''}>APRS standard (road: 30 min slow, 90 s at 100 km/h, 30° turns)</option>
                            </optgroup>
                        </select>
                    </div>
                </div>
                <div class="row g-2">
                    <div class="form-floating col-12 col-sm-6">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.status" 
                            id="beacons.${index}.status" 
                            value="${beacons.status}">
                        <label for="beacons.${index}.status">Status</label>
                    </div>
                    <div class="form-floating col-12 col-sm-6">
                        <input 
                            type="text" 
                            class="form-control form-control-sm" 
                            name="beacons.${index}.profileLabel" 
                            id="beacons.${index}.profileLabel" 
                            value="${beacons.profileLabel}">
                        <label for="beacons.${index}.profileLabel">Profile Label</label>
                    </div>
                </div>
            </div>
        `;
        beaconContainer.appendChild(beaconElement);
    });

    // ADITIONAL STATION CONFIG
    document.getElementById("simplifiedTrackerMode").checked            = settings.other.simplifiedTrackerMode;
    document.getElementById("sendCommentAfterXBeacons").value           = settings.other.sendCommentAfterXBeacons;
    document.getElementById("path").value                               = settings.other.path;
    document.getElementById("nonSmartBeaconRate").value                 = settings.other.nonSmartBeaconRate;
    document.getElementById("rememberStationTime").value                = settings.other.rememberStationTime;
    document.getElementById("standingUpdateTime").value                 = settings.other.standingUpdateTime;
    document.getElementById("minBeaconIntervalSec").value               = settings.other.minBeaconIntervalSec ?? 30;
    document.getElementById("phgMode").value                            = settings.other.phgMode ?? 0;
    document.getElementById("phgPowerW").value                          = settings.other.phgPowerW ?? 0;
    document.getElementById("phgHeightFt").value                        = settings.other.phgHeightFt ?? 0;
    document.getElementById("phgGainDbi").value                         = settings.other.phgGainDbi ?? 0;
    document.getElementById("phgDir").value                             = settings.other.phgDir ?? 0;
    document.getElementById("dfsStrength").value                        = settings.other.dfsStrength ?? 0;
    document.getElementById("sendAltitude").checked                     = settings.other.sendAltitude ;
    document.getElementById("disableGPS").checked                       = settings.other.disableGPS;
    {
        const cw = settings.cw || { wpm: 15, messages: [] };
        document.getElementById("cw.wpm").value = cw.wpm || 15;
        document.getElementById("cw.trainerLevel").value = cw.trainerLevel ?? 4;
        document.getElementById("cw.trainerGapWpm").value = cw.trainerGapWpm ?? 10;
        document.getElementById("cw.squelchDbm").value = cw.squelchDbm ?? 0;
        document.getElementById("cw.beaconMin").value = cw.beaconMin ?? 0;
        document.getElementById("cw.beaconDashes").value = String(cw.beaconDashes ?? 0);
        const cwProfiles = document.getElementById("cw-profiles");
        const baseLora = (settings.lora && settings.lora[0]) || { frequency: 433775000, power: 17 };
        const cwDefs = [
            { key: "beacon", title: "1) CW Beacon profile", note: "Used by the autonomous CW beacon." },
            { key: "key",    title: "2) Telegraphy profile", note: "Used by the key / paddles, the fixed messages and the CW trainer." }
        ];
        cwProfiles.innerHTML = "";
        cwDefs.forEach(d => {
            const o = {
                kind: d.key === "beacon" ? "cwb" : "cw", regionName: "cw." + d.key + "Region", freqName: "cw." + d.key + "Freq", powerName: "cw." + d.key + "Power",
                region: cw[d.key + "Region"] || 1, freq: cw[d.key + "Freq"] || 432050000, power: cw[d.key + "Power"] || baseLora.power
            };
            const row = document.createElement("div");
            row.className = "row border-bottom py-2";
            row.innerHTML = `<div class="col-12 px-1 mb-1"><strong>${d.title}</strong> <small class="text-muted">${d.note}</small></div>` + iaruProfileHtml(o);
            cwProfiles.appendChild(row);
            iaruProfileWire(row, o);
        });
        document.getElementById("cw.beaconText").value = cw.beaconText ?? "DE {CALL}/B {LOC} V{VBAT}";
        const wspr = settings.wspr || {};
        const ft = settings.ft || {};
        document.getElementById("ft.ft8Region").value = String(ft.ft8Region ?? 1);
        document.getElementById("ft.ft4Region").value = String(ft.ft4Region ?? 1);
        document.getElementById("ft.ft8FreqMHz").value = ((ft.ft8FreqHz ?? 432174000) / 1e6).toFixed(6).replace(/0+$/, "").replace(/\.$/, "");
        document.getElementById("ft.ft4FreqMHz").value = (ft.ft4FreqHz > 0) ? (ft.ft4FreqHz / 1e6).toFixed(6).replace(/0+$/, "").replace(/\.$/, "") : "";
        document.getElementById("ft.fstRegion").value = String(ft.fstRegion ?? 1);
        document.getElementById("ft.fstFreqMHz").value = (ft.fstFreqHz > 0) ? (ft.fstFreqHz / 1e6).toFixed(6).replace(/0+$/, "").replace(/\.$/, "") : "";
        document.getElementById("ft.fstSeconds").value = String(ft.fstSeconds ?? 120);
        document.getElementById("ft.fstEvery").value = ft.fstEvery ?? 4;
        document.getElementById("ft.powerDbm").value = ft.powerDbm ?? 17;
        document.getElementById("ft.everyCycles").value = ft.everyCycles ?? 4;
        document.getElementById("ft.corrHz").value = ft.corrHz ?? 0;
        document.getElementById("ft.locator").value = ft.locator ?? "";
        document.getElementById("ft.text").value = ft.text ?? "";
        document.getElementById("ft.screenOff").checked = ft.screenOff ?? true;
        ftWire();
        const lr = settings.lrfhss || {};
        document.getElementById("lrfhss.enabled").checked = lr.enabled ?? false;
        document.getElementById("lrfhss.freqHz").value = lr.freqHz ?? 434000000;
        document.getElementById("lrfhss.bwIdx").value = String(lr.bwIdx ?? 0);
        document.getElementById("lrfhss.crIdx").value = String(lr.crIdx ?? 3);
        document.getElementById("lrfhss.narrowGrid").checked = lr.narrowGrid ?? true;
        document.getElementById("lrfhss.powerDbm").value = lr.powerDbm ?? 10;
        document.getElementById("lrfhss.intervalMin").value = String(lr.intervalMin ?? 10);
        document.getElementById("lrfhss.locator").value = lr.locator ?? "";
        document.getElementById("lrfhss.locatorLen").value = String(lr.locatorLen ?? 6);
        document.getElementById("lrfhss.hdrCount").value = String(lr.hdrCount ?? 3);
        document.getElementById("lrfhss.hopSeq").value = lr.hopSeq ?? -1;
        document.getElementById("lrfhss.powerSteps").value = String(lr.powerSteps ?? 1);
        lrfhssWire();
        const ssdv = settings.ssdv;                                    // SSDV / RTTY: no existen en placas de hasta 4 MB (modos minimos)
        if (ssdv) {
            document.getElementById("ssdv.enabled").checked = ssdv.enabled ?? false;
            document.getElementById("ssdv.source").value = String(ssdv.source ?? 0);
            document.getElementById("ssdv.useLora").value = (ssdv.useLora ?? true) ? "1" : "0";
            document.getElementById("ssdv.freqMHz").value = ((ssdv.freqHz ?? 434000000) / 1e6).toFixed(6).replace(/0+$/, "").replace(/\.$/, "");
            document.getElementById("ssdv.bwIdx").value = ssdv.bwIdx ?? -1;
            document.getElementById("ssdv.sf").value = ssdv.sf ?? 9;
            document.getElementById("ssdv.cr").value = ssdv.cr ?? 5;
            document.getElementById("ssdv.brHz").value = ssdv.brHz ?? 2000;
            document.getElementById("ssdv.devHz").value = ssdv.devHz ?? 2000;
            document.getElementById("ssdv.powerDbm").value = ssdv.powerDbm ?? 10;
            document.getElementById("ssdv.quality").value = ssdv.quality ?? 4;
            document.getElementById("ssdv.intervalMin").value = ssdv.intervalMin ?? 0;
            document.getElementById("ssdv.rxSave").checked = ssdv.rxSave ?? false;
            document.getElementById("ssdv.camResolution").value = ssdv.camResolution ?? 0;
            document.getElementById("ssdv.url").value = ssdv.url ?? "";
        } else { const e = document.getElementById("grp-ssdv"); if (e) e.classList.add("d-none"); }
        const rtty = settings.rtty;
        if (rtty) {
            document.getElementById("rtty.enabled").checked = rtty.enabled ?? false;
            document.getElementById("rtty.freqMHz").value = ((rtty.freqHz ?? 434250000) / 1e6).toFixed(6).replace(/0+$/, "").replace(/\.$/, "");
            document.getElementById("rtty.shiftHz").value = rtty.shiftHz ?? 450;
            document.getElementById("rtty.baud").value = rtty.baud ?? 50;
            document.getElementById("rtty.enc").value = String(rtty.enc ?? 0);
            document.getElementById("rtty.stopBits").value = String(rtty.stopBits ?? 2);
            document.getElementById("rtty.powerDbm").value = rtty.powerDbm ?? 10;
            document.getElementById("rtty.intervalMin").value = rtty.intervalMin ?? 0;
            document.getElementById("rtty.telemetry").checked = rtty.telemetry ?? false;
            document.getElementById("rtty.text").value = rtty.text ?? "";
        } else { const e = document.getElementById("grp-rtty"); if (e) e.classList.add("d-none"); }
        document.getElementById("wspr.freqHz").value = 432301500;      // fixed: not editable
        document.getElementById("wspr.corrHz").value = wspr.corrHz ?? 0;
        document.getElementById("wspr.useGlobalPpm").checked = wspr.useGlobalPpm ?? false;
        document.getElementById("radio.freqCorrPpm").value = ((settings.radioPpm1000 ?? 0) / 1000).toFixed(3);
        document.getElementById("freqcal.apply").onclick = () => {
            const f = parseFloat(document.getElementById("freqcal.freqMHz").value);
            const e = parseFloat(document.getElementById("freqcal.errHz").value);
            const cur = parseFloat(document.getElementById("radio.freqCorrPpm").value) || 0;
            if (!(f > 0) || isNaN(e)) return;
            const next = Math.max(-50, Math.min(50, cur - e / f));
            document.getElementById("radio.freqCorrPpm").value = next.toFixed(3);
            document.getElementById("freqcal.errHz").value = 0;
        };
        const rot = settings.rotor || {};
        {   // objetivos fijos del rotor: 8 filas
            const box = document.getElementById("rotor-targets"), sel = document.getElementById("rotor.targetIndex");
            const tg = rot.targets || [];
            box.innerHTML = ""; sel.innerHTML = "";
            for (let i = 0; i < 8; i++) {
                const t = tg[i] || {};
                const row = document.createElement("div");
                row.className = "row g-1 mb-1";
                row.innerHTML = '<div class="col-3"><input type="text" class="form-control form-control-sm" name="rotor.t' + i + '.n" maxlength="20" placeholder="Name ' + (i + 1) + '"></div>' +
                    '<div class="col-3"><input type="number" class="form-control form-control-sm" name="rotor.t' + i + '.lat" min="-90" max="90" step="0.00001" placeholder="Lat"></div>' +
                    '<div class="col-3"><input type="number" class="form-control form-control-sm" name="rotor.t' + i + '.lon" min="-180" max="180" step="0.00001" placeholder="Lon"></div>' +
                    '<div class="col-1"><input type="number" class="form-control form-control-sm" name="rotor.t' + i + '.alt" min="-500" max="9000" step="1" placeholder="Alt"></div>' +
                    '<div class="col-2"><input type="number" class="form-control form-control-sm" name="rotor.t' + i + '.f" min="0" step="0.0001" placeholder="MHz"></div>';
                box.appendChild(row);
                const q = n => row.querySelector('[name="rotor.t' + i + '.' + n + '"]');
                q("n").value = t.n || "";
                if (t.n) { q("lat").value = t.lat ?? ""; q("lon").value = t.lon ?? ""; q("alt").value = t.alt ?? 0; q("f").value = t.f ? (t.f / 1e6).toFixed(4) : ""; }
                const o = document.createElement("option"); o.value = String(i); o.textContent = String(i + 1); sel.appendChild(o);
            }
            sel.value = String(rot.targetIndex ?? 0);
            document.getElementById("rotor.source").value = String(rot.source ?? 0);
            document.getElementById("rotor.followFilter").value = rot.followFilter ?? "";
            document.getElementById("rotor.followMaxMin").value = rot.followMaxMin ?? 30;
            document.getElementById("rotor.predict").checked = rot.predict ?? true;
            document.getElementById("rotor.predictMaxS").value = rot.predictMaxS ?? 300;
            document.getElementById("rotor.mount").value = String(rot.mount ?? 0);
            document.getElementById("rotor.tilt").value = String(rot.tilt ?? 0);
        }
        document.getElementById("rotor.enabled").checked = rot.enabled ?? false;
        document.getElementById("rotor.transport").value = String(rot.transport ?? 0);
        document.getElementById("rotor.host").value = rot.host ?? "";
        document.getElementById("rotor.port").value = rot.port ?? 4533;
        document.getElementById("rotor.btName").value = rot.btName ?? "";
        document.getElementById("rotor.stepTenths").value = rot.stepTenths ?? 10;
        document.getElementById("rotor.preSec").value = rot.preSec ?? 60;
        document.getElementById("rotor.azOffset").value = rot.azOffset ?? 0;
        document.getElementById("rotor.elOffset").value = rot.elOffset ?? 0;
        document.getElementById("rotor.park").checked = rot.park ?? false;
        document.getElementById("rotor.parkAz").value = rot.parkAz ?? 0;
        document.getElementById("rotor.parkEl").value = rot.parkEl ?? 0;
        document.getElementById("rotor.bleEvents").checked = rot.bleEvents ?? true;
        document.getElementById("rotor.serverEnabled").checked = rot.serverEnabled ?? false;
        document.getElementById("rotor.serverPort").value = rot.serverPort ?? 4533;
        const sat = settings.sat || {};
        document.getElementById("sat.posSource").value = String(sat.posSource ?? 0);
        document.getElementById("sat.minEl").value = sat.minEl ?? 10;
        document.getElementById("sat.lat").value = sat.lat ?? 0;
        document.getElementById("sat.lon").value = sat.lon ?? 0;
        document.getElementById("sat.txEnabled").checked = sat.txEnabled ?? false;
        document.getElementById("sat.txMinEl").value = sat.txMinEl ?? 15;
        document.getElementById("sat.txPower").value = sat.txPower ?? 10;
        document.getElementById("sat.txMinIntervalS").value = sat.txMinIntervalS ?? 30;
        document.getElementById("sat.txText").value = sat.txText ?? "";
        document.getElementById("sat.aprsPath").value = sat.aprsPath ?? "ARISS";
        document.getElementById("sat.favorites").value = (sat.favorites ?? "").split(",").filter(x => x).join(", ");
        satGroupsSet(sat.groups ?? "");
        document.getElementById("sat.lnaPin").value = sat.lnaPin ?? -1;
        document.getElementById("sat.paPin").value = sat.paPin ?? -1;
        document.getElementById("sat.pttPin").value = sat.pttPin ?? -1;
        document.getElementById("sat.lnaRev").checked = sat.lnaRev ?? false;
        document.getElementById("sat.paRev").checked = sat.paRev ?? false;
        document.getElementById("sat.pttRev").checked = sat.pttRev ?? false;
        document.getElementById("sat.seqLeadMs").value = sat.seqLeadMs ?? 20;
        document.getElementById("sat.seqPreMs").value = sat.seqPreMs ?? 50;
        document.getElementById("sat.seqPostMs").value = sat.seqPostMs ?? 20;
        document.getElementById("sat.seqTailMs").value = sat.seqTailMs ?? 50;
        if (settings.sa868) {                       // LilyGO T-TWR: radio FM SA868
            const sa = settings.sa868;
            document.getElementById("sa868.rxMHz").value = ((sa.rxFreqHz ?? 144800000) / 1e6).toFixed(4);
            document.getElementById("sa868.txMHz").value = ((sa.txFreqHz ?? 144800000) / 1e6).toFixed(4);
            document.getElementById("sa868.wide").value = sa.wide === true ? "1" : "0";        // APRS: narrow by default
            document.getElementById("sa868.highPower").value = sa.highPower ? "1" : "0";
            // 0 = la sugerida para la banda del modulo (144,875 VHF / 433,475 UHF)
            document.getElementById("sa868.m17MHz").value = ((sa.m17FreqHz || ((sa.rxFreqHz ?? 144800000) >= 300000000 ? 433475000 : 144875000)) / 1e6).toFixed(4);
            ["volume", "squelch", "txLevel", "txLevel9600", "txLevelM17", "m17Can", "txDelayMs", "txTailMs"].forEach(k => { if (sa[k] !== undefined) document.getElementById("sa868." + k).value = sa[k]; });
            document.getElementById("sa868.revision").value = String(sa.revision ?? 0);
            document.getElementById("sa868.fec").value = String(sa.fec ?? 0);
            document.getElementById("sa868.iaruRegion").value = String(sa.iaruRegion ?? 1);
            sa868IaruWire();
            document.getElementById("sa868.filters").checked = sa.filters !== false;
            document.getElementById("sa868.speaker").checked = sa.speaker !== false;
            document.getElementById("sa868.dapnetHpfHz").value = sa.dapnetHpfHz ?? 320;
            document.getElementById("sa868.cwMcw").value = sa.cwMcw ? "1" : "0";
            document.getElementById("sa868.cwToneHz").value = sa.cwToneHz ?? 800;
            if (sa.dapnetFreqHz) document.getElementById("sa868.dapnetMHz").value = (sa.dapnetFreqHz / 1e6).toFixed(4);
        }
        {   // receptor AIS
            const ai = settings.ais || {};
            const g = id => document.getElementById(id);
            g("ais.module").checked = ai.module === true;
            g("ais.rxPin").value = ai.rxPin ?? -1;
            g("ais.baud").value = String(ai.baud ?? 38400);
            g("ais.channel").value = String(ai.channel ?? 0);
            g("ais.altSec").value = ai.altSec ?? 30;
            g("ais.cpaAlarm").checked = ai.cpaAlarm !== false;
            g("ais.cpaNm").value = ((ai.cpaTenthNm ?? 5) / 10).toFixed(1);
            g("ais.tcpaMin").value = ai.tcpaMin ?? 15;
            g("ais.guardNm").value = ((ai.guardTenthNm ?? 0) / 10).toFixed(1);
            g("ais.maxAgeMin").value = ai.maxAgeMin ?? 10;
            g("ais.distressAlarm").checked = ai.distressAlarm !== false;
            g("ais.forwardNmea").checked = ai.forwardNmea !== false;
            g("ais.hpfHz").value = ai.hpfHz ?? 320;
        }
        {   // radio comercial por I2C
            const bc = settings.bcast || {};
            const g = id => document.getElementById(id);
            g("bcast.enabled").checked = bc.enabled === true;
            g("bcast.resetPin").value = bc.resetPin ?? -1;
            g("bcast.band").value = String(bc.band ?? 0);
            g("bcast.volume").value = bc.volume ?? 8;
            g("bcast.deemph75").value = bc.deemph75 ? "1" : "0";
            g("bcast.fmWide").checked = bc.fmWide === true;
            g("bcast.mw10k").checked = bc.mw10k === true;
            g("bcast.mono").checked = bc.mono === true;
            const box = g("bcast-presets"), pr = bc.presets || [];
            box.innerHTML = "";
            for (let i = 0; i < 10; i++) {
                const k = pr[i] || 0;
                const d = document.createElement("div");
                d.className = "form-floating col-6 col-md-2 px-1 mb-2";
                d.innerHTML = '<input type="text" class="form-control form-control-sm" name="bcast.p' + i + '" id="bcast.p' + i + '" maxlength="8"><label for="bcast.p' + i + '">Preset ' + (i + 1) + '</label>';
                box.appendChild(d);
                g("bcast.p" + i).value = k <= 0 ? "" : (k >= 64000 ? (k / 1000).toFixed(2) : String(k));
            }
        }
        if (settings.fm) {                          // T-TWR: modo FM (voz)
            const fm = settings.fm, v = fm.vfo || {};
            const toneText = m => (m.tm === 3) ? String(m.d ?? 23).padStart(3, "0") + (m.inv ? "I" : "N") : ((m.t ?? 885) / 10).toFixed(1);
            const g = id => document.getElementById(id);
            g("fm.vfoMHz").value = ((v.rxHz || 145500000) / 1e6).toFixed(5);
            g("fm.vfoShift").value = String(v.shift ?? 0);
            g("fm.vfoOffsetMHz").value = ((v.offsetHz ?? 600000) / 1e6).toFixed(3);
            g("fm.vfoToneMode").value = String(v.toneMode ?? 0);
            g("fm.vfoTone").value = toneText({ tm: v.toneMode, t: v.tone, d: v.dcs, inv: v.dcsInv });
            g("fm.vfoWide").value = v.wide ? "1" : "0";
            g("fm.vfoHigh").value = v.high ? "1" : "0";
            ["stepIndex", "totSec", "nrLevel", "scanResume", "artsInterval", "artsDcs", "eaiMode", "eaiMinutes", "manDownMin", "cwWpm"].forEach(k => { if (fm[k] !== undefined) g("fm." + k).value = String(fm[k]); });
            g("fm.scanMemories").value = fm.scanMemories === false ? "0" : "1";
            g("fm.scanLoMHz").value = fm.scanLoHz ? (fm.scanLoHz / 1e6).toFixed(4) : "";
            g("fm.scanHiMHz").value = fm.scanHiHz ? (fm.scanHiHz / 1e6).toFixed(4) : "";
            g("fm.squelchAuto").checked = fm.squelchAuto !== false;
            g("fm.aprsBeacon").checked = fm.aprsBeacon !== false;
            g("fm.qsyInBeacon").checked = fm.qsyInBeacon !== false;
            g("fm.cwId").checked = fm.cwId !== false;
            const box = g("fm-mems"), mems = {};
            (fm.mem || []).forEach(m => { if (m && m.i !== undefined) mems[m.i] = m; });
            box.innerHTML = "";
            for (let i = 0; i < 32; i++) {
                const m = mems[i] || {};
                const r = document.createElement("div");
                const n = k => 'name="fm.m' + i + '.' + k + '"';
                r.className = "row g-1 mb-1";
                r.innerHTML = '<div class="col-2"><input type="text" class="form-control form-control-sm" ' + n("n") + ' maxlength="8" placeholder="M' + String(i + 1).padStart(2, "0") + '"></div>' +
                    '<div class="col-2"><input type="number" class="form-control form-control-sm" ' + n("f") + ' min="0" max="480" step="0.00625"></div>' +
                    '<div class="col-1"><select class="form-select form-select-sm px-1" ' + n("sh") + '><option value="0">S</option><option value="-1">&minus;</option><option value="1">+</option></select></div>' +
                    '<div class="col-2"><input type="number" class="form-control form-control-sm" ' + n("ofs") + ' min="0" max="99.9" step="0.005"></div>' +
                    '<div class="col-2"><select class="form-select form-select-sm" ' + n("tm") + '><option value="0">&mdash;</option><option value="1">TONE</option><option value="2">TSQL</option><option value="3">DCS</option><option value="4">1750</option></select></div>' +
                    '<div class="col-1"><input type="text" class="form-control form-control-sm px-1" ' + n("t") + ' maxlength="6"></div>' +
                    '<div class="col-2"><select class="form-select form-select-sm" ' + n("wh") + '><option value="0">N / Low</option><option value="1">W / Low</option><option value="2">N / High</option><option value="3">W / High</option></select></div>';
                box.appendChild(r);
                const q = k => r.querySelector('[name="fm.m' + i + '.' + k + '"]');
                if (m.rxHz) {
                    q("n").value = m.n || ""; q("f").value = (m.rxHz / 1e6).toFixed(5); q("sh").value = String(m.shift ?? 0);
                    q("ofs").value = ((m.offsetHz ?? 600000) / 1e6).toFixed(3); q("tm").value = String(m.toneMode ?? 0);
                    q("t").value = toneText({ tm: m.toneMode, t: m.tone, d: m.dcs, inv: m.dcsInv });
                    q("wh").value = String((m.wide ? 1 : 0) + (m.high ? 2 : 0));
                } else { q("ofs").value = "0.600"; q("t").value = "88.5"; }
            }
        }
        const dap = settings.dapnet || {};
        document.getElementById("dapnet.freqMHz").value = ((dap.freqHz ?? 439987500) / 1e6).toFixed(4);
        document.getElementById("dapnet.baud").value = String(dap.baud ?? 1200);
        document.getElementById("dapnet.devKHz").value = ((dap.devTenthsKHz ?? 45) / 10).toFixed(1);
        document.getElementById("dapnet.rxBwTenthsKHz").value = String(dap.rxBwTenthsKHz ?? 146);
        document.getElementById("dapnet.rics").value = dap.rics ?? "";
        document.getElementById("dapnet.charset").value = String(dap.charset ?? 1);
        document.getElementById("dapnet.monitorAll").checked = dap.monitorAll ?? false;
        document.getElementById("dapnet.timeSync").checked = dap.timeSync ?? false;
        document.getElementById("wspr.powerDbm").value = String(wspr.powerDbm ?? 10);
        document.getElementById("wspr.intervalMin").value = String(wspr.intervalMin ?? 10);
        document.getElementById("wspr.locator").value = wspr.locator ?? "";
        document.getElementById("wspr.callsign").value = wspr.callsign ?? "";
        document.getElementById("wspr.locator6").checked = wspr.locator6 ?? false;
        document.getElementById("wspr.dither").checked = wspr.dither ?? true;
        document.getElementById("wspr.screenOff").checked = wspr.screenOff ?? false;
        document.getElementById("wspr.driftTenths").value = wspr.driftTenths ?? 0;
        document.getElementById("wspr.perPower").checked = wspr.perPower ?? false;
        for (let i = 0; i < 7; i++) {
            document.getElementById("wspr.ppCorrHz" + i).value = (wspr.ppCorrHz && wspr.ppCorrHz[i] !== undefined) ? wspr.ppCorrHz[i] : (wspr.corrHz ?? 0);
            document.getElementById("wspr.ppDriftTenths" + i).value = (wspr.ppDriftTenths && wspr.ppDriftTenths[i] !== undefined) ? wspr.ppDriftTenths[i] : (wspr.driftTenths ?? 0);
        }
        document.getElementById("cw.keyMode").value = String(cw.keyMode ?? 0);
        document.getElementById("cw.keyPin").value = cw.keyPin ?? -1;
        document.getElementById("cw.dahPin").value = cw.dahPin ?? -1;
        document.getElementById("cw.keypadPin").value = cw.keypadPin ?? -1;
        for (let k = 0; k < 5; k++) document.getElementById("cw.keypadMv" + k).value = (cw.keypadMv && cw.keypadMv[k]) || 0;
        document.getElementById("cw.keyTx").checked = cw.keyTx ?? true;
        document.getElementById("cw.sidetone").checked = cw.sidetone ?? true;
        document.getElementById("cw.swapPaddles").checked = cw.swapPaddles ?? false;
        const box = document.getElementById("cw-messages");
        box.innerHTML = "";
        for (let i = 0; i < 5; i++) {
            const div = document.createElement("div");
            div.className = "form-floating px-1 mb-2";
            const input = document.createElement("input");
            input.type = "text"; input.maxLength = 60; input.className = "form-control form-control-sm";
            input.name = "cw.message." + i; input.id = "cw.message." + i;
            input.value = (cw.messages && cw.messages[i]) || "";
            const label = document.createElement("label");
            label.htmlFor = input.id; label.textContent = "CW message " + (i + 1);
            div.appendChild(input); div.appendChild(label);
            box.appendChild(div);
        }
    }
    document.getElementById("cadActive").checked                        = settings.other.cadActive;
    document.getElementById("cadWaitSec").value                         = settings.other.cadWaitSec ?? 10;
    document.getElementById("cadFskRssi").value                         = settings.other.cadFskRssi ?? -95;
    document.getElementById("email").value                              = settings.other.email;

    // DISPLAY
    document.getElementById("display.ecoMode").checked                  = settings.display.ecoMode;
    document.getElementById("display.turn180").checked                  = settings.display.turn180;
    document.getElementById("display.timeout").value                    = settings.display.timeout;
    document.getElementById("display.showSymbol").checked               = settings.display.showSymbol;
    document.getElementById("display.theme").value                      = settings.display.theme ?? 0;
    document.getElementById("display.splash").value                     = settings.display.splash ?? 1;
    document.getElementById("display.alertPopup").value                 = settings.display.alertPopup ?? 1;
    document.getElementById("display.alertBuzz").value                  = settings.display.alertBuzz ?? 3;
    document.getElementById("display.rgbLed").value                     = settings.display.rgbLed ?? 1;
    DisplayEcoModeCheckbox.checked  = settings.display.ecoMode;
    DisplayTimeout.disabled         = !DisplayEcoModeCheckbox.checked;

    // BLUETOOTH
    document.getElementById("bluetooth.active").checked                 = settings.bluetooth.active;
    document.getElementById("bluetooth.deviceName").value               = settings.bluetooth.deviceName;
    document.getElementById("bluetooth.useBLE").value                   = settings.bluetooth.useBLE ? "1" : "0";
    document.getElementById("bluetooth.useKISS").value                  = settings.bluetooth.sppNmea ? "2" : (settings.bluetooth.useKISS ? "1" : "0");
    document.getElementById("bluetooth.controlPin").value               = String(settings.bluetooth.controlPin === undefined ? 123456 : settings.bluetooth.controlPin).padStart(6, "0");
    BluetoothActiveCheckbox.checked = settings.bluetooth.active;
    BluetoothDeviceName.disabled    = !BluetoothActiveCheckbox.checked;
    BluetoothUseBle.disabled        = !BluetoothActiveCheckbox.checked;
    BluetoothUseKiss.disabled       = !BluetoothActiveCheckbox.checked;
    document.getElementById("bluetooth.controlPin").disabled = !BluetoothActiveCheckbox.checked;

    // LORA
    const loraContainer = document.getElementById("lora-settings");
    loraContainer.innerHTML = ""; // Clear previous content
    const fskContainer = document.getElementById("fsk-settings");
    fskContainer.innerHTML = "";

    settings.lora.forEach((lora, index) => {
        const loraElement = document.createElement("div");
        loraElement.classList.add("row", "lora", "border-bottom", "py-2");

        loraElement.innerHTML = `
            <div class="col-1 px-1 mb-2 d-flex align-items-center">
                <strong>${index + 1})</strong> <!-- Adding numbering here -->
            </div>
            ${lora.ais ? '<div class="col-12 px-1 mb-1"><span class="badge text-bg-primary">AIS nautical</span> <small class="text-muted">Used automatically by the AIS nautical beacon profile. SF 9 and CR 4/5 are fixed.</small></div>' : ''}
            ${lora.ais ? '' : `
            <div class="form-floating col-6 col-md-4 px-1 mb-2">
                <select class="form-select form-select-sm" name="lora.${index}.iaruRegion" id="lora.${index}.iaruRegion">
                    ${[1, 2, 3].map(r => `<option value="${r}" ${(lora.iaruRegion || 1) == r ? 'selected' : ''}>${IARU_REGIONS[r].name}</option>`).join('')}
                </select>
                <label for="lora.${index}.iaruRegion">IARU region</label>
            </div>
            <div class="form-floating col-12 col-md-4 px-1 mb-2">
                <select class="form-select form-select-sm" id="lora.${index}.preset"></select>
                <label for="lora.${index}.preset">IARU band plan channel</label>
            </div>
            <div class="col-12 px-1 mb-1"><small class="text-muted" id="lora.${index}.bandinfo"></small></div>
            `}
            <div class="form-floating col-6 col-md-3 px-1 mb-2">
                <input 
                    type="number" 
                    class="form-control form-control-sm" 
                    name="lora.${index}.frequency" 
                    id="lora.${index}.frequency" 
                    min="137000000"
                    max="1020000000"
                    required
                    value="${lora.frequency}">
                <label for="lora.${index}.frequency">Frequency</label>
            </div>
            <div class="form-floating col-4 col-md-2 px-1 mb-2">
                <input 
                    type="number" 
                    class="form-control form-control-sm" 
                    name="lora.${index}.spreadingFactor" 
                    id="lora.${index}.spreadingFactor" 
                    value="${lora.spreadingFactor}"
                    min="7"
                    max="12"
                    ${lora.ais ? 'readonly' : ''}
                    required>
                <label for="lora.${index}.spreadingFactor">SF</label>
            </div>
            <div class="form-floating col-4 col-md-2 px-1 mb-2">
                <input 
                    type="number" 
                    class="form-control form-control-sm" 
                    name="lora.${index}.codingRate4" 
                    id="lora.${index}.codingRate4" 
                    value="${lora.codingRate4}"
                    min="5"
                    max="8"
                    ${lora.ais ? 'readonly' : ''}
                    required>
                <label for="lora.${index}.codingRate4">CR4</label>
            </div>
            <div class="form-floating col-4 col-md-2 px-1 mb-2">
                <input 
                    type="number" 
                    class="form-control form-control-sm" 
                    name="lora.${index}.signalBandwidth" 
                    id="lora.${index}.signalBandwidth" 
                    value="${lora.signalBandwidth}"
                    min="62500"
                    max="500000"
                    required>
                <label for="lora.${index}.signalBandwidth">BW</label>
            </div>
            <div class="form-floating col-4 col-md-2 px-1 mb-2">
                <input
                    type="number"
                    class="form-control form-control-sm"
                    name="lora.${index}.power"
                    id="lora.${index}.power"
                    value="${lora.power}"
                    min="2"
                    max="22"
                    required>
                <label for="lora.${index}.power">Power (dBm)</label>
            </div>
        `;
        loraContainer.appendChild(loraElement);

        if (!lora.ais) {
            const fskElement = document.createElement("div");
            fskElement.classList.add("row", "fsk", "border-bottom", "py-2");
            fskElement.innerHTML = `
            <div class="col-1 px-1 mb-2 d-flex align-items-center">
                <strong>${index + 1})</strong>
            </div>
            ${iaruProfileHtml({ kind: "fsk", regionName: `lora.${index}.fskIaruRegion`, freqName: `lora.${index}.fskFrequency`, powerName: `lora.${index}.fskPower`, region: lora.fskIaruRegion || lora.iaruRegion || 1, freq: lora.fskFrequency || lora.frequency, power: lora.fskPower || lora.power })}
            <div class="form-floating col-4 col-md-3 px-1 mb-2">
                <input type="number" step="0.1" min="1.2" max="100" class="form-control form-control-sm" name="lora.${index}.fskBitRate" id="lora.${index}.fskBitRate" value="${lora.fskBitRate ?? 9.6}">
                <label for="lora.${index}.fskBitRate">FSK bit rate (kbps)</label>
            </div>
            <div class="form-floating col-4 col-md-3 px-1 mb-2">
                <input type="number" step="0.1" min="0.6" max="200" class="form-control form-control-sm" name="lora.${index}.fskFreqDev" id="lora.${index}.fskFreqDev" value="${lora.fskFreqDev ?? 3.0}">
                <label for="lora.${index}.fskFreqDev">FSK deviation (kHz)</label>
            </div>
            <div class="form-floating col-4 col-md-3 px-1 mb-2">
                <input type="number" step="0.1" min="4.8" max="500" class="form-control form-control-sm" name="lora.${index}.fskRxBandwidth" id="lora.${index}.fskRxBandwidth" value="${lora.fskRxBandwidth ?? 39.0}">
                <label for="lora.${index}.fskRxBandwidth">FSK Rx bandwidth (kHz)</label>
            </div>
            <div class="form-floating col-12 col-md-5 px-1 mb-2">
                <select class="form-select form-select-sm" name="lora.${index}.fskShaping" id="lora.${index}.fskShaping" title="Gaussian filter of the FSK transmitter. GFSK BT 0.5 is the G3RUH standard. For true GMSK use deviation = bit rate / 4 (2.4 kHz at 9.6 kbps).">
                    <option value="1">GFSK, BT 0.5 (G3RUH, default)</option>
                    <option value="2">GMSK, BT 0.3</option>
                    <option value="3">GFSK, BT 0.7</option>
                    <option value="4">GFSK, BT 1.0</option>
                    <option value="0">FSK (no filter)</option>
                </select>
                <label for="lora.${index}.fskShaping">Modulation / Gaussian filter (TX)</label>
            </div>
            <div class="form-floating col-12 col-md-5 px-1 mb-2">
                <select class="form-select form-select-sm" name="lora.${index}.fskFec" id="lora.${index}.fskFec" title="Error correction added to the transmitted packet. FX.25 is still plain AX.25 for stations that do not know it. The receiver always understands AX.25 and FX.25.">
                    <option value="0">AX.25 (no error correction)</option>
                    <option value="1">FX.25, 16 check bytes (corrects 8)</option>
                    <option value="2">FX.25, 32 check bytes (corrects 16)</option>
                    <option value="3">FX.25, 64 check bytes (corrects 32)</option>
                    <option value="4">IL2P (only IL2P stations hear it)</option>
                </select>
                <label for="lora.${index}.fskFec">Packet protocol (TX)</label>
            </div>
            <div class="col-12 col-md-7 px-1 mb-2 d-flex align-items-center"><small class="text-muted">FX.25 adds Reed-Solomon error correction and any AX.25 station can still read the packet; frames longer than about 120 bytes are sent as plain AX.25. IL2P is more compact but not compatible with AX.25: use it only with IL2P receivers (Dire Wolf 1.7 or later).</small></div>
            <div class="col-12 col-md-7 px-1 mb-2 d-flex align-items-center"><small class="text-muted">GMSK = minimum shift keying with a Gaussian filter: set the deviation to bit rate / 4 (2.4 kHz at 9.6 kbps). The receiver does not depend on this setting. SX127x radios have no BT 0.7 (BT 0.5 is used instead); LLCC68 boards have no FSK.</small></div>
            `;
            fskContainer.appendChild(fskElement);
            iaruProfileWire(fskElement, { kind: "fsk", regionName: `lora.${index}.fskIaruRegion`, freqName: `lora.${index}.fskFrequency`, powerName: `lora.${index}.fskPower` });
            fskElement.querySelector('[id="lora.' + index + '.fskShaping"]').value = String(lora.fskShaping ?? 1);
            fskElement.querySelector('[id="lora.' + index + '.fskFec"]').value = String(lora.fskFec ?? 0);
        }

        if (!lora.ais) {
            const $ = id => loraElement.querySelector('[id="lora.' + index + '.' + id + '"]');
            const regSel = $("iaruRegion"), preset = $("preset"), freq = $("frequency"), info = $("bandinfo");
            const refresh = () => {
                const region = parseInt(regSel.value, 10);
                const ok = iaruCheckFrequency(region, parseFloat(freq.value));
                info.className = ok ? "text-muted" : "text-danger fw-semibold";
                info.textContent = "Amateur allocation, " + IARU_REGIONS[region].name + ": " + iaruBandText(region)
                    + (ok ? "" : " — the frequency is OUTSIDE this region's amateur allocation") + ". National rules prevail.";
            };
            const fillPresets = () => {
                const region = parseInt(regSel.value, 10);
                const opts = ['<option value="">Custom</option>'].concat(IARU_CHANNELS[region].map(c => '<option value="' + Math.round(c[1] * 1e6) + '">' + c[0] + '</option>'));
                preset.innerHTML = opts.join("");
                const cur = String(Math.round(parseFloat(freq.value)));
                if ([...preset.options].some(o => o.value === cur)) preset.value = cur;
            };
            preset.addEventListener("change", () => { if (preset.value) { freq.value = preset.value; } refresh(); });
            regSel.addEventListener("change", () => { fillPresets(); refresh(); });
            freq.addEventListener("input", () => {
                const cur = String(Math.round(parseFloat(freq.value)));
                preset.value = [...preset.options].some(o => o.value === cur) ? cur : "";
                refresh();
            });
            fillPresets();
            refresh();
        }
    });

    // GPS receiver
    const gpsCfg = settings.gps || {};
    const gpsMask = gpsCfg.gnssMask ?? 35;
    GPS_GNSS_BITS.forEach(([id, bit]) => { document.getElementById(id).checked = (gpsMask & bit) !== 0; });
    document.getElementById("gps.assistNow").checked        = gpsCfg.assistNow ?? true;
    document.getElementById("gps.dynModel").value           = String(gpsCfg.dynModel ?? 0);
    document.getElementById("gps.rateMs").value             = String(gpsCfg.rateMs ?? 1000);
    document.getElementById("gps.nmeaLean").checked         = gpsCfg.nmeaLean ?? true;
    document.getElementById("gps.minElev").value            = gpsCfg.minElev ?? 5;
    document.getElementById("gps.staticHoldCms").value      = gpsCfg.staticHoldCms ?? 0;
    document.getElementById("gps.staticHoldDistM").value    = gpsCfg.staticHoldDistM ?? 0;
    document.getElementById("gps.posHold").checked          = gpsCfg.posHold ?? false;
    document.getElementById("gps.sbasDiffCorr").checked     = gpsCfg.sbasDiffCorr ?? true;
    document.getElementById("gps.sbasRanging").checked      = gpsCfg.sbasRanging ?? true;
    document.getElementById("gps.sbasIntegrity").checked    = gpsCfg.sbasIntegrity ?? false;
    document.getElementById("gps.ppsEnabled").checked       = gpsCfg.ppsEnabled ?? true;
    document.getElementById("gps.ppsFreqHz").value          = String(gpsCfg.ppsFreqHz ?? 1);
    document.getElementById("gps.ppsLenMs").value           = gpsCfg.ppsLenMs ?? 100;
    document.getElementById("gps.ppsRising").value          = (gpsCfg.ppsRising ?? true) ? "1" : "0";
    document.getElementById("gps.ppsCableDelayNs").value    = gpsCfg.ppsCableDelayNs ?? 50;
    document.getElementById("gps.ppsUserDelayNs").value     = gpsCfg.ppsUserDelayNs ?? 0;
    gpsCheckGnss();
    fetchGpsInfo();

    // BATTERY
    document.getElementById("battery.sendVoltage").checked              = settings.battery.sendVoltage;
    document.getElementById("battery.voltageAsTelemetry").checked       = settings.battery.voltageAsTelemetry;
    document.getElementById("battery.sendVoltageAlways").checked        = settings.battery.sendVoltageAlways;
    BatterySendVoltageCheckbox.checked  = settings.battery.sendVoltage;
    BatteryVoltageAsTelemetry.disabled  = !BatterySendVoltageCheckbox.checked;
    BatteryForceSendVoltage.disabled    = !BatterySendVoltageCheckbox.checked;

    document.getElementById("battery.monitorVoltage").checked           = settings.battery.monitorVoltage;
    document.getElementById("battery.sleepVoltage").value               = settings.battery.sleepVoltage.toFixed(1);
    document.getElementById("battery.saveBelow").value                  = settings.battery.saveBelow ?? 15;
    BatteryMonitorVoltageCheckbox.checked   = settings.battery.monitorVoltage;
    BatteryMonitorSleepVoltage.disabled     = !BatteryMonitorVoltageCheckbox.checked;

    // TELEMETRY (WX Sensor)
    {   // tiempo de internet (claves que usa este navegador)
        const nw = settings.netWx || {};
        document.getElementById("netWx.on").checked = !!nw.on;
        document.getElementById("netWx.owmKey").value = nw.owmKey || "";
        document.getElementById("netWx.iqairKey").value = nw.iqairKey || "";
        document.getElementById("netWx.minutes").value = nw.minutes || 15;
        netWxSchedule();
    }
    document.getElementById("telemetry.active").checked                  = settings.telemetry.active;
    document.getElementById("telemetry.sendTelemetry").checked           = settings.telemetry.sendTelemetry;
    document.getElementById("telemetry.temperatureCorrection").value     = settings.telemetry.temperatureCorrection.toFixed(1);
    TelemetryCheckbox.checked           = settings.telemetry.active;
    TelemetrySendCheckbox.disabled      = !TelemetryCheckbox.checked;
    TelemetryTempCorrection.disabled    = !TelemetryCheckbox.checked;

    // WINLINK
    document.getElementById("winlink.password").value                   = settings.winlink.password;

    // WiFi AP
    document.getElementById("wifiAP.password").value                    = settings.wifiAP.password;
    document.getElementById("wifiAP.webMode").value                     = String(settings.wifiAP.webMode ?? 0);   // acceso a la WebUI desde la red local

    // KISS OVER WIFI
    if (settings.kissNet) {
        document.getElementById("kissNet.enabled").checked              = settings.kissNet.enabled;
        document.getElementById("kissNet.tcpPort").value                = settings.kissNet.tcpPort;
        document.getElementById("kissNet.udpPort").value                = settings.kissNet.udpPort;
        document.getElementById("kissNet.allowed").value                = settings.kissNet.allowed;
        kissNetUpdate();
    }

    // NMEA OUTPUT (UART)
    if (settings.nmeaUart) {
        document.getElementById("nmeaUart.txPin").value                 = settings.nmeaUart.txPin;
        document.getElementById("nmeaUart.baud").value                  = settings.nmeaUart.baud;
    }

    // IARU REGION (AUTO)
    if (settings.iaruAuto) {
        document.getElementById("iaruAuto.mode").value          = String(settings.iaruAuto.mode ?? 0);
        document.getElementById("iaruAuto.confirm").checked     = settings.iaruAuto.confirm ?? true;
    }
    iaruAutoUpdate();

    // CAT OVER WIFI
    if (settings.cat) {
        document.getElementById("cat.enabled").checked                  = settings.cat.enabled;
        document.getElementById("cat.usb").checked                      = !!settings.cat.usb;
        document.getElementById("cat.port").value                       = settings.cat.port;
        document.getElementById("cat.tuneKHz").value                    = settings.cat.tuneKHz;
        document.getElementById("cat.allowed").value                    = settings.cat.allowed;
        document.getElementById("cat.pttBeacon").checked                = settings.cat.pttBeacon;
        catUpdate();
    }

    if (typeof boardPinRefresh === "function") boardPinRefresh();      // pin hints of the board

    // GROUP WATCH / REMOTE EMERGENCY
    if (settings.team) {
        document.getElementById("team.watchActive").checked             = settings.team.watchActive;
        document.getElementById("team.watchCalls").value                = settings.team.watchCalls;
        document.getElementById("team.timeoutMin").value                = settings.team.timeoutMin;
        document.getElementById("team.maxKm").value                     = settings.team.maxKm;
        document.getElementById("team.pollSec").value                   = settings.team.pollSec;
        document.getElementById("team.eaiActive").checked               = settings.team.eaiActive;
        document.getElementById("team.eaiCalls").value                  = settings.team.eaiCalls;
        document.getElementById("team.eaiCode").value                   = settings.team.eaiCode;
        document.getElementById("team.eaiMinutes").value                = settings.team.eaiMinutes;
    }

    // FIRMWARE UPDATE / HOME WIFI
    if (settings.fwUpdate) {
        document.getElementById("fwUpdate.enabled").checked             = settings.fwUpdate.enabled !== false;   // interruptor maestro del WiFi domestico (on por defecto)
        document.getElementById("fwUpdate.ssid").value                  = settings.fwUpdate.ssid;
        document.getElementById("fwUpdate.password").value              = settings.fwUpdate.password;
    }

    // NOTIFICATION
    document.getElementById("notification.ledTx").checked               = settings.notification.ledTx;
    document.getElementById("notification.ledTxPin").value              = settings.notification.ledTxPin;
    NotificationLedTxCheckbox.checked   = settings.notification.ledTx;
    NotificationLedTxPin.disabled       = !NotificationLedTxCheckbox.checked;

    document.getElementById("notification.ledMessage").checked          = settings.notification.ledMessage;
    document.getElementById("notification.ledMessagePin").value         = settings.notification.ledMessagePin;
    document.getElementById("notification.ledRxBeacon").checked         = !!settings.notification.ledRxBeacon;
    document.getElementById("notification.flashEmergency").checked      = !!settings.notification.flashEmergency;
    document.getElementById("notification.ledTxCw").checked             = !!settings.notification.ledTxCw;
    document.getElementById("notification.ledRxCw").checked             = !!settings.notification.ledRxCw;
    document.getElementById("notification.flashCw").checked             = !!settings.notification.flashCw;
    NotificationLedMessageCheckbox.checked  = settings.notification.ledMessage;
    ledMessagePinUpdate();
    
    document.getElementById("notification.buzzerActive").checked        = settings.notification.buzzerActive;
    document.getElementById("notification.buzzerPinTone").value         = settings.notification.buzzerPinTone;
    document.getElementById("notification.buzzerPinVcc").value          = settings.notification.buzzerPinVcc;
    document.getElementById("notification.bootUpBeep").checked          = settings.notification.bootUpBeep;
    document.getElementById("notification.txBeep").checked              = settings.notification.txBeep;
    document.getElementById("notification.messageRxBeep").checked       = settings.notification.messageRxBeep;
    document.getElementById("notification.stationBeep").checked         = settings.notification.stationBeep;
    document.getElementById("notification.lowBatteryBeep").checked      = settings.notification.lowBatteryBeep;
    document.getElementById("notification.shutDownBeep").checked        = settings.notification.shutDownBeep;
    document.getElementById("notification.bellRings").checked           = settings.notification.bellRings ?? true;
    NotificationBuzzerCheckbox.checked          = settings.notification.buzzerActive;
    NotificationBuzzerTonePin.disabled          = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerVccPin.disabled           = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerBootUpBeep.disabled       = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerTxBeep.disabled           = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerMessageBeep.disabled      = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerStationBeep.disabled      = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerLowBatteryBeep.disabled   = !NotificationBuzzerCheckbox.checked;
    NotificationBuzzerShutDownBeep.disabled     = !NotificationBuzzerCheckbox.checked;

    document.getElementById("notification.ledFlashlight").checked       = settings.notification.ledFlashlight;
    document.getElementById("notification.ledFlashlightPin").value      = settings.notification.ledFlashlightPin;
    NotificationLedFlashlightCheckbox.checked   = settings.notification.ledFlashlight;
    NotificationLedFlashlightPin.disabled       = !NotificationLedFlashlightCheckbox.checked;
    
    //  PTT Trigger
    document.getElementById("ptt.active").checked                       = settings.pttTrigger.active;
    document.getElementById("ptt.reverse").checked                      = settings.pttTrigger.reverse;
    document.getElementById("ptt.preDelay").value                       = settings.pttTrigger.preDelay;
    document.getElementById("ptt.postDelay").value                      = settings.pttTrigger.postDelay;
    document.getElementById("ptt.io_pin").value                         = settings.pttTrigger.io_pin;
    pttTriggerCheckbox.checked  = settings.pttTrigger.active;
    pttReverseCheckbox.disabled = !pttTriggerCheckbox.checked;
    pttPreDelayInput.disabled   = !pttTriggerCheckbox.checked;
    pttPostDelayInput.disabled  = !pttTriggerCheckbox.checked;
    pttPinInput.disabled        = !pttTriggerCheckbox.checked;

    clampOutOfRangeInputs();
    wireBandPlans();                                        // presets IARU + aviso de segmento en los campos de frecuencia por modo
    cfgCheckRun();
}

function showToast(message) {
    const el = document.querySelector('#toast');

    el.querySelector('.toast-body').innerHTML = message;

    (el._t || new bootstrap.Toast(el)).show();
}

function clampOutOfRangeInputs() {
    const fixed = [];

    document.querySelectorAll("#configuration input[type=number]").forEach((el) => {
        if (el.disabled || el.value === "") return;

        const value = parseFloat(el.value);
        if (isNaN(value)) return;

        const min = el.min !== "" ? parseFloat(el.min) : null;
        const max = el.max !== "" ? parseFloat(el.max) : null;

        let clamped = value;
        if (max !== null && value > max) clamped = max;
        if (min !== null && value < min) clamped = min;

        if (clamped !== value) {
            el.value = clamped;
            fixed.push((el.name || el.id) + ": " + value + " &rarr; " + clamped);
        }
    });

    if (fixed.length) {
        showToast("Stored values outside the allowed range, adjusted:<br>" + fixed.join("<br>")
                  + "<br><small>Save to keep them.</small>");
    }
}

document.getElementById('reboot').addEventListener('click', function (e) {
    e.preventDefault();

    fetch("/action?type=reboot", { method: "POST" });

    showToast("Your device will be rebooted in a while");
});



// ---- Firmware update (board information and upload of a file; the update from the internet is done by the Android app) ----
function fwEsc(t) { return String(t).replace(/[&<>"]/g, c => ({"&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;"}[c])); }

function fwLoadInfo() {
    fetch("/api/info?_t=" + Date.now())
        .then(r => r.json())
        .then(i => {
            document.getElementById("fw-info").innerHTML = "Board: <strong>" + fwEsc(i.board) + "</strong> &middot; version <strong>" + fwEsc(i.version)
                + "</strong> &middot; " + fwEsc(i.chip) + " &middot; flash " + Math.round(i.flashSize / 1048576) + " MB";
            document.getElementById("fw-ota-box").style.display  = i.ota ? "" : "none";
            document.getElementById("fw-usb-note").style.display = i.ota ? "none" : "";
        })
        .catch(() => { document.getElementById("fw-info").textContent = "Board information not available."; });
}

document.getElementById("fw-upload").addEventListener("click", () => {
    const f = document.getElementById("fw-file").files[0];
    if (!f) { showToast("Choose the .bin file first"); return; }
    if (!confirm("Install " + f.name + " now? The tracker will restart.")) return;
    const wrap = document.getElementById("fw-progress-wrap"), bar = document.getElementById("fw-progress");
    wrap.style.display = "";
    const xhr = new XMLHttpRequest();
    const fd = new FormData();
    fd.append("firmware", f, f.name);
    xhr.open("POST", "/api/update");
    xhr.upload.onprogress = e => { if (e.lengthComputable) { const p = Math.round(100 * e.loaded / e.total); bar.style.width = p + "%"; bar.textContent = p + " %"; } };
    xhr.onload = () => {
        let r = {};
        try { r = JSON.parse(xhr.responseText); } catch (e) {}
        if (r.ok) showToast("Firmware installed. The tracker is restarting.");
        else showToast("Update failed: " + fwEsc(r.error || xhr.status));
    };
    xhr.onerror = () => showToast("Connection lost during the upload. If the tracker restarts, check the version.");
    xhr.send(fd);
});

fwLoadInfo();

// ---- Yaesu FH-2 keypad: read the ADC pin to calibrate keys 1-5 ----
function kpRead(cb) {
    fetch("/api/keypad?pin=" + encodeURIComponent(document.getElementById("cw.keypadPin").value) + "&_t=" + Date.now())
        .then(r => r.json())
        .then(j => cb(j))
        .catch(() => cb(null));
}
document.querySelectorAll(".kp-read").forEach(btn => btn.addEventListener("click", () => {
    kpRead(j => {
        if (!j || !j.ok) { showToast("Choose a valid ADC GPIO first"); return; }
        if (j.mv > 3000) { showToast("No key pressed (" + j.mv + " mV). Hold the key while clicking Read."); return; }
        document.getElementById("cw.keypadMv" + btn.dataset.k).value = j.mv;
        showToast("Key " + (Number(btn.dataset.k) + 1) + ": " + j.mv + " mV. Save the configuration to keep it.");
    });
}));
setInterval(() => {
    if (document.getElementById("cw.keypadPin").value < 0 || document.hidden) { document.getElementById("kp-live").textContent = "Live: -"; return; }
    kpRead(j => { document.getElementById("kp-live").textContent = (j && j.ok) ? "Live: " + j.mv + " mV" : "Live: -"; });
}, 1500);

// Display Switches
const DisplayEcoModeCheckbox    = document.querySelector('input[name="display.ecoMode"]');
const DisplayTimeout            = document.querySelector('input[name="display.timeout"]');
DisplayEcoModeCheckbox.addEventListener("change", function () {
    DisplayTimeout.disabled     = !this.checked;
});

// Bluetooth Switches
// KISS over WiFi: like Bluetooth, the switch enables or disables its fields
function kissNetUpdate() {
    const on = document.getElementById("kissNet.enabled").checked;
    ["kissNet.tcpPort", "kissNet.udpPort", "kissNet.allowed"].forEach((id) => { document.getElementById(id).disabled = !on; });
}
document.getElementById("kissNet.enabled").addEventListener("change", kissNetUpdate);

// IARU region (auto): the confirm switch only matters when the mode is not Off; "Detect now" asks the tracker to check the GPS position
function iaruAutoUpdate() {
    const on = document.getElementById("iaruAuto.mode").value !== "0";
    document.getElementById("iaruAuto.confirm").disabled = !on;
}
function iaruStatus(s) {
    const el = document.getElementById("iaru-status");
    if (!el) return;
    const reg = s && s.region ? "Detected: " + IARU_REGIONS[s.region].name : (s && s.fix ? "GPS fix, region not stable yet" : "No GPS fix");
    el.textContent = reg + (s && s.asking ? " \u2014 waiting for your answer on the tracker screen" : "");
}
document.getElementById("iaruAuto.mode").addEventListener("change", iaruAutoUpdate);
document.getElementById("iaru-detect").addEventListener("click", () => {
    fetch("/action?type=iaru-detect", { method: "POST" }).then(r => r.json()).then(iaruStatus).catch(() => {});
});
fetch("/api/iaru").then(r => r.json()).then(iaruStatus).catch(() => {});

// CAT over WiFi: same behaviour
function catUpdate() {
    const wifi = document.getElementById("cat.enabled").checked, usb = document.getElementById("cat.usb").checked;
    ["cat.port", "cat.allowed"].forEach((id) => { document.getElementById(id).disabled = !wifi; });
    ["cat.tuneKHz", "cat.pttBeacon"].forEach((id) => { document.getElementById(id).disabled = !(wifi || usb); });     // shared by both links
}
document.getElementById("cat.enabled").addEventListener("change", catUpdate);
document.getElementById("cat.usb").addEventListener("change", catUpdate);

const BluetoothActiveCheckbox   = document.querySelector('input[name="bluetooth.active"]');
const BluetoothDeviceName       = document.querySelector('input[name="bluetooth.deviceName"]');
const BluetoothUseBle           = document.querySelector('select[name="bluetooth.useBLE"]');
const BluetoothUseKiss          = document.querySelector('select[name="bluetooth.useKISS"]');
const BluetoothControlPin       = document.querySelector('input[name="bluetooth.controlPin"]');
BluetoothActiveCheckbox.addEventListener("change", function () {
    BluetoothDeviceName.disabled    = !this.checked;
    BluetoothUseBle.disabled        = !this.checked;
    BluetoothUseKiss.disabled       = !this.checked;
    BluetoothControlPin.disabled    = !this.checked;
});

// Battery Switches
const BatterySendVoltageCheckbox    = document.querySelector('input[name="battery.sendVoltage"]');
const BatteryVoltageAsTelemetry     = document.querySelector('input[name="battery.voltageAsTelemetry"]');
const BatteryForceSendVoltage       = document.querySelector('input[name="battery.sendVoltageAlways"]');
BatterySendVoltageCheckbox.addEventListener("change", function () {
    BatteryVoltageAsTelemetry.disabled  = !this.checked;
    BatteryForceSendVoltage.disabled    = !this.checked;
});

const BatteryMonitorVoltageCheckbox = document.querySelector('input[name="battery.monitorVoltage"]');
const BatteryMonitorSleepVoltage    = document.querySelector('input[name="battery.sleepVoltage"]');
BatteryMonitorVoltageCheckbox.addEventListener("change", function () {
    BatteryMonitorSleepVoltage.disabled = !this.checked;
});

// Telemetry Switches
const TelemetryCheckbox         = document.querySelector('input[name="telemetry.active"]');
const TelemetrySendCheckbox     = document.querySelector('input[name="telemetry.sendTelemetry"]');
const TelemetryTempCorrection   = document.querySelector('input[name="telemetry.temperatureCorrection"]');
TelemetryCheckbox.addEventListener("change", function () {
    TelemetrySendCheckbox.disabled      = !this.checked;
    TelemetryTempCorrection.disabled    = !this.checked;
});

// Notifications Switches
const NotificationLedTxCheckbox         = document.querySelector('input[name="notification.ledTx"]');
const NotificationLedTxPin              = document.querySelector('input[name="notification.ledTxPin"]');
NotificationLedTxCheckbox.addEventListener("change", function () {
    NotificationLedTxPin.disabled       = !this.checked;
});

const NotificationLedMessageCheckbox    = document.querySelector('input[name="notification.ledMessage"]');
const NotificationLedMessagePin         = document.querySelector('input[name="notification.ledMessagePin"]');
function ledMessagePinUpdate() {
    NotificationLedMessagePin.disabled = !(NotificationLedMessageCheckbox.checked || document.getElementById("notification.ledRxBeacon").checked || document.getElementById("notification.ledRxCw").checked);
}
document.getElementById("notification.ledRxBeacon").addEventListener("change", ledMessagePinUpdate);
document.getElementById("notification.ledRxCw").addEventListener("change", ledMessagePinUpdate);
NotificationLedMessageCheckbox.addEventListener("change", function () {
    ledMessagePinUpdate();
});

const NotificationBuzzerCheckbox        = document.querySelector('input[name="notification.buzzerActive"]');
const NotificationBuzzerTonePin         = document.querySelector('input[name="notification.buzzerPinTone"]');
const NotificationBuzzerVccPin          = document.querySelector('input[name="notification.buzzerPinVcc"]');
const NotificationBuzzerBootUpBeep      = document.querySelector('input[name="notification.bootUpBeep"]');
const NotificationBuzzerTxBeep          = document.querySelector('input[name="notification.txBeep"]');
const NotificationBuzzerMessageBeep     = document.querySelector('input[name="notification.messageRxBeep"]');
const NotificationBuzzerStationBeep     = document.querySelector('input[name="notification.stationBeep"]');
const NotificationBuzzerLowBatteryBeep  = document.querySelector('input[name="notification.lowBatteryBeep"]');
const NotificationBuzzerShutDownBeep    = document.querySelector('input[name="notification.shutDownBeep"]');
const NotificationBuzzerBellRings       = document.querySelector('input[name="notification.bellRings"]');
NotificationBuzzerCheckbox.addEventListener("change", function () {
    NotificationBuzzerTonePin.disabled          = !this.checked;
    NotificationBuzzerVccPin.disabled           = !this.checked;
    NotificationBuzzerBootUpBeep.disabled       = !this.checked;
    NotificationBuzzerTxBeep.disabled           = !this.checked;
    NotificationBuzzerMessageBeep.disabled      = !this.checked;
    NotificationBuzzerStationBeep.disabled      = !this.checked;
    NotificationBuzzerLowBatteryBeep.disabled   = !this.checked;
    NotificationBuzzerShutDownBeep.disabled     = !this.checked;
    NotificationBuzzerBellRings.disabled        = !this.checked;
});

const NotificationLedFlashlightCheckbox = document.querySelector('input[name="notification.ledFlashlight"]');
const NotificationLedFlashlightPin      = document.querySelector('input[name="notification.ledFlashlightPin"]');
NotificationLedFlashlightCheckbox.addEventListener("change", function () {
    NotificationLedFlashlightPin.disabled  = !this.checked;
});

// PTT Switches
const pttTriggerCheckbox    = document.querySelector('input[name="ptt.active"]');
const pttReverseCheckbox    = document.querySelector('input[name="ptt.reverse"]');
const pttPreDelayInput      = document.querySelector('input[name="ptt.preDelay"]');
const pttPostDelayInput     = document.querySelector('input[name="ptt.postDelay"]');
const pttPinInput           = document.querySelector('input[name="ptt.io_pin"]');
pttTriggerCheckbox.addEventListener("change", function () {
    pttReverseCheckbox.disabled = !this.checked;
    pttPreDelayInput.disabled   = !this.checked;
    pttPostDelayInput.disabled  = !this.checked;
    pttPinInput.disabled        = !this.checked;
});




const form = document.querySelector("form");

const saveModal = new bootstrap.Modal(document.getElementById("saveModal"), {
    backdrop: "static",
    keyboard: false,
});

const savedModal = new bootstrap.Modal(
    document.getElementById("savedModal"),
    {}
);

function checkConnection() {
    const controller = new AbortController();

    setTimeout(() => controller.abort(), 2000);

    fetch("/status?_t=" + Date.now(), { signal: controller.signal })
        .then(() => {
            saveModal.hide();

            savedModal.show();

            setTimeout(function () {
                savedModal.hide();
            }, 3000);

            fetchSettings();
        })
        .catch((err) => {
            setTimeout(checkConnection, 0);
        });
}


// ---- GPS receiver section ----
const GPS_GNSS_BITS = [["gps.useGps", 1], ["gps.useGalileo", 2], ["gps.useBeidou", 4], ["gps.useGlonass", 8], ["gps.useQzss", 16], ["gps.useSbas", 32]];
let gpsModuleKind = -1;   // -1 unknown, 0 no answer, 1 u-blox, 2 NMEA without UBX (L76K?), 3 board does not configure the receiver, 4 Unicore UC6580

// Returns the message for an invalid constellation combination ("" when valid)
function gpsGnssProblem() {
    const on = {};
    GPS_GNSS_BITS.forEach(([id, bit]) => { on[bit] = document.getElementById(id).checked; });
    if (gpsModuleKind === 2) {      // L76K: cualquier combinacion de GPS / BeiDou / GLONASS
        return (on[1] || on[4] || on[8]) ? "" : "Enable at least one of GPS, BeiDou or GLONASS.";
    }
    if ((on[16] || on[32]) && !on[1]) return "SBAS and QZSS need GPS enabled.";
    if (on[4] && on[8] && gpsModuleKind !== 4) return "BeiDou and GLONASS cannot be used together.";     // the UC6580 can
    if (!(on[1] || on[2] || on[4] || on[8])) return "Enable at least one of GPS, Galileo, BeiDou or GLONASS.";
    return "";
}

function gpsCheckGnss() {
    const el = document.getElementById("gps-gnss-warning");
    if (el) el.textContent = gpsGnssProblem();
}

function fetchGpsInfo() {
    fetch("/gpsinfo?_t=" + Date.now())
        .then(r => r.json())
        .then(info => applyGpsModule(info))
        .catch(() => applyGpsModule(null));
}

function applyGpsModule(info) {
    const el = document.getElementById("gps-module-info");
    const panel = document.getElementById("gps-panel");
    const l76k = document.getElementById("gps-l76k");
    const rate = document.getElementById("gps.rateMs");
    const mark = (id, on) => { const e = document.getElementById(id); const box = e && e.closest(".form-check, .form-floating"); if (box) box.classList.toggle("opt-na", on); };
    const setBox = (id, checked, disabled) => { const e = document.getElementById(id); e.checked = checked; e.disabled = disabled; };
    const rateOptions = (isL76k) => {       // L76K: 200 ms - 1 s (max 5 Hz); u-blox M10: 500 ms - 10 s
        [...rate.options].forEach(o => { const v = parseInt(o.value, 10); o.disabled = isL76k ? v > 1000 : v < 500; });
        if (rate.selectedOptions[0] && rate.selectedOptions[0].disabled) rate.value = isL76k ? "1000" : "500";
    };
    panel.classList.remove("opt-na");
    l76k.hidden = true;
    panel.querySelectorAll(".m10-only").forEach(b => b.classList.remove("opt-na"));
    ["gps.useGalileo", "gps.useQzss", "gps.useSbas", "gps.dynModel", "gps.minElev"].forEach(id => mark(id, false));
    GPS_GNSS_BITS.forEach(([id]) => { document.getElementById(id).disabled = false; });
    const cfg = (currentSettings && currentSettings.gps) || {};
    if (!info) {
        gpsModuleKind = -1;
        rateOptions(false);
        el.innerHTML = '<span class="badge text-bg-secondary">Receiver unknown</span> <span class="text-muted">The tracker did not answer, so all options are shown.</span>';
    } else if (!info.configurable) {
        gpsModuleKind = 3;
        panel.classList.add("opt-na");
        el.innerHTML = '<span class="badge text-bg-secondary">Not configurable</span> <span class="text-muted">This board does not configure the GNSS receiver. The values are saved but not applied.</span>';
    } else if (info.module === 3) {
        gpsModuleKind = 4;
        panel.querySelectorAll(".m10-only").forEach(b => b.classList.add("opt-na"));
        ["gps.dynModel", "gps.minElev"].forEach(id => mark(id, true));
        rate.value = "1000";
        [...rate.options].forEach(o => { o.disabled = o.value !== "1000"; });
        el.innerHTML = '<span class="badge text-bg-info">Unicore UC6580</span> <span class="text-muted">Dual band L1 + L5. GPS, Galileo, BeiDou, GLONASS, QZSS and SBAS in any combination (QZSS and SBAS need GPS); applied at start-up with the CFGSYS command, which restarts the receiver. Rate, dynamic model and elevation mask are not configured on this receiver.</span>';
    } else if (info.module === 1) {
        gpsModuleKind = 1;
        rateOptions(false);
        el.innerHTML = '<span class="badge text-bg-success">u-blox M10</span> <span class="text-muted">Answered the UBX configuration at start-up: all options apply.</span>';
    } else if (info.module === 2) {
        gpsModuleKind = 2;
        const mask = (cfg.cnMask ?? 5) & 13;
        setBox("gps.useGps", (mask & 1) !== 0, false);
        setBox("gps.useBeidou", (mask & 4) !== 0, false);
        setBox("gps.useGlonass", (mask & 8) !== 0, false);
        setBox("gps.useGalileo", false, true);      // the L76K has no Galileo
        setBox("gps.useSbas", false, true);         // ... and no SBAS
        setBox("gps.useQzss", true, true);          // QZSS is always on
        panel.querySelectorAll(".m10-only").forEach(b => b.classList.add("opt-na"));
        ["gps.useGalileo", "gps.useQzss", "gps.useSbas", "gps.dynModel", "gps.minElev"].forEach(id => mark(id, true));
        document.getElementById("gps.nmeaLean").checked = cfg.nmeaLean ?? true;
        rateOptions(true);
        l76k.hidden = false;
        el.innerHTML = '<span class="badge text-bg-info">Quectel L76K (CASIC)</span> <span class="text-muted">It answers NMEA but not UBX, so the CASIC $PCAS commands are used: GPS / BeiDou / GLONASS in any combination, 1-5 Hz, reduced NMEA output and antenna status (not yet tested on hardware).</span>';
        const ant = document.getElementById("gps-antenna");
        const names = { 1: ['success', 'Antenna OK'], 2: ['warning', 'Antenna OPEN: no antenna detected'], 3: ['danger', 'Antenna SHORT circuit: check the antenna cable'] };
        const n = names[info.antenna];
        ant.innerHTML = n ? '<span class="badge text-bg-' + n[0] + '">' + n[1] + '</span>' : '<span class="text-muted">Antenna status: no report yet (the receiver sends it once the GPS has started).</span>';
    } else {
        gpsModuleKind = 0;
        rateOptions(false);
        el.innerHTML = '<span class="badge text-bg-secondary">No answer</span> <span class="text-muted">The receiver did not answer at start-up (or GPS is disabled). All options are shown.</span>';
    }
    gpsCheckGnss();
}

GPS_GNSS_BITS.forEach(([id]) => document.getElementById(id).addEventListener("change", gpsCheckGnss));

form.addEventListener("submit", async (event) => {
    event.preventDefault();

    const gpsProblem = gpsGnssProblem();
    if (gpsProblem) { showToast(gpsProblem); document.querySelector('[data-target="sec-gps"]').click(); return; }
    if (!cfgCheckAllowSave()) return;           // configuration check: errors open the check (EA7JRS)

    fetch(form.action, {
        method: form.method,
        body: new FormData(form),
    });
    saveModal.show();
    setTimeout(checkConnection, 2000);
});

let invalidFieldReported = false;

form.addEventListener("invalid", function (event) {
    const el = event.target;

    if (!invalidFieldReported) {          // only the first one: the rest would pile up toasts
        invalidFieldReported = true;
        setTimeout(() => { invalidFieldReported = false; }, 500);

        const section = el.closest(".panel-section");
        if (section) {
            const link = document.querySelector('.side-link[data-target="' + section.id + '"]');
            if (link) link.click();       // reuses the sidebar switcher
        }

        showToast("<b>" + (el.name || el.id) + "</b>: " + (el.validationMessage || "invalid value"));

        setTimeout(() => {
            el.focus();
            el.scrollIntoView({ block: "center", behavior: "smooth" });
        }, 0);
    }
}, true);

fetchSettings();

// ---- FT8 / FT4 beacon: segment note for the entered dial frequency (signal sits 1.5 kHz above the dial; FT8 50 Hz, FT4 83 Hz wide) ----
function ftSegmentNote(region, dialMHz) {
    if (!(dialMHz > 0)) return "";
    const f = dialMHz + 0.0015;
    const ok = iaruCheckFrequency(region, dialMHz * 1e6);
    if (!ok) return "OUTSIDE the amateur allocation of this IARU region.";
    if (region === 1) {
        if (f >= 432.000 && f < 432.400) return "R1 432.000-432.400: all modes, weak-signal segment (2700 Hz). Suitable.";
        if (f >= 432.400 && f < 432.490) return "R1 432.400-432.490: beacons only. Do not use for FT8/FT4.";
        if (f >= 432.490 && f < 432.510) return "R1: 432.491-432.493 EMGM and 432.500 APRS. Avoid.";
        if (f >= 433.400 && f < 433.600) return "R1 433.400-433.575: FM / digital voice. Avoid.";
        if (f >= 433.600 && f < 434.000) return "R1 433.600-434.000: all modes, digital channels 433.625-433.775. Check the national plan.";
        if (f >= 434.600 && f < 434.980) return "R1 434.600-434.975: repeater outputs. Do not use.";
        return "Check the IARU R1 and the national band plan for this segment.";
    }
    if (region === 2) {
        if (f >= 432.100 && f < 432.300) return "R2 432.100-432.300: weak signal. Suitable.";
        if (f >= 432.025 && f < 432.100) return "R2 432.025-432.100: CW / EME. Avoid.";
        if (f >= 432.300 && f < 432.420) return "R2 432.300-432.420: beacons. Do not use.";
        if (f >= 433.100 && f <= 435.000) return "R2 433.100-435.000: local option. Check the national plan.";
        return "Check the IARU R2 and the national band plan for this segment.";
    }
    if (f >= 431.900 && f < 432.240) return "R3 431.9-432.24: EME / weak signal (2700 Hz). Suitable.";
    if (f >= 432.240 && f <= 435.000) return "R3 432.24-435.0: all modes, max 25 kHz. Check the national plan.";
    return "Check the IARU R3 and the national band plan for this segment.";
}
function ftWire() {
    const upd = (p) => {
        const reg = parseInt(document.getElementById("ft." + p + "Region").value, 10) || 1;
        const raw = document.getElementById("ft." + p + "FreqMHz").value;
        const info = document.getElementById("ft." + p + "Info");
        const note = raw === "" ? (p === "ft4" ? "FT4 has no standard 70 cm dial frequency: it will not transmit until one is entered." : (p === "fst" ? "FST4W has no standard 70 cm dial frequency: it will not transmit until one is entered. Use a weak-signal segment (WSPR neighbours), never a beacon segment." : "")) : ftSegmentNote(reg, parseFloat(raw));
        info.textContent = note;
        info.className = /OUTSIDE|Do not use|Avoid|only\./.test(note) ? "text-danger fw-semibold" : "text-muted";
    };
    ["ft8", "ft4", "fst"].forEach(p => {
        document.getElementById("ft." + p + "Region").addEventListener("change", () => upd(p));
        document.getElementById("ft." + p + "FreqMHz").addEventListener("input", () => upd(p));
        upd(p);
    });
}

// ---- LR-FHSS: same frequency rule as LRFHSS::freqCheck() in the firmware (occupied width = grid + 2 kHz per side) ----
function lrfhssWire() {
    const BW = [39.06, 85.94, 136.72, 183.59, 335.94, 386.72, 722.66, 773.44, 1523.4, 1574.2];
    const f = document.getElementById("lrfhss.freqHz"), b = document.getElementById("lrfhss.bwIdx"), info = document.getElementById("lrfhss.info");
    const ng = document.getElementById("lrfhss.narrowGrid");
    const upd = () => {
        const hz = parseFloat(f.value), bw = BW[parseInt(b.value, 10)] || BW[0];
        const half = (bw / 2 + 2) * 1000, lo = hz - half, hi = hz + half;
        let t = "Occupies " + (lo / 1e6).toFixed(4) + " - " + (hi / 1e6).toFixed(4) + " MHz.", bad = true;
        if (!(hz > 0) || lo < 430e6 || hi > 440e6) t += " OUTSIDE 430-440 MHz: the firmware will refuse to transmit.";
        else if (hi > 432e6 && lo < 432.5e6) t += " Overlaps 432.000-432.500 MHz (weak signal / beacons): refused.";
        else if (hi > 435e6 && lo < 438e6) t += " Overlaps 435-438 MHz (satellite service): refused.";
        else if (bw > 125) t += " Wider than 125 kHz: the IARU R1 note (p) for LoRa-like data does not cover it.";
        else { t += " Within the 125 kHz data-like-LoRa limit (IARU R1, centre 434.000 MHz)."; bad = false; }
        // same rule as LRFHSS::hopSeqCount(): the wide (25.4 kHz) grid only exists from 722.66 kHz up
        if (ng && !ng.checked && parseInt(b.value, 10) < 6) { t += " The wide grid needs 722.66 kHz or more: with this width the firmware will not transmit; use the narrow grid."; bad = true; }
        info.textContent = t;
        info.className = bad ? "text-danger fw-semibold" : "text-muted";
    };
    f.addEventListener("input", upd); b.addEventListener("change", upd); if (ng) ng.addEventListener("change", upd); upd();
}

// ---- Pin guide for every board: which GPIO is free, which one the board uses, and a suggested assignment ----
// state: ok = free, strap = usable with care (strapping, console UART, PSRAM), in = input only, used = taken by the board or the chip (the firmware refuses it), nohdr = not a GPIO of the chip
// The T-Beam S3 Supreme has its own table (header labels of the expansion connector). Every other board gets its list from the firmware (/api/pins),
// which builds it from the board's own pin definitions, so that every firmware shows the pins of the board it runs on.
const SUPREME_PIN_INFO = {
    2:  { hdr: "IO2 · R9",   st: "ok",    txt: "Free (ADC1: the only free analog pin; use it for the FH-2 keypad)" },
    3:  { hdr: "IO3 · R10",  st: "strap", txt: "Strapping pin (JTAG select): avoid" },
    6:  { hdr: "IO6 · R11",  st: "used",  txt: "GPS PPS" },
    21: { hdr: "IO21 · R12", st: "ok",    txt: "Free" },
    38: { hdr: "IO38 · R8",  st: "ok",    txt: "Free" },
    39: { hdr: "IO39 · R7",  st: "ok",    txt: "Free (JTAG clock, not used by the firmware)" },
    43: { hdr: "TXD / QWIIC",  st: "ok",    txt: "Free (UART1 TX, also on the QWIIC socket)" },
    44: { hdr: "RXD / QWIIC",  st: "ok",    txt: "Free (UART1 RX, also on the QWIIC socket)" },
    45: { hdr: "IO45 · R6",  st: "strap", txt: "Strapping pin: only with a pull-down or a contact to GND" },
    46: { hdr: "IO46 · R5",  st: "strap", txt: "Strapping pin: only with a pull-down or a contact to GND" },
    48: { hdr: "IO48 · R13", st: "ok",    txt: "Free" },
    17: { hdr: "SDA · R1",   st: "used",  txt: "I2C: OLED, BME280, magnetometer" },
    18: { hdr: "SCL · R2",   st: "used",  txt: "I2C: OLED, BME280, magnetometer" },
    0:  { hdr: "-",            st: "used",  txt: "BOOT button" },
    1:  { hdr: "-",            st: "used",  txt: "LoRa DIO1" },
    4:  { hdr: "-",            st: "used",  txt: "LoRa BUSY" },
    5:  { hdr: "-",            st: "used",  txt: "LoRa RESET" },
    7:  { hdr: "-",            st: "used",  txt: "GPS wake-up" },
    8:  { hdr: "-",            st: "used",  txt: "GPS TX" },
    9:  { hdr: "-",            st: "used",  txt: "GPS RX" },
    10: { hdr: "-",            st: "used",  txt: "LoRa CS" },
    11: { hdr: "-",            st: "used",  txt: "LoRa MOSI" },
    12: { hdr: "-",            st: "used",  txt: "LoRa SCLK" },
    13: { hdr: "-",            st: "used",  txt: "LoRa MISO" },
    14: { hdr: "-",            st: "used",  txt: "RTC interrupt" },
    33: { hdr: "-",            st: "used",  txt: "IMU interrupt" },
    34: { hdr: "-",            st: "used",  txt: "IMU chip select" },
    35: { hdr: "-",            st: "used",  txt: "IMU / SD MOSI" },
    36: { hdr: "-",            st: "used",  txt: "IMU / SD SCK" },
    37: { hdr: "-",            st: "used",  txt: "IMU / SD MISO" },
    40: { hdr: "-",            st: "used",  txt: "PMU interrupt" },
    41: { hdr: "-",            st: "used",  txt: "PMU / RTC I2C SCL" },
    42: { hdr: "-",            st: "used",  txt: "PMU / RTC I2C SDA" },
    47: { hdr: "-",            st: "used",  txt: "SD card chip select" }
};
for (let g = 26; g <= 32; g++) SUPREME_PIN_INFO[g] = { hdr: "-", st: "used", txt: "Flash / PSRAM" };
SUPREME_PIN_INFO[19] = { hdr: "-", st: "used", txt: "USB D-" };
SUPREME_PIN_INFO[20] = { hdr: "-", st: "used", txt: "USB D+" };

// kind: out = output, in = input with pull-up (contact to GND), adc = analog input
const PIN_ROLES_BASE = [
    ["notification.ledTxPin", "Tx LED", "out"], ["notification.ledMessagePin", "Message LED", "out"], ["notification.ledFlashlightPin", "Flash", "out"],
    ["notification.buzzerPinTone", "Buzzer tone", "out"], ["notification.buzzerPinVcc", "Buzzer Vcc", "out"],
    ["cw.keyPin", "Key tip (dit)", "in"], ["cw.dahPin", "Key ring (dah)", "in"], ["cw.keypadPin", "FH-2 keypad", "adc"]
];
const SUPREME_PIN_SUGGEST = { "notification.ledTxPin": 38, "notification.ledMessagePin": 21, "notification.ledFlashlightPin": 45, "notification.buzzerPinTone": 39, "notification.buzzerPinVcc": 48, "cw.keyPin": 44, "cw.dahPin": 46, "cw.keypadPin": 2, "nmeaUart.txPin": 43 };
let PIN_ROLES = [], PIN_INFO = null, PIN_SUGGEST = {}, PIN_ROWS = [], PIN_ADC = [1, 10], PIN_NAME = "", PIN_SUPREME = false;

function boardPinRefresh() {
    if (!PIN_INFO) return;
    const roles = {};                       // gpio -> roles that use it
    PIN_ROLES.forEach(([id, name]) => {
        const v = parseInt(document.getElementById(id).value, 10);
        if (!isNaN(v) && v >= 0) (roles[v] = roles[v] || []).push(name);
    });
    PIN_ROLES.forEach(([id, name, kind]) => {
        const hint = document.getElementById("pinhint-" + id.replace("notification.", ""));
        if (!hint) return;
        const v = parseInt(document.getElementById(id).value, 10);
        let cls = "text-muted", msg;
        if (isNaN(v) || v < 0) { msg = "Not used"; }
        else {
            const info = PIN_INFO[v];
            const dup = roles[v].length > 1 ? " &middot; also used by " + roles[v].filter(n => n !== name).join(", ") : "";
            const where = PIN_SUPREME && info ? " &middot; header " + info.hdr : "";
            if (!info)                  { cls = "text-warning"; msg = "GPIO " + v + ": not a GPIO of " + (PIN_SUPREME ? "the Supreme header" : "this chip"); }
            else if (info.st === "ok")  { cls = "text-success"; msg = "GPIO " + v + where + " &middot; " + info.txt; }
            else if (info.st === "strap"){ cls = "text-warning"; msg = "GPIO " + v + where + " &middot; " + info.txt; }
            else if (info.st === "in")  {
                if (kind === "adc") { cls = "text-success"; msg = "GPIO " + v + " &middot; input only: fine for the analog keypad"; }
                else                { cls = "text-danger";  msg = "GPIO " + v + " is input only: it cannot drive this function"; }
            }
            else                        { cls = "text-danger";  msg = "GPIO " + v + " is used by the board (" + info.txt + "): the firmware will switch this function off"; }
            if (kind === "adc" && info && info.st !== "used" && !(v >= PIN_ADC[0] && v <= PIN_ADC[1])) { cls = "text-warning"; msg += " &middot; the keypad needs an ADC1 pin (GPIO " + PIN_ADC[0] + "-" + PIN_ADC[1] + ")"; }
            if (dup) cls = "text-danger";
            msg += dup;
        }
        hint.className = "form-text pin-hint " + cls;
        hint.innerHTML = msg;
    });
    const tbody = document.querySelector("#pin-guide-table tbody");
    let html = "";
    PIN_ROWS.forEach(g => {
        const info = PIN_INFO[g];
        const badge = info.st === "ok" ? "text-bg-success" : (info.st === "strap" || info.st === "in" ? "text-bg-warning" : "text-bg-danger");
        const label = info.st === "ok" ? "free" : (info.st === "strap" ? "care" : (info.st === "in" ? "input" : "used"));
        html += "<tr><td class=\"text-nowrap\">" + g + "</td>" + (PIN_SUPREME ? "<td class=\"text-nowrap\">" + info.hdr + "</td>" : "")
              + "<td><span class=\"badge " + badge + "\">" + label + "</span>" + (info.txt === "Free" ? "" : " <small>" + info.txt + "</small>")
              + "</td><td>" + (roles[g] ? "<strong>" + roles[g].join(", ") + "</strong>" : "") + "</td></tr>";
    });
    tbody.innerHTML = html;
}

// Suggested assignment for the boards other than the Supreme: only free pins (never strapping ones); the keypad goes to an ADC1 pin
// (input-only pins are fine for it, so they are kept for it), the key contacts to pins with an internal pull-up.
function boardPinSuggest(pins, lo, hi, skip) {
    const free = [], inOnly = [];
    for (let g = lo; g <= hi; g++) {
        if (skip.indexOf(g) >= 0) continue;
        const e = pins[g];
        if (!e) free.push(g); else if (e[0] === "i") inOnly.push(g);
    }
    const sug = {};
    const adcOk = g => g >= PIN_ADC[0] && g <= PIN_ADC[1];
    let kp = inOnly.filter(adcOk).pop();
    if (kp === undefined) { const f = free.filter(adcOk); kp = f.length ? f[f.length - 1] : undefined; }
    if (kp !== undefined) { sug["cw.keypadPin"] = kp; const i = free.indexOf(kp); if (i >= 0) free.splice(i, 1); }
    const pool = free;
    ["notification.ledTxPin", "notification.ledMessagePin", "cw.keyPin", "cw.dahPin", "notification.ledFlashlightPin", "notification.buzzerPinTone", "notification.buzzerPinVcc"].forEach(id => {
        sug[id] = pool.length ? pool.shift() : -1;          // no free pin left: the function stays unassigned
    });
    return sug;
}

// T-TWR (SA868 FM radio, no LoRa): hide what only the LoRa chip does and fit frequencies and band plans to the module (VHF or UHF).
// The AIS receiver (161.975 / 162.025 MHz) only on the VHF module; the broadcast radio only here (the T-TWR has a speaker).
function applyRadioSa868(band) {
    const uhf = band ? band === "UHF" : parseFloat(document.getElementById("sa868.rxMHz").value) >= 300;
    RADIO_BAND = uhf ? "UHF" : "VHF";
    document.body.classList.add("radio-sa868");
    const hide = (id, on) => { const e = document.getElementById(id); if (e) e.classList.toggle("d-none", on); };
    ["grp-lora", "grp-wspr", "grp-ft", "grp-lrfhss", "grp-ssdv", "grp-rtty"].forEach(id => hide(id, true));
    hide("grp-fsk", !uhf);                                  // 9600 on VHF goes on the SA868 channel; on UHF it uses the FSK profile frequency
    hide("grp-ais", uhf);
    // grp-bcast lo gobierna el handler de /api/info por presencia del chip I2C (cualquier placa)
    const rx = TTWR_RX[RADIO_BAND];
    document.getElementById("sa868-title").textContent = (uhf ? "UHF" : "VHF") + " radio (SA868)";
    document.getElementById("sa868-band-note").textContent = uhf ? " on 70 cm" : " on 2 m";
    document.getElementById("sa868-m17-def").textContent = uhf ? "433.475" : "144.875";
    document.getElementById("sa868-cw-def").textContent = uhf ? "432.050" : "144.050";
    document.getElementById("sa868-rx-range").innerHTML = rx[0] + "&ndash;" + rx[1] + " MHz (this " + (uhf ? "UHF" : "VHF") + " module)";
    document.getElementById("sa868-9600-note").textContent = uhf ? "In 9600 the module uses the frequency and protocol of the active APRS FSK profile (block below)."
        : "In 9600 the module uses the channel above (25 kHz).";
    document.getElementById("cw-intro").innerHTML = "SA868: A1A (keyed carrier) or MCW (tone in FM), chosen in the radio block. A frequency outside the module ("
        + rx[0] + "&ndash;" + rx[1] + " MHz) falls back to " + (uhf ? "432.050" : "144.050") + " MHz.";
    // limits of the module; a value outside them (a default of the other band) takes the usual channel of this band
    const def = uhf ? { "sa868.rxMHz": 432.5, "sa868.txMHz": 432.5, "sa868.m17MHz": 433.475, "sa868.dapnetMHz": 439.9875, "fm.vfoMHz": 433.5 }
                    : { "sa868.rxMHz": 144.8, "sa868.txMHz": 144.8, "sa868.m17MHz": 144.875, "sa868.dapnetMHz": 144.8625, "fm.vfoMHz": 145.5 };
    Object.keys(def).concat(["freqcal.freqMHz"]).forEach(id => {
        const e = document.getElementById(id); if (!e) return;
        e.min = rx[0]; e.max = rx[1];
        const v = parseFloat(e.value);
        if (def[id] && e.value !== "" && !(v >= rx[0] && v <= rx[1])) e.value = def[id].toFixed(4);
    });
    ["fm.scanLoMHz", "fm.scanHiMHz"].forEach(id => { const e = document.getElementById(id); if (e) e.max = rx[1]; });
    const fc = document.getElementById("freqcal.freqMHz");
    if (fc && (parseFloat(fc.value) < rx[0] || parseFloat(fc.value) > rx[1])) fc.value = document.getElementById("sa868.rxMHz").value;
    const kiss = document.getElementById("kiss-modes");
    if (kiss) kiss.textContent = "APRS AFSK 1200 / FSK 9600 / M17";
    IARU_WIRES.forEach(f => f());
}

function boardPinInit() {
    fetch("/api/info?_t=" + Date.now())
        .then(r => r.json())
        .then(i => {
            const name = i.board || "";
            if (i.maprs) {                              // APRS LoRa+ MAPRS transponder: nombre en la cabecera y solo clase B
                const sub = document.getElementById("brandSub");
                if (sub) sub.firstChild.textContent = "MAPRS ";
                document.title = "APRS LoRa+ MAPRS";
                aisClassBOnly();
            }
            // Oculta y DESHABILITA la seccion de un modo que la placa no lleva: deshabilitado = no se envia en el POST, asi no
            // engorda el guardado ni lo bloquea (placas de hasta 4 MB con modos minimos). (Manuel - EA7JRS)
            const killGrp = (id, ok) => {
                if (ok) return;
                const e = document.getElementById(id);
                if (!e) return;
                e.classList.add("d-none");
                e.querySelectorAll("input, select, textarea").forEach(x => { x.disabled = true; });
            };
            if (typeof i.region === "number") { IARU_REGION_INFO = i.region; BANDPLAN_REFRESH.forEach(f => f()); }   // region por GPS: afina los avisos del plan de bandas
            if (i.sat === false) { killGrp("grp-sat", false); killGrp("grp-rotor", false); }       // modo SAT solo en las placas que lo admiten
            if (i.modes) {                              // modos de TX disponibles segun el chip de radio (placas de hasta 4 MB: solo APRS LoRa / FSK / CW)
                killGrp("grp-cw", i.modes.cw);          // CW solo con SX1262/SX1268
                if (i.radio !== "sa868") killGrp("grp-fsk", i.modes.fsk);   // FSK no en LLCC68 (en la SA868 lo gobierna su bloque)
                killGrp("grp-wspr", i.modes.wspr);
                killGrp("grp-ft", i.modes.wspr);        // FT8 / FT4 / FST4W van con WSPR
                killGrp("grp-lrfhss", i.modes.lrfhss);
                killGrp("grp-ssdv", i.modes.ssdv);
                killGrp("grp-rtty", i.modes.rtty);
                killGrp("grp-dapnet", i.modes.dapnet);
            }
            if (i.kissnet === false) killGrp("grp-kissnet", false);        // KISS por WiFi solo en ESP32-S3 / C3
            if (i.btClassic === false) {                                   // S3 / C3: sin Bluetooth clasico (SPP), solo BLE; se quitan las opciones que no aplican
                const rm = (selId, val) => { const s = document.getElementById(selId); if (!s) return; [...s.options].filter(o => o.value === val).forEach(o => o.remove()); if (s.value === "" && s.options.length) s.value = s.options[0].value; };
                const bt = document.getElementById("bluetooth.useBLE");
                if (bt) { rm("bluetooth.useBLE", "0"); bt.value = "1"; const n = bt.parentElement.querySelector("small"); if (n) n.textContent = "This board has BLE only (no Bluetooth Classic). Bluetooth (BLE) and WiFi can be used at the same time."; }
                rm("bluetooth.useKISS", "2");                              // NMEA por BT solo por Bluetooth clasico
                rm("rotor.transport", "1");                                // rotor por Bluetooth SPP (GS-232) solo por Bluetooth clasico
            }
            const bc = document.getElementById("grp-bcast");               // radio comercial I2C: solo si el chip esta presente (cualquier placa)
            if (bc) { if (i.bcast && i.bcast !== "none") bc.classList.remove("d-none"); else { bc.classList.add("d-none"); bc.querySelectorAll("input, select, textarea").forEach(x => { x.disabled = true; }); } }
            if (i.bcast) document.getElementById("bcast-status").textContent = "Receiver: " + (i.bcast === "none" ? "not found (or not enabled)" : i.bcast);
            if (i.radio === "sa868") {                  // T-TWR: radio FM, sin los modos del SX126x
                applyRadioSa868((i.sa868 && i.sa868.band) || "");
                document.getElementById("grp-sa868").classList.remove("d-none");
                ["grp-ft", "grp-lrfhss"].forEach(id => { const e = document.getElementById(id); if (e) e.classList.add("d-none"); });
                document.getElementById("grp-fm").classList.remove("d-none");
                // DAPNET por el SA868: frecuencia propia (144,8625 / 439,9875) y compensacion del acoplo; sin desviacion ni ancho del SX126x
                ["dapnet-sa868-f", "dapnet-sa868-h"].forEach(id => document.getElementById(id).classList.remove("d-none"));
                ["dapnet.freqMHz", "dapnet.devKHz", "dapnet.rxBwTenthsKHz"].forEach(id => { const e = document.getElementById(id); if (e) e.closest(".form-floating").classList.add("d-none"); });
                if (i.sa868 && i.sa868.dapnet) document.getElementById("sa868.dapnetMHz").value = (i.sa868.dapnet / 1e6).toFixed(4);
                if (i.sa868) { SA868_BAND = i.sa868.band || ""; if (sa868Refill) sa868Refill(); }
                if (i.sa868) txUnlockShow(i.sa868);
                if (i.sa868) document.getElementById("sa868-status").textContent = "Detected: " + (i.sa868.ok ? "Rev" + (i.sa868.rev / 10).toFixed(1) + ", " + i.sa868.band + ", " + i.sa868.fw + " firmware" + (i.sa868.modem ? " · now " + i.sa868.modem + (i.sa868.rx ? " on " + (i.sa868.rx / 1e6).toFixed(4) + " MHz" : "") : "") : "no answer from the radio module");
            }
            const isSupreme = name.toLowerCase().indexOf("supreme") >= 0;
            const show = () => {
                PIN_NAME = name;
                PIN_SUPREME = isSupreme;
                document.getElementById("pin-guide").classList.remove("d-none");
                document.getElementById("pin-guide-title").textContent = isSupreme ? "T-Beam S3 Supreme: expansion header pins" : "Board pins: " + (name || "this board");
                document.querySelectorAll(".pin-guide-supreme").forEach(e => e.classList.toggle("d-none", !isSupreme));
                document.querySelectorAll(".pin-guide-generic").forEach(e => e.classList.toggle("d-none", isSupreme));
                PIN_ROLES.forEach(([id]) => document.getElementById(id).addEventListener("input", boardPinRefresh));
                document.getElementById("pin-guide-suggest").addEventListener("click", () => {
                    Object.keys(PIN_SUGGEST).forEach(id => { document.getElementById(id).value = PIN_SUGGEST[id]; });
                    boardPinRefresh();
                });
                const sg = Object.keys(PIN_SUGGEST).map(id => (PIN_ROLES.filter(r => r[0] === id)[0] || [id, id])[1] + " " + (PIN_SUGGEST[id] < 0 ? "-" : PIN_SUGGEST[id])).join(", ");
                document.getElementById("pin-guide-suggest").textContent = "Use the suggested pins (" + sg + ")";
                boardPinRefresh();
            };
            if (isSupreme) {
                PIN_ROLES = PIN_ROLES_BASE.concat([["nmeaUart.txPin", "NMEA TX", "out"]]);
                PIN_INFO = SUPREME_PIN_INFO;
                PIN_SUGGEST = SUPREME_PIN_SUGGEST;
                PIN_ROWS = [2, 3, 6, 21, 38, 39, 43, 44, 45, 46, 48, 17, 18];
                PIN_ADC = [1, 10];
                document.getElementById("grp-nmea").classList.remove("d-none");
                show();
                return;
            }
            return fetch("/api/pins?_t=" + Date.now()).then(r => r.json()).then(d => {
                const info = {}, rows = [];
                const skip = d.skip || [];
                for (let g = d.lo; g <= d.hi; g++) {
                    if (skip.indexOf(g) >= 0) continue;
                    const e = d.pins[g];
                    const st = !e ? "ok" : (e[0] === "u" ? "used" : (e[0] === "i" ? "in" : "strap"));
                    info[g] = { hdr: "-", st: st, txt: e ? e[1] : "Free" };
                    rows.push(g);
                }
                PIN_ROLES = PIN_ROLES_BASE;
                PIN_INFO = info;
                PIN_ROWS = rows;
                PIN_ADC = d.adc1 || [1, 10];
                PIN_SUGGEST = boardPinSuggest(d.pins, d.lo, d.hi, skip);
                show();
            });
        })
        .catch(() => {});
}
window.addEventListener("load", () => setTimeout(boardPinInit, 300));
document.addEventListener("DOMContentLoaded", () => {                  // MAPRS: la cabecera sin esperar a la carga completa
    fetch("/api/info?_t=" + Date.now()).then(r => r.json()).then(i => {
        if (!i.maprs) return;
        const sub = document.getElementById("brandSub");
        if (sub) sub.firstChild.textContent = "MAPRS ";
        document.title = "APRS LoRa+ MAPRS";
    }).catch(() => {});
});


// ---- Archivo de satelites por WiFi (EA7JRS): el navegador lo baja de internet, lo filtra por grupos y lo sube al tracker ----
const SAT_ALL_URL = "https://raw.githubusercontent.com/EA7JRS/APRS-LoRa-Plus/satdata/sats_all.txt";
const SAT_OLD_URL = "https://raw.githubusercontent.com/EA7JRS/APRS-LoRa-Plus/satdata/sats.txt";
const SAT_GROUPS = [["s", "Space stations"], ["a", "Amateur radio"], ["c", "CubeSats"], ["n", "SatNOGS"], ["w", "Weather"], ["v", "Brightest (visual)"],
                    ["x", "Science"], ["d", "Education"], ["e", "Engineering"], ["l", "LoRa / TinyGS"], ["g", "Geostationary"]];
let satMaxBytes = 64000;

function satGroupsSet(letters) {
    const box = document.getElementById("satdata-groups");
    if (!box) return;
    box.innerHTML = "";
    SAT_GROUPS.forEach(([c, name]) => {
        const d = document.createElement("div");
        d.className = "form-check form-check-inline";
        d.innerHTML = '<input type="checkbox" class="form-check-input" id="satg-' + c + '"' + (letters.indexOf(c) >= 0 ? " checked" : "") +
                      ' /><label class="form-check-label small" for="satg-' + c + '">' + name + "</label>";
        box.appendChild(d);
        d.querySelector("input").addEventListener("change", satGroupsSave);
    });
    document.getElementById("sat.groups").value = letters;
}

function satGroupsGet() { return SAT_GROUPS.map(([c]) => c).filter(c => { const e = document.getElementById("satg-" + c); return e && e.checked; }).join(""); }
function satGroupsSave() { document.getElementById("sat.groups").value = satGroupsGet(); }

// Bloques "S|..." del archivo; quedan los de los grupos elegidos y los favoritos, hasta lo que cabe en el tracker
function satFilter(text, groups, favs, maxBytes) {
    const lines = text.split("\n");
    const head = [], blocks = [];
    let cur = null;
    lines.forEach(l => {
        if (l.startsWith("S|")) { cur = [l]; blocks.push(cur); }
        else if (cur) { if (l.length) cur.push(l); }
        else if (l.startsWith("#")) head.push(l);
    });
    const pick = b => {
        const f = b[0].split("|");
        const id = parseInt(f[1], 10);
        if (favs.has(id)) return 2;
        if (!groups) return 1;
        const g = (f[4] || "") + (f[3] === "L" ? "l" : "") + (f[3] === "G" ? "g" : "");
        return [...groups].some(c => g.indexOf(c) >= 0) ? 1 : 0;
    };
    const chosen = blocks.map(b => [pick(b), b]).filter(x => x[0] > 0);
    chosen.sort((a, b) => b[0] - a[0]);                     // los favoritos primero, por si no cabe todo
    let out = head.join("\n") + "\n", n = 0, dropped = 0;
    chosen.forEach(([, b]) => {
        const t = b.join("\n") + "\n";
        if (out.length + t.length > maxBytes) { dropped++; return; }
        out += t; n++;
    });
    return { text: out, count: n, dropped: dropped };
}

function satStatus() {
    fetch("/api/satdata?_t=" + Date.now()).then(r => r.json()).then(j => {
        satMaxBytes = j.max || satMaxBytes;
        const el = document.getElementById("satdata-status");
        if (!el) return;
        let t = j.bytes ? ((j.loaded ? j.count + " satellites, " : "") + Math.round(j.bytes / 1024) + " kB" + (j.stamp ? ", data of " + j.stamp : "")) : "No satellite file yet";
        t += " · room for " + Math.round(satMaxBytes / 1024) + " kB · " + (j.fav || 0) + " favorites";
        if (j.pending || j.state === 1) t += " · storing…";
        if (j.msg && (j.state === 2 || j.state === 3)) t += " · " + j.msg;
        el.textContent = t;
        if (j.pending || j.state === 1) setTimeout(satStatus, 1500);
    }).catch(() => {});
}

function satUpload(text, label) {
    const el = document.getElementById("satdata-status");
    const favs = new Set(document.getElementById("sat.favorites").value.split(/[^0-9]+/).filter(x => x).map(x => parseInt(x, 10)));
    const r = satFilter(text, satGroupsGet(), favs, satMaxBytes);
    if (r.count === 0) { el.textContent = "No satellite of those groups in " + label; return; }
    el.textContent = "Sending " + r.count + " satellites (" + Math.round(r.text.length / 1024) + " kB)" + (r.dropped ? ", " + r.dropped + " left out (no room)" : "") + "…";
    const fd = new FormData();
    fd.append("file", new Blob([r.text], { type: "text/plain" }), "sats.txt");
    fetch("/api/satdata", { method: "POST", body: fd }).then(x => x.json()).then(j => {
        if (!j.ok) { el.textContent = "The tracker refused the file: " + (j.msg || "?"); return; }
        setTimeout(satStatus, 1200);
    }).catch(e => { el.textContent = "Upload failed: " + e; });
}

document.addEventListener("DOMContentLoaded", () => {
    const dl = document.getElementById("satdata-download");
    if (!dl) return;
    satGroupsSet(document.getElementById("sat.groups").value || "");
    satStatus();
    dl.addEventListener("click", () => {
        const el = document.getElementById("satdata-status");
        el.textContent = "Downloading from GitHub…";
        fetch(SAT_ALL_URL, { cache: "no-store" }).then(r => { if (!r.ok) throw new Error("HTTP " + r.status); return r.text(); })
            .catch(() => fetch(SAT_OLD_URL, { cache: "no-store" }).then(r => { if (!r.ok) throw new Error("HTTP " + r.status); return r.text(); }))
            .then(t => satUpload(t, "the downloaded file"))
            .catch(e => { el.textContent = "Download failed (" + e.message + "): is there internet on this computer / phone? Use Send a file."; });
    });
    document.getElementById("satdata-file").addEventListener("change", ev => {
        const f = ev.target.files[0];
        if (!f) return;
        f.text().then(t => satUpload(t, f.name));
        ev.target.value = "";
    });
});


// ---- T-TWR: desbloqueo del rango de emision con el codigo de este equipo (EA7JRS) ----
function txUnlockShow(sa) {
    const st = document.getElementById("txul-state");
    if (!st) return;
    const un = sa.txul === true;
    st.textContent = un ? "TX range UNLOCKED (whole module band; your licence)" : (sa.txulav ? "TX locked to the amateur bands. Device " + (sa.mac || "?") : "TX locked to the amateur bands (this firmware cannot be unlocked)");
    document.getElementById("txul-code").classList.toggle("d-none", un || !sa.txulav);
    document.getElementById("txul-go").classList.toggle("d-none", un || !sa.txulav);
    document.getElementById("txul-lock").classList.toggle("d-none", !un);
}
document.addEventListener("DOMContentLoaded", () => {
    const go = document.getElementById("txul-go");
    if (!go) return;
    const send = body => fetch("/api/txunlock", { method: "POST", body: body }).then(r => r.json()).then(j => {
        document.getElementById("txul-state").textContent = j.ok ? (j.unlocked ? "TX range UNLOCKED" : "TX locked to the amateur bands") : "Refused: " + (j.msg || "?");
        if (j.ok) txUnlockShow({ txul: j.unlocked, txulav: true });
    }).catch(e => { document.getElementById("txul-state").textContent = "Error: " + e; });
    go.addEventListener("click", () => { const fd = new URLSearchParams(); fd.append("code", document.getElementById("txul-code").value.trim()); send(fd); });
    document.getElementById("txul-lock").addEventListener("click", () => { const fd = new URLSearchParams(); fd.append("lock", "1"); send(fd); });
});

// ---- Internet weather: this browser downloads OpenWeatherMap / IQAir at the tracker position and sends it to /api/wxnet ----
// Same fields as the "wxnet" command of the Android app (core/NetWeather.kt).
let netWxTimer = null;
function netWxNum(v) { return typeof v === "number" && isFinite(v) ? v : null; }
function netWxR1(v) { return v === null ? null : Math.round(v * 10) / 10; }
async function netWxGetJson(url) {
    const r = await fetch(url, { cache: "no-store" });
    let j = null;
    try { j = await r.json(); } catch (e) {}
    if (!r.ok) throw new Error((j && (j.message || (j.data && j.data.message) || j.data)) || ("HTTP " + r.status));
    return j;
}
async function netWxFetch(lat, lon, owmKey, iqKey) {
    const c = v => v.toFixed(4), out = {}, errs = [];
    let obs = 0;
    if (owmKey) {
        try {
            const w = await netWxGetJson("https://api.openweathermap.org/data/2.5/weather?lat=" + c(lat) + "&lon=" + c(lon) + "&units=metric&appid=" + encodeURIComponent(owmKey));
            const m = w.main || {}, wi = w.wind || {};
            out.src = "OWM"; out.pl = (w.name || "").slice(0, 20);
            out.t = netWxR1(netWxNum(m.temp)); out.h = netWxNum(m.humidity); out.p = netWxR1(netWxNum(m.sea_level) ?? netWxNum(m.pressure));
            out.ws = netWxR1(netWxNum(wi.speed)); out.wd = netWxNum(wi.deg); out.wg = netWxR1(netWxNum(wi.gust));
            out.cl = w.clouds ? netWxNum(w.clouds.all) : null;
            out.r = netWxR1((w.rain && netWxNum(w.rain["1h"])) ?? (w.snow && netWxNum(w.snow["1h"])) ?? null);
            out.ds = ((w.weather && w.weather[0] && w.weather[0].description) || "").slice(0, 20);
            obs = netWxNum(w.dt) || 0;
            try {
                const a = await netWxGetJson("https://api.openweathermap.org/data/2.5/air_pollution?lat=" + c(lat) + "&lon=" + c(lon) + "&appid=" + encodeURIComponent(owmKey));
                const l0 = (a.list || [])[0];
                if (l0) { out.aq = l0.main ? netWxNum(l0.main.aqi) : null; const cp = l0.components || {}; out.pm25 = netWxR1(netWxNum(cp.pm2_5)); out.pm10 = netWxR1(netWxNum(cp.pm10)); }
            } catch (e) { errs.push("OWM air: " + e.message); }
        } catch (e) { errs.push("OpenWeatherMap: " + e.message); }
    }
    if (iqKey) {
        try {
            const j = await netWxGetJson("https://api.airvisual.com/v2/nearest_city?lat=" + c(lat) + "&lon=" + c(lon) + "&key=" + encodeURIComponent(iqKey));
            if (j.status !== "success") throw new Error(j.data && j.data.message ? j.data.message : "error");
            const cur = (j.data || {}).current || {}, p = cur.pollution || {}, w = cur.weather || {};
            const pol = { p2: "PM2.5", p1: "PM10", o3: "O3", n2: "NO2", s2: "SO2", co: "CO" }[p.mainus] || (p.mainus || "");
            if (out.src) { out.src = "OWM+IQAir"; }
            else {
                out.src = "IQAir"; out.pl = (j.data.city || "").slice(0, 20);
                out.t = netWxNum(w.tp); out.h = netWxNum(w.hu); out.p = netWxNum(w.pr); out.ws = netWxR1(netWxNum(w.ws)); out.wd = netWxNum(w.wd);
                const ts = Date.parse(w.ts || p.ts || ""); if (isFinite(ts)) obs = Math.floor(ts / 1000);
            }
            out.aqus = netWxNum(p.aqius); if (pol) out.mp = pol.slice(0, 6);
        } catch (e) { errs.push("IQAir: " + e.message); }
    }
    if (!out.src) throw new Error(errs.join(" · ") || "no data");
    if (obs > 0) out.age = Math.max(0, Math.floor(Date.now() / 1000) - obs);
    Object.keys(out).forEach(k => { if (out[k] === null || out[k] === "") delete out[k]; });
    return { data: out, errs };
}
function netWxShow(d) {
    const el = document.getElementById("netWx.data");
    if (!el) return;
    if (!d || !d.src) { el.textContent = "The tracker has no internet weather now."; return; }
    const parts = [];
    if (d.t !== undefined) parts.push(d.t.toFixed(1) + " \u00b0C");
    if (d.h !== undefined) parts.push(Math.round(d.h) + " %");
    if (d.p !== undefined) parts.push(d.p.toFixed(1) + " hPa" + (d.d3 !== undefined ? " (" + (d.d3 > 0 ? "+" : "") + d.d3.toFixed(1) + " in 3 h)" : ""));
    if (d.ws !== undefined) parts.push("wind " + Math.round(d.ws * 3.6) + " km/h" + (d.wd !== undefined ? " from " + d.wd + "\u00b0" : "") + (d.wg !== undefined ? ", gusts " + Math.round(d.wg * 3.6) : ""));
    if (d.cl !== undefined) parts.push("clouds " + d.cl + " %");
    if (d.r !== undefined) parts.push(d.r + " mm/h");
    if (d.aqus !== undefined) parts.push("US AQI " + d.aqus + (d.mp ? " " + d.mp : ""));
    else if (d.aq !== undefined) parts.push("AQI " + d.aq + "/5");
    if (d.pm25 !== undefined) parts.push("PM2.5 " + Math.round(d.pm25));
    el.innerHTML = "<strong>" + fwEsc(d.src) + (d.pl ? " &middot; " + fwEsc(d.pl) : "") + "</strong>"
        + (d.age !== undefined ? " <span class='text-muted'>(" + Math.round(d.age / 60) + " min old)</span>" : "") + "<br>" + fwEsc(parts.join(" \u00b7 "))
        + (d.fc ? "<br>Forecast on the tracker: <strong>" + fwEsc(d.fc) + "</strong>" : "");
}
async function netWxRefreshView() {
    try { const d = await (await fetch("/api/wxnet?_t=" + Date.now())).json(); netWxShow(d); return d; } catch (e) { return null; }
}
async function netWxUpdate(manual) {
    const st = document.getElementById("netWx.status");
    const owm = document.getElementById("netWx.owmKey").value.trim(), iq = document.getElementById("netWx.iqairKey").value.trim();
    if (!owm && !iq) { if (manual) st.textContent = "Enter an OpenWeatherMap and / or IQAir key."; return; }
    const cur = await netWxRefreshView();
    if (!cur || !isFinite(cur.lat) || !isFinite(cur.lon)) { st.textContent = "The tracker has no position yet (GPS)."; return; }
    st.textContent = "Downloading\u2026";
    try {
        const r = await netWxFetch(cur.lat, cur.lon, owm, iq);
        const body = new URLSearchParams(); body.set("d", JSON.stringify(r.data));
        const s = await fetch("/api/wxnet", { method: "POST", body });
        st.textContent = s.ok ? "Sent to the tracker " + new Date().toLocaleTimeString() + (r.errs.length ? " (" + r.errs.join(" \u00b7 ") + ")" : "") : "The tracker did not take it";
        await netWxRefreshView();
    } catch (e) {
        st.textContent = (e instanceof TypeError ? "No internet from this browser (or blocked by it): " : "") + e.message;
    }
}
function netWxSchedule() {
    if (netWxTimer) { clearInterval(netWxTimer); netWxTimer = null; }
    netWxRefreshView();
    if (!document.getElementById("netWx.on").checked) return;
    const min = Math.max(10, parseInt(document.getElementById("netWx.minutes").value, 10) || 15);
    netWxUpdate(false);
    netWxTimer = setInterval(() => netWxUpdate(false), min * 60000);
}
document.getElementById("netWx.update").addEventListener("click", () => netWxUpdate(true));
document.getElementById("netWx.on").addEventListener("change", netWxSchedule);
document.getElementById("netWx.show").addEventListener("change", e => {
    ["netWx.owmKey", "netWx.iqairKey"].forEach(id => document.getElementById(id).type = e.target.checked ? "text" : "password");
});

// ======================= Configuration check (Manuel - EA7JRS) =======================
// Cross-field and good-practice checks run before saving, on top of the ranges the firmware already enforces
// (clampOutOfRangeInputs). Same idea as wx3cfg for the WX3in1. CFG_CHECK BEGIN / END delimit the pure rules,
// which tools/test_cfg_check.js runs with Node.
// ---- CFG_CHECK BEGIN ----
const CFG_CALL_RE  = /^(?=[A-Z0-9]*[0-9])(?=[A-Z0-9]*[A-Z])[A-Z0-9]{3,6}(-([0-9]|1[0-5]))?$/;
const CFG_ALIAS_RE = /^[A-Z0-9]{1,6}(-([0-9]|1[0-5]))?$/;
const CFG_LORA_STD = { freq: 433775000, sf: 12, bw: 125000, cr: 5 };   // LoRa APRS on 433.775 MHz

// Hops requested by a path: WIDEn-N asks for N more; any other alias or callsign counts one
function cfgPathHops(path) {
    let hops = 0, worstN = 0;
    for (const t of path) {
        const m = /^WIDE([1-7])-([0-7])$/.exec(t);
        if (m) { hops += parseInt(m[2], 10); worstN = Math.max(worstN, parseInt(m[1], 10)); }
        else hops += 1;
    }
    return { hops, worstN };
}

// v: values read from the form (cfgCollect). Returns { findings: [...], passed: [...] }.
// finding: { id, sev: "error" | "warn" | "info", section, where, title, why, fix?: { label, field, value | random } }
function cfgRules(v, channels, inBand) {
    const out = [], passed = [];
    const add = (f) => out.push(f);
    const pass = (name, before) => { if (out.length === before) passed.push(name); };

    // Callsigns of the beacon profiles
    let n0 = out.length;
    const nocall = v.beacons.filter((b) => (b.callsign || "").trim().toUpperCase().startsWith("NOCALL")).map((b) => b.i + 1);
    if (nocall.length) add({ id: "nocall", sev: "error", section: "sec-beaconing",
        where: "Beaconing · Beacon" + (nocall.length > 1 ? "s " : " ") + nocall.join(", "),
        title: nocall.length > 1 ? nocall.length + " beacon profiles still use NOCALL" : "Callsign is still NOCALL",
        why: "The tracker does not transmit with a NOCALL callsign. Enter your callsign and SSID, for example EA7XXX-7." });
    v.beacons.forEach((b) => {
        const call = (b.callsign || "").trim().toUpperCase();
        const where = "Beaconing · Beacon " + (b.i + 1);
        if (call.startsWith("NOCALL")) return;
        if (!CFG_CALL_RE.test(call)) add({ id: "call" + b.i, sev: "error", section: "sec-beaconing", where,
            title: "\"" + call + "\" is not a valid callsign",
            why: "3 to 6 letters and digits (at least one of each) and an optional SSID from -0 to -15." });
    });
    pass("Callsigns of the beacon profiles", n0);

    // Path
    n0 = out.length;
    const path = (v.path || "").toUpperCase().split(",").map((t) => t.trim()).filter((t) => t !== "");
    const bad = path.find((t) => !CFG_ALIAS_RE.test(t) || (/^WIDE\d-\d$/.test(t) && +t[6] > +t[4]));
    if (bad) {
        add({ id: "path", sev: "error", section: "sec-beaconing", where: "Beaconing · Path",
            title: "\"" + bad + "\" is not a valid path element",
            why: "Use aliases such as WIDE1-1 or WIDE2-1 separated by commas. In WIDEn-N, N cannot be greater than n." });
    } else {
        const h = cfgPathHops(path);
        if (h.hops > 2 || h.worstN > 2) add({ id: "path", sev: "warn", section: "sec-beaconing", where: "Beaconing · Path",
            title: "Path " + path.join(",") + " asks for " + h.hops + " hop" + (h.hops === 1 ? "" : "s"),
            why: "On LoRa a tracker normally needs WIDE1-1 only: every extra hop repeats the packet on a slow, shared channel.",
            fix: { label: "Set WIDE1-1", field: "path", value: "WIDE1-1" } });
    }
    pass("Path", n0);

    // LoRa profiles: amateur band, IARU channel, LoRa APRS settings on 433.775
    n0 = out.length;
    let nStd = out.length;
    v.loras.forEach((l) => {
        if (l.ais || !(l.freq > 0)) return;
        const where = "Transmission mode · LoRa profile " + (l.i + 1);
        const mhz = (l.freq / 1e6).toFixed(3);
        if (!inBand(l.region, l.freq)) {
            add({ id: "freq" + l.i, sev: "warn", section: "sec-lora", where,
                title: mhz + " MHz is outside the amateur band of IARU Region " + l.region,
                why: "Do not select this profile there. If it is meant for another region, set that region on the profile; if not, choose a channel of your band plan (national rules always prevail)." });
            return;
        }
        if (l.region === 1 && !channels.some((c) => Math.abs(c * 1e6 - l.freq) < 1000)) {
            add({ id: "freq" + l.i, sev: "warn", section: "sec-lora", where,
                title: mhz + " MHz is not an IARU Region 1 digital channel",
                why: "LoRa APRS uses 433.775 MHz unless your local network says otherwise.",
                fix: { label: "Use 433.775 MHz", field: "lora." + l.i + ".frequency", value: String(CFG_LORA_STD.freq) } });
        }
        if (Math.abs(l.freq - CFG_LORA_STD.freq) < 1000 && (l.sf !== CFG_LORA_STD.sf || l.bw !== CFG_LORA_STD.bw || l.cr !== CFG_LORA_STD.cr)) {
            add({ id: "std" + l.i, sev: "info", section: "sec-lora", where,
                title: "SF" + l.sf + " / " + (l.bw / 1000) + " kHz / CR 4/" + l.cr + " on 433.775 MHz",
                why: "Only stations with the same settings decode it. The LoRa APRS network on 433.775 uses SF12, 125 kHz, CR 4/5." });
        }
    });
    pass("LoRa frequencies within the IARU band plan", n0);

    // WiFi AP password (WPA2: 8 to 63 characters)
    n0 = out.length;
    const ap = v.wifiApPassword || "";
    if (ap === "1234567890") add({ id: "ap", sev: "error", section: "sec-connectivity", where: "Connectivity · WiFi AP",
        title: "WiFi AP password is the factory default 1234567890",
        why: "Anyone within range can open this WebUI and change the configuration.",
        fix: { label: "Generate password", field: "wifiAP.password", random: "password" } });
    else if (ap.length > 0 && ap.length < 8) add({ id: "ap", sev: "error", section: "sec-connectivity", where: "Connectivity · WiFi AP",
        title: "WiFi AP password has " + ap.length + " characters",
        why: "WPA2 needs at least 8: with a shorter one the access point does not start.",
        fix: { label: "Generate password", field: "wifiAP.password", random: "password" } });
    else if (ap.length === 0) add({ id: "ap", sev: "warn", section: "sec-connectivity", where: "Connectivity · WiFi AP",
        title: "WiFi AP without password",
        why: "The access point is open: anyone within range can open this WebUI.",
        fix: { label: "Generate password", field: "wifiAP.password", random: "password" } });
    pass("WiFi AP password", n0);

    // Bluetooth
    n0 = out.length;
    if (v.bt.active && v.bt.ble && v.bt.pin === "123456") add({ id: "pin", sev: "warn", section: "sec-connectivity", where: "Connectivity · Bluetooth",
        title: "Control PIN is the factory default 123456",
        why: "Anyone nearby with the APRS LoRa+ app could control the tracker. Enter the new PIN in the app after saving.",
        fix: { label: "Generate PIN", field: "bluetooth.controlPin", random: "pin" } });
    pass("Bluetooth control PIN", n0);

    // KISS links
    n0 = out.length;
    if (v.bt.active && v.bt.kiss && v.kissNet.enabled) add({ id: "kiss", sev: "warn", section: "sec-connectivity", where: "Connectivity · Bluetooth + KISS over WiFi",
        title: "Bluetooth KISS and KISS over WiFi (TCP " + v.kissNet.port + ") are both on",
        why: "Two apps connected at the same time (for example APRSdroid by Bluetooth and S.A.T.-APRS+ by WiFi) will both transmit. Keep one KISS link active." });
    if (v.kissNet.enabled && !v.kissNet.allowed.trim()) add({ id: "kissopen", sev: "warn", section: "sec-connectivity", where: "Connectivity · KISS over WiFi",
        title: "KISS over WiFi accepts any address",
        why: "There is no password: anyone on the network can transmit with your callsign. Add your computer or network to Allowed addresses (e.g. 192.168.1.)." });
    pass("KISS links", n0);

    return { findings: out, passed };
}
// ---- CFG_CHECK END ----

let cfgLast = { findings: [], passed: [] };
let cfgFixed = {};                      // id -> text shown after a safe fix
let cfgSaveAnyway = false;
let cfgFilter = "all";

function cfgVal(name) { const e = document.getElementById(name); return e ? e.value : ""; }
function cfgChecked(name) { const e = document.getElementById(name); return !!(e && e.checked); }

function cfgCollect() {
    const beacons = [], loras = [];
    document.querySelectorAll('#beacon-settings input[name$=".callsign"]').forEach((e) => {
        const m = /^beacons\.(\d+)\.callsign$/.exec(e.name);
        if (m && !e.closest(".d-none")) beacons.push({ i: +m[1], callsign: e.value });
    });
    document.querySelectorAll('#lora-settings input[name$=".frequency"]').forEach((e) => {
        const m = /^lora\.(\d+)\.frequency$/.exec(e.name);
        if (!m) return;
        const i = +m[1], reg = document.getElementById("lora." + i + ".iaruRegion");
        loras.push({ i, ais: !reg, region: reg ? +reg.value : 1, freq: +e.value,
                     sf: +cfgVal("lora." + i + ".spreadingFactor"), bw: +cfgVal("lora." + i + ".signalBandwidth"), cr: +cfgVal("lora." + i + ".codingRate4") });
    });
    return {
        beacons, loras,
        path: cfgVal("path"),
        wifiApPassword: cfgVal("wifiAP.password"),
        bt: { active: cfgChecked("bluetooth.active"), ble: cfgVal("bluetooth.useBLE") === "1", kiss: cfgVal("bluetooth.useKISS") === "1", pin: cfgVal("bluetooth.controlPin") },
        kissNet: { enabled: cfgChecked("kissNet.enabled"), allowed: cfgVal("kissNet.allowed"), port: cfgVal("kissNet.tcpPort") || "8001" }
    };
}

function cfgRandom(kind) {
    const a = new Uint32Array(12);
    (window.crypto || window.msCrypto).getRandomValues(a);
    if (kind === "pin") return String(100000 + (a[0] % 900000));
    const abc = "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789";
    return Array.from(a, (x) => abc[x % abc.length]).join("");
}

function cfgApplyFix(f) {
    const el = document.getElementById(f.fix.field);
    if (!el) return;
    const value = f.fix.random ? cfgRandom(f.fix.random) : f.fix.value;
    el.value = value;
    if (f.fix.random === "password") el.type = "text";          // the new password must be seen to be written down
    el.dispatchEvent(new Event("input", { bubbles: true }));
    el.dispatchEvent(new Event("change", { bubbles: true }));
    cfgFixed[f.id] = f.fix.random === "password" ? "New password: " + value + " — write it down before saving."
                   : f.fix.random === "pin" ? "New PIN: " + value + " — enter it in the app after saving."
                   : f.fix.label.replace(/^Set |^Use /, "Set to ") + ".";
}

function cfgEsc(t) { return String(t).replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c])); }

function cfgCheckRun() {
    const box = document.getElementById("cfg-list");
    if (!box) return cfgLast;
    const r = cfgRules(cfgCollect(), IARU_CHANNELS[1].map((c) => c[1]), (reg, hz) => iaruCheckFrequency(reg, hz));
    // a fixed item stays listed as fixed until it fails again for another reason
    Object.keys(cfgFixed).forEach((id) => { if (r.findings.some((f) => f.id === id)) delete cfgFixed[id]; });
    cfgLast = r;
    const errors = r.findings.filter((f) => f.sev === "error").length;
    const warns  = r.findings.filter((f) => f.sev === "warn").length;
    document.getElementById("cfg-n-err").textContent  = errors;
    document.getElementById("cfg-n-warn").textContent = warns;
    document.getElementById("cfg-n-ok").textContent   = r.passed.length;
    const badge = document.getElementById("cfgBadge");
    badge.textContent = errors + warns;
    badge.className = "badge cfg-pill ms-auto " + (errors ? "text-bg-danger" : "text-bg-warning") + (errors + warns ? "" : " d-none");
    const saveBadge = document.getElementById("cfgSaveBadge");
    saveBadge.textContent = errors;
    saveBadge.classList.toggle("d-none", !errors);

    const filters = [["all", "All", r.findings.length], ["error", "Errors", errors], ["warn", "Warnings", warns]];
    document.getElementById("cfg-filters").innerHTML = filters.map(([k, label, n]) =>
        `<button type="button" class="btn btn-sm cfg-filter${cfgFilter === k ? " on" : ""}" data-cfg-filter="${k}" aria-pressed="${cfgFilter === k}">${label} (${n})</button>`).join("");
    const fixable = r.findings.filter((f) => f.fix);
    const fixAll = document.getElementById("cfg-fixall");
    fixAll.disabled = !fixable.length;
    fixAll.textContent = fixable.length ? "Apply safe fixes (" + fixable.length + ")" : "No safe fixes left";

    const SEV = { error: ["danger", "Error"], warn: ["warning", "Warning"], info: ["info", "Note"] };
    const shown = r.findings.filter((f) => cfgFilter === "all" || f.sev === cfgFilter);
    const items = shown.map((f) => {
        const [cls, label] = SEV[f.sev];
        const link = document.querySelector('.side-link[data-target="' + f.section + '"] .label');
        return `<li class="cfg-item cfg-${f.sev}">
            <div><span class="badge text-bg-${cls}">${label}</span> <small>${cfgEsc(f.where)}</small></div>
            <div class="fw-semibold">${cfgEsc(f.title)}</div>
            <div class="cfg-why">${cfgEsc(f.why)}</div>
            <div class="cfg-actions">
                ${f.fix ? `<button type="button" class="btn btn-sm btn-outline-danger" data-cfg-fix="${f.id}">${cfgEsc(f.fix.label)}</button>` : ""}
                <button type="button" class="btn btn-sm cfg-link" data-cfg-goto="${f.section}">Go to ${cfgEsc(link ? link.textContent : "section")}</button>
            </div></li>`;
    });
    if (cfgFilter === "all") Object.keys(cfgFixed).forEach((id) => {
        items.push(`<li class="cfg-item cfg-fixed"><div><span class="badge text-bg-success">Fixed</span></div><div class="cfg-why">${cfgEsc(cfgFixed[id])} Save to keep it.</div></li>`);
    });
    box.innerHTML = items.length ? items.join("") : '<li class="cfg-item cfg-fixed"><span class="badge text-bg-success">OK</span> Nothing to review.</li>';
    document.getElementById("cfg-passed").innerHTML = r.passed.map((p) => `<li>&#10003; ${cfgEsc(p)}</li>`).join("");
    document.getElementById("cfg-passed-toggle").textContent = (document.getElementById("cfg-passed").hidden ? "Show " : "Hide ") + r.passed.length + " passed checks";
    return r;
}

// Save: with errors and "Check before every Save" on, open the check instead of saving (once "Save anyway" is pressed it goes through)
function cfgCheckAllowSave() {
    const r = cfgCheckRun();
    let on = true;
    try { on = localStorage.getItem("cfgCheckOnSave") !== "0"; } catch (e) {}
    if (!on || cfgSaveAnyway) { cfgSaveAnyway = false; return true; }
    const errors = r.findings.filter((f) => f.sev === "error").length;
    if (!errors) return true;
    document.querySelector('.side-link[data-target="sec-check"]').click();
    document.getElementById("cfg-saveanyway").classList.remove("d-none");
    showToast("Configuration check: " + errors + " error" + (errors > 1 ? "s" : "") + " to fix before saving.<br><small>Or press <b>Save anyway</b>.</small>");
    return false;
}

(function cfgWire() {
    const sec = document.getElementById("sec-check");
    if (!sec) return;
    const onSave = document.getElementById("cfg-onsave");
    try { onSave.checked = localStorage.getItem("cfgCheckOnSave") !== "0"; } catch (e) {}
    onSave.addEventListener("change", () => { try { localStorage.setItem("cfgCheckOnSave", onSave.checked ? "1" : "0"); } catch (e) {} });
    sec.addEventListener("click", (e) => {
        const b = e.target.closest("button");
        if (!b) return;
        if (b.dataset.cfgFilter) { cfgFilter = b.dataset.cfgFilter; cfgCheckRun(); }
        else if (b.dataset.cfgFix) { const f = cfgLast.findings.find((x) => x.id === b.dataset.cfgFix); if (f) { cfgApplyFix(f); cfgCheckRun(); } }
        else if (b.dataset.cfgGoto) document.querySelector('.side-link[data-target="' + b.dataset.cfgGoto + '"]').click();
        else if (b.id === "cfg-fixall") { cfgLast.findings.filter((f) => f.fix).forEach(cfgApplyFix); cfgCheckRun(); }
        else if (b.id === "cfg-passed-toggle") { const l = document.getElementById("cfg-passed"); l.hidden = !l.hidden; b.setAttribute("aria-expanded", String(!l.hidden)); cfgCheckRun(); }
        else if (b.id === "cfg-saveanyway") { cfgSaveAnyway = true; form.requestSubmit ? form.requestSubmit() : form.dispatchEvent(new Event("submit", { cancelable: true })); }
    });
    let t = 0;
    const later = () => { clearTimeout(t); t = setTimeout(cfgCheckRun, 400); };
    document.getElementById("configuration").addEventListener("input", (e) => { if (!sec.contains(e.target)) later(); });
    document.getElementById("configuration").addEventListener("change", (e) => { if (!sec.contains(e.target)) later(); });
    document.querySelector('.side-link[data-target="sec-check"]').addEventListener("click", cfgCheckRun);
})();
