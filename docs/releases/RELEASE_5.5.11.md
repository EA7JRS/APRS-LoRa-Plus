# APRS LoRa+ tracker 5.5.11

Correcciones de APRS tras una auditoría del código, presión sin GPS y arranque de la T-Beam S3 Supreme.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio (58 comprobaciones nuevas de las reglas APRS
> y 23 del barómetro, en el PC). **Nada de esta versión se ha probado en una placa ni en el aire.**

## Auditoría APRS

`docs/APRS_AUDIT.md` recoge la revisión del tracker frente a la especificación APRS (APRS101 y sus ampliaciones) y la
práctica de la red: 14 puntos cumplen, 7 se han corregido en esta versión, 2 quedan anotados y 5 no se han podido
comprobar. Es una revisión del código, no una prueba con capturas reales.

## Qué cambia

| | Antes | Ahora |
|---|---|---|
| **PHG / PHGR / DFS** | Detrás de una posición comprimida: no era una extensión de datos y los mapas no dibujaban el alcance | La baliza va con la posición sin comprimir y la altitud como `/A=` |
| **Altura del PHG** | Con 0, la altitud del GPS (sobre el mar) | Solo la altura escrita, sobre el terreno medio; con 0, 10 pies |
| **Digipeater** | Sustituía `WIDE1-1` en cualquier lugar de la ruta; duplicados 15 s | Solo si es el primer salto sin usar; duplicados 30 s |
| **Boletines y grupos** | No se mostraban | `BLNn`, `ALL`, `QST`, `CQ`, `NWS…`, `SKY…` en pantalla y guardados, sin acuse, una vez cada 30 min |
| **Mensajes** | Sin tope de longitud | Cuerpo de 67 caracteres como mucho |
| **«ping»** | Contestaba «pong, 73!» siempre | Opción de la WebUI, apagada de serie |
| **Presión sin GPS** | Una altitud guardada errónea podía dar 1967 hPa | Altitud guardada solo entre −500 y 9000 m; presión reducida solo entre 900 y 1090 hPa; si no, la medida |
| **T-Beam S3 Supreme** | Reinicio en bucle si fallaba una lectura I2C al arrancar | El bus se reinicia tras la lectura fallida y se libera al inicio |

## Atención al actualizar

- **PHG con la altura a 0**: ya no se usa la altitud del GPS. Escribe la altura de tu antena sobre el terreno en
  *Estación > PHG / DFS*; si no, se anuncian 10 pies.
- **«ping»**: si contabas con la respuesta automática, enciéndela en *Estación > Baliza (común)*.
- Con PHG activo la baliza ocupa algo más en el aire (posición sin comprimir: 19 caracteres en lugar de 13).

## Para quien depura

- Cada release lleva `tracker-elf.zip`, con el ELF de todas las placas y sus SHA-256.
- El flujo manual *Decode backtrace* traduce la traza de un fallo («Backtrace: 0x4037f3f8 …») a funciones y líneas.
  Hay que darle la etiqueta de la release, la placa y las direcciones; comprueba que el ELF es el del equipo con la
  línea «ELF file SHA256» del fallo.
- El registro dice si el sensor ambiental arrancó al segundo o tercer intento.

## Documentación

- Manuales (español e inglés): apartado 53, capturas de la WebUI nueva en el 52 y PDF rehechos.
- WebUI: el nombre de la placa cabe en su casilla del Panel.

## Sin hacer

- **PHGR**: falta confirmar con la referencia si lleva una barra final.
- **Consultas APRS** (`?APRSP`, `?PING?`…): el tracker no las contesta.
- No se sabe cómo llegó a guardarse la altitud errónea del caso de la presión; el arreglo evita el síntoma.
