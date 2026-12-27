#!/usr/bin/env bash
# Copyright (C) 2026 Manuel - EA7JRS
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Copia el lector APRS comun (lib/aprs_core) y sus vectores (tools/aprs.tsv) de EA7JRS/aprs-core. No se editan aqui:
# se cambian alli y se vuelven a copiar. lib/aprs_core/src/ax25.h es propio del tracker y no se toca.
# Uso: tools/sync_aprs_core.sh <checkout de aprs-core>
set -euo pipefail
SRC=${1:?uso: tools/sync_aprs_core.sh <checkout de aprs-core>}
RAIZ=$(cd "$(dirname "$0")/.." && pwd)
[ -f "$SRC/src/aprs_fmt.c" ] || { echo "no encuentro $SRC/src/aprs_fmt.c"; exit 1; }
cp "$SRC"/src/{aprs_fmt.c,aprs_fmt.h,aprs_symnames.h,mini.h} "$RAIZ/lib/aprs_core/src/"
cp "$SRC/vectors/aprs.tsv" "$RAIZ/tools/aprs.tsv"
# Las reglas de estacion (indicativo, ruta): el C para el firmware y sus casos, que tambien pasa la WebUI (tools/test_cfg_check.js)
cp "$SRC"/src/{aprs_rules.c,aprs_rules.h} "$RAIZ/lib/aprs_core/src/"
cp "$SRC/vectors/rules.tsv" "$RAIZ/tools/rules.tsv"
sed 's#"../src/aprs_rules.h"#"aprs_rules.h"#' "$SRC/test/rules_test.c" > "$RAIZ/tools/rules_test.c"
# El manipulador yambico comun (el de la DM-32 y la RT-880G) y su prueba
cp "$SRC"/src/{cwkeyer.c,cwkeyer.h} "$RAIZ/lib/aprs_core/src/"
sed 's#"../src/cwkeyer.h"#"cwkeyer.h"#' "$SRC/test/cwkeyer_test.c" > "$RAIZ/tools/cwkeyer_test.c"
rev=$(git -C "$SRC" rev-parse --short HEAD 2>/dev/null || echo "?")
printf 'Copia de EA7JRS/aprs-core, commit %s, con tools/sync_aprs_core.sh. No editar aqui (salvo src/ax25.h, propio del tracker).\n' "$rev" > "$RAIZ/lib/aprs_core/ORIGEN.txt"
echo "lib/aprs_core copiado de aprs-core ($rev)"
