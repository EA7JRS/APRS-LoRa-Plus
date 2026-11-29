# Pantalla MORSE (CW)

Página **MORSE** (solo existe en el modo MORSE, ver `MODOS.md`), justo después de MESSAGES. La pantalla muestra el **texto decodificado** de lo que manipulas y de las macros enviadas (las enviadas llevan `>` delante), la letra en curso en puntos y rayas y el tipo/velocidad del manipulador (KEY, IA, IB + WPM).

## Macros (submenú)
Pulsación larga abre el submenú: **1–5** envían el mensaje CW correspondiente, **Clear text** borra la pantalla, **Back** cierra. Se envía una portadora continua del SX1262/SX1268 manipulada todo/nada (A1A) en la frecuencia y potencia del perfil LoRa activo; con un receptor en CW/SSB se oye el tono. El botón aborta. El resto del Tracker queda en pausa mientras dura el mensaje.

## Manipulador en jack de 3,5 mm
Define los pines en la WebUI (LoRa → CW / Morse): punta = *Key / dit GPIO*, anillo = *Dah GPIO*, malla = GND. Los pines son entradas con pull‑up (contacto a masa); usa GPIO libres de tu placa (−1 = sin manipulador).
- **Straight key** (vertical): solo punta. Decodificador adaptativo (el WPM configurado debe estar cerca del tuyo).
- **Iambic A / B**: punta = punto, anillo = raya, con memoria de paletas; *Swap paddles* para zurdos. El keyer usa el WPM configurado.
- *Key the RF carrier*: el manipulador emite la portadora RF en directo. *Sidetone*: tono de 700 Hz en el zumbador (necesita el zumbador activado); suena con el manipulador, las macros (a mano y con el teclado FH-2), el entrenador y el mando remoto, no con la baliza autónoma.
- Con la página MORSE abierta, al pulsar el manipulador comienza una sesión de manipulación que termina a los 2,5 s sin actividad (o con el botón); durante ella el bucle principal queda en pausa y la pantalla solo se redibuja con el manipulador en reposo.

## Escucha CW por RF (decodificación de señales recibidas)
Submenú → **Listen CW (RF)**. El chip pasa a FSK de banda estrecha (4,8 kHz) en la frecuencia del perfil activo y se lee el **RSSI instantáneo** a ~1 kHz. Un detector de envolvente con umbral adaptativo (suelo de ruido, pico y histéresis) convierte el nivel en pulsos, y el decodificador adaptativo los pasa a texto en la pantalla MORSE (cabecera `RX <wpm>`). La primera línea muestra el **S-meter** (convención VHF/UHF de la IARU: S9 = −93 dBm, 6 dB por punto; por encima S9+10, +20…), el nivel en dBm y la relación señal/ruido. El **squelch** (OFF, −120 … −70 dBm en pasos de 5; en la WebUI cualquier valor de −130 a 0) silencia lo que queda por debajo, con histéresis de 3 dB. En el tracker: pulsación corta = siguiente squelch, pulsación larga (0,7 s) = salir y restaurar el modem del perfil; también en el submenú (*CW squelch*).
- Pensado para portadora manipulada (A1A) dentro de ±2 kHz de la frecuencia del perfil. No es un demodulador de audio: no sustituye a un receptor de CW con filtro de audio.
- Hace falta al menos ~6 dB entre portadora y ruido; con señales débiles o QSB fuerte decodifica mal.
- Mientras escucha, el Tracker queda en pausa (sin recepción LoRa APRS ni balizas), como en la manipulación.

## Baliza CW autónoma
En la WebUI: *CW beacon every (min)* (0 = desactivada, máx. 240) y *CW beacon text* con `{CALL}` (indicativo sin SSID), `{LOC}` (locator de 6 caracteres, vacío si no hay fix GPS) y `{VBAT}` (voltios de batería con 1 decimal, vacío si no hay batería). Ejemplo por defecto: `DE {CALL}/B {LOC} V{VBAT}` → `DE EA7JRS/B IM77AJ V4.1`. En modo MORSE, si el intervalo es > 0 la baliza se activa sola y emite a los 10 s del arranque y después cada intervalo, en la frecuencia y potencia del perfil activo, a la velocidad WPM general. El submenú tiene **CW beacon: ON/OFF** para activarla o pararla a mano (sin intervalo configurado usa 10 min). El botón aborta la emisión en curso; la siguiente sale en su hora. Mientras emite, el Tracker está en pausa. No hay sueño profundo entre balizas: la placa permanece despierta en modo MORSE (el consumo es el del Tracker en reposo).

