#!/usr/bin/env python3
# Copyright (C) 2026 Manuel - EA7JRS
# SPDX-License-Identifier: GPL-3.0-or-later
"""Pone en el sitemap la fecha real de cada pagina: la del ultimo commit que la toco.

Uso: tools/sitemap_dates.py <sitemap.xml> [revision]   (revision: HEAD si se omite)
Necesita el historial completo: con un clon superficial avisa y no cambia nada.
"""
import re
import subprocess
import sys

BASE = "https://aprsloraplus.com/"


def source(url):
    """Archivo del repositorio que da la pagina de esa direccion."""
    path = url[len(BASE):]
    if path == "install/":
        return "web/index.html"
    if path == "privacy.html":
        return "web/privacy.html"
    return "web/home/" + path + ("index.html" if path == "" or path.endswith("/") else "")


def git(*args):
    return subprocess.run(["git", *args], check=True, capture_output=True, text=True).stdout.strip()


def main():
    sitemap, rev = sys.argv[1], (sys.argv[2] if len(sys.argv) > 2 else "HEAD")
    if git("rev-parse", "--is-shallow-repository") == "true":
        print("::warning::Clon superficial: el sitemap se queda con sus fechas")
        return
    with open(sitemap, encoding="utf-8") as f:
        text = f.read()

    def fix(m):
        src = source(m[2])
        date = git("log", "-1", "--format=%cs", rev, "--", src)
        if not date:
            print(f"::warning::{m[2]}: sin historial de {src}, se queda con su fecha")
            return m[0]
        print(f"{date}  {m[2]}")
        return m[1] + m[2] + m[3] + date + m[5]

    text = re.sub(r"(<loc>)(" + re.escape(BASE) + r"[^<]*)(</loc>\s*<lastmod>)([^<]*)(</lastmod>)", fix, text)
    with open(sitemap, "w", encoding="utf-8") as f:
        f.write(text)


if __name__ == "__main__":
    main()
