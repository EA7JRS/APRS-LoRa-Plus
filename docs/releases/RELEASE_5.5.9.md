# APRS LoRa+ tracker 5.5.9

Corrección del Bluetooth: vuelve la biblioteca **NimBLE-Arduino a la 2.5.2**. Con la 5.5.5/5.5.6/5.5.7/5.5.8 el
tracker no aparecía en el escaneo Bluetooth del móvil ni de la app.

## Qué pasaba

El Bluetooth funcionaba hasta la 5.5.3 (NimBLE-Arduino **2.5.2**). La 5.5.5 subió la biblioteca a la **2.6.0**, que
cambió cómo monta el anuncio BLE: con el nombre del equipo y el UUID de servicio de 128 bits el anuncio se pasaba de
los 31 bytes y `start()` fallaba en silencio, así que **el tracker no se anunciaba** (ni con nombre ni sin él) y el
móvil no lo veía. La 5.5.6 lo empeoró con el salto de plataforma (ya revertido en la 5.5.7), pero la causa de fondo
era la 2.6.0, que seguía en la 5.5.7 y la 5.5.8.

## Qué cambia

- **NimBLE-Arduino de vuelta a la 2.5.2**, la misma del resto del ecosistema (rotor, Display, plotter) y la última con
  la que el BLE del tracker se confirmó en placa (5.4.7). El código BLE (enlace KISS, control, emparejamiento con PIN,
  actualización por BLE, Bluetooth clásico) no cambia: es idéntico al de la 5.4.7, que compilaba y funcionaba con la
  2.5.2.
- No se toca nada más: plataforma espressif32 8.0.0 (desde la 5.5.7), RadioLib 8.0.0, y las mejoras de estado de la 5.5.8.

## El botón de encendido no se apaga por un roce

En las placas con PMU AXP2101 (T-Beam Supreme) y AXP192 (T-Beam), el tiempo de pulsación larga del PWRKEY pasa de
~6 s de fábrica a **10 s** (`setPowerKeyPressOffTime(XPOWERS_POWEROFF_10S)`). En un soporte de coche la pinza podía
mantener pulsado el botón lateral y apagar el equipo sin querer; ahora hay que mantenerlo a propósito 10 s para apagar.
Encender sigue igual.

## Autoapagado por baja tensión: nunca enchufado al USB

Con «Monitor Battery Voltage and power-off/sleep if low» activado, el tracker se apagaba por software cuando la batería
bajaba del umbral (`sleepVoltage`, 2,9 V) justo en el pico de una baliza, **aunque estuviera cargando por USB**, y se
quedaba apagado sin poder recuperarse solo. Ahora ese autoapagado:

- **No se dispara si hay VBUS/USB presente** (`POWER_Utils::getVbusVoltage() > 4 V`): apagarse enchufado no tiene sentido.
- **Exige varias lecturas bajas seguidas**, no el bajón instantáneo de una sola emisión.

En placas sin PMU (no detectan el USB) se mantiene el comportamiento anterior, con la mejora de las lecturas seguidas.

## Cómo actualizar

Como el Bluetooth estaba caído, **la actualización OTA por la app no funciona**. Flashea por **USB con el instalador
web** (`https://aprsloraplus.com`, Chrome con Web Serial). Con la 5.5.9 el Bluetooth y el OTA por la app vuelven.

## Comprobado

- El código BLE es byte a byte el de la 5.4.7, que se probó en la Supreme con la 2.5.2; con esta versión vuelve a esa
  combinación exacta (código de anuncio + NimBLE 2.5.2 + plataforma 8.0.0).
- Compila en la CI para todas las placas, con sus pruebas.
- **Conviene confirmar en placa** que el equipo aparece en el escaneo Bluetooth con su nombre y que la app conecta
  (recepción, envío y ACK de mensajes).