**Rayas de potencia escalonada** (*Stepped-power dashes after the beacon text*, apagadas de serie; solo SX1262/SX1268): como las balizas del IBP, tras el texto la baliza emite 2, 3 o 4 rayas de 1 s, cada una 10 dB por debajo de la anterior (P, P − 10, P − 20, P − 30 dB; nunca por debajo de −9 dBm). Quien la escucha sabe con qué margen llega según cuántas rayas distingue. La primera sale a la potencia del perfil *CW Beacon*; el botón aborta igual que durante el texto.

## Trainer (aprendizaje, método Koch)
Dos modos en el submenú. No emiten RF: usan el zumbador y el manipulador. En la WebUI se ajustan el **nivel Koch** (2–41, orden LCWO: K M R S U A P T L O W I . N J E F 0 Y , V G 5 / Q 9 Z H 3 8 B ? 4 2 7 C 1 D 6 X) y la **velocidad de espacios Farnsworth** (0 = sin Farnsworth); la velocidad de los caracteres es el WPM general.
- **Trainer: listen** (necesita el zumbador activado): suena un grupo de 5 caracteres aleatorios del nivel, la pantalla muestra `?????`, a los 1,5 s se revela el grupo y a los 3 s empieza el siguiente. Una pulsación del botón sale y muestra cuántos grupos has hecho.
- **Trainer: keying** (necesita el GPIO del manipulador): se muestra un carácter grande y su código; lo tecleas, el decodificador lo lee y se indica OK o lo que tecleaste. Arriba a la derecha, aciertos/intentos. Una pulsación del botón sale y muestra la puntuación.

## Límites
- Solo SX1262/SX1268 para emitir (la T‑Beam S3 Supreme lo es). Sin SX126x se puede decodificar y ver el sidetone, pero no emitir.
- Temporización PARIS, keyer y decodificador comprobados en PC; probado con manipulador real (vertical e iambico).
- Solo existe en el modo MORSE, que tiene esta única pantalla (sin barra de iconos).

## Pantalla CW BEACON (5.2.11)
En modo MORSE hay una segunda pantalla dedicada a la baliza (indicativo, WPM, potencia, frecuencia e intervalo, texto expandido, estado/cuenta atrás y contador de enviadas). Submenú: Beacon ON/OFF, Send now, Change mode, Back.

## Teclado Yaesu FH-2 (mensajes con las teclas 1–5)
El FH-2 es un teclado de 12 teclas con una escalera de resistencias: cada tecla pone una resistencia distinta entre dos contactos del conector. El Tracker lo lee con un pin ADC.
- **Conexión:** el teclado entre el pin elegido y GND, y una resistencia de **10 kΩ** del pin a 3V3. Usa un pin del ADC1 (ESP32-S3: GPIO 1–10; ESP32 clásica: GPIO 32–39; ESP32-C3: GPIO 0–4) que no use ya tu placa. El ADC2 no vale: no funciona con el WiFi encendido. Comprueba en tu placa que el pin esté libre.
- **Configuración (WebUI → LoRa → CW / Morse → FH-2 keypad):** escribe el GPIO, guarda, pulsa una tecla y, **sin soltarla**, pulsa su botón *Read* (se muestra también la lectura en directo). Repite con las teclas 1–5 y guarda de nuevo. No hace falta conocer las resistencias exactas.
- **Uso:** con la página MORSE abierta, las teclas **1–5** envían los mensajes CW 1–5 (como en el submenú) y el botón del Tracker aborta el envío. Una pulsación = un envío; hay que soltar la tecla para repetir. El resto de teclas no hacen nada de momento.
- Probado con el teclado real. Los mensajes salen por RF como portadora A1A: la responsabilidad de la transmisión es tuya.

