# APRS LoRa+ tracker 5.5.15

Selección de la velocidad APRS FSK (9600 / 4800) **desde la pantalla del equipo**, respeto de **432,500 MHz** como
frecuencia APRS FSK de 70 cm en IARU R1, WSPR con la calibración de frecuencia de serie, y la escucha de CW lenta más
robusta.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio en el PC. **Nada de esta versión se ha
> probado en una placa ni en el aire.** La frecuencia hay que verla con un receptor SDR calibrado.

## APRS FSK 9600 / 4800 desde el propio equipo

Hasta ahora la velocidad FSK (9600 G3RUH / 4800 compatible con la DM-32 — WAVE-X+) sólo se cambiaba por la WebUI. Ahora,
con el modo **APRS FSK** activo, en el submenú de la pantalla principal aparece **FSK rate**, que alterna 9600 ⟷ 4800:

- Aplica la desviación estándar de cada una (±3 kHz para 9600, ±1,2 kHz para 4800), guarda y reinicia la escucha; afecta
  a emisión y recepción a la vez.
- **La frecuencia no cambia**: sigue siendo la del plan de bandas del perfil. La fila de estado muestra la velocidad en
  uso (`G3RUH 9.6k dev3.0k` / `G3RUH 4.8k dev1.2k`).
- Sólo en las placas con SX126x (LoRa+FSK); la T-TWR (SA868) no lo muestra.

En la WebUI, al cambiar la velocidad del perfil FSK se autocompleta la desviación estándar (editable).

## 432,500 MHz es la frecuencia APRS FSK de IARU R1

Verificado contra el plan de bandas IARU R1 de 70 cm (VGC Novi Sad 2020), que indica **432,500 «New APRS frequency»** y
el segmento de **balizas exclusivas en 432,400–432,490**:

- Los perfiles de R1 arrancan con la frecuencia FSK en **432,500** (de fábrica y al cargar una configuración antigua sin
  frecuencia FSK propia); fuera de R1 se mantiene la del perfil LoRa.
- El aviso del plan de bandas ya no marca 432,500 como segmento de balizas (el segmento es 432,400–432,490).
- La región IARU automática usa 432,500 como canal FSK por defecto de R1.

## WSPR usa la calibración del oscilador de serie

WSPR arrancaba sin ninguna corrección de frecuencia, así que quedaba desviado por el error del oscilador (como le pasaba
al APRS FSK). Ahora usa de serie la **calibración global en ppm** (*WebUI > Frequency calibration*), como el resto de
modos. Un operador de WSPR puede seguir midiendo su frecuencia aparte.

## Escucha de CW lenta más robusta

La escucha de CW fallaba con señal débil a velocidades bajas (a 12 WPM y 5 dB sobre el ruido, el banco daba muchos
caracteres falsos en los huecos largos). Dos cambios conservadores, medidos con `tools/cw_rx_bench.cpp` y sin tocar las
velocidades medias ni altas:

- El pico de la envolvente decae más despacio en CW lento, para que el umbral no baje en las pausas largas.
- El decodificador descarta los elementos más cortos que 1/3 de punto (ningún punto real lo es).

| 12 WPM a 5 dB sobre el ruido | 5.5.14 | 5.5.15 |
|---|---|---|
| Errores por cada 100 caracteres | 124 | 32 |
| Media de los cinco casos | 5,9 | 3,4 |

Sin falsos en 2 minutos de ruido. Sigue flojo con desvanecimiento por debajo de 8 dB.

## Actualizar

Instalador web por USB o, desde la app Android, por Bluetooth. La configuración se conserva.
