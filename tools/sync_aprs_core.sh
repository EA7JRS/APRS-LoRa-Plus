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
rev=$(git -C "$SRC" rev-parse --short HEAD 2>/dev/null || echo "?")
printf 'Copia de EA7JRS/aprs-core, commit %s, con tools/sync_aprs_core.sh. No editar aqui (salvo src/ax25.h, propio del tracker).\n' "$rev" > "$RAIZ/lib/aprs_core/ORIGEN.txt"
echo "lib/aprs_core copiado de aprs-core ($rev)"
