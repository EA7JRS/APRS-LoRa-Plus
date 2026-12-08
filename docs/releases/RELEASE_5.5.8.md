# APRS LoRa+ tracker 5.5.8

El tracker anuncia su versión de firmware en el estado APRS de forma fiable.

## Estado con la versión del firmware

- **Status vacío → siempre «APRS LoRa+ \<versión\>»**: el tracker anuncia en el estado APRS el firmware que lleva
  instalado, para que se vea en aprs.fi. Antes solo salía una vez tras arrancar; ahora se **re-anuncia cada 6 horas**, así
  que se mantiene al día y aguanta que un iGate lo pierda.
- **Con un Status propio escrito**: la versión se anuncia **al menos una vez por versión** (tras cada actualización) y el
  resto del tiempo sale tu Status.
- Al **actualizar el firmware** se vuelve a anunciar la versión nueva automáticamente.

Corrige además que la función anterior (5.4.9) solo mandaba el estado una vez por arranque: `statusUpdate` no se re-armaba
por tiempo.

## Incluye

- El arreglo del Bluetooth de la 5.5.7 (plataforma espressif32 8.0.0).

## Comprobado

- Compila en la CI con sus pruebas.
- **Sin probar en placa**: conviene confirmar en la Supreme que el estado «APRS LoRa+ 5.5.8» aparece en aprs.fi (hace falta
  un iGate que oiga tu perfil LoRa).
