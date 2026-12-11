# APRS LoRa+ tracker 5.5.10

WebUI nueva, intervalo de baliza por perfil, extensión PHG / DFS e IL2P con CRC.

> **Estado de pruebas:** compila en la CI para todas las placas y pasa las pruebas del repositorio. La WebUI nueva se
> ha probado en el navegador con respuestas simuladas del equipo; **no se ha probado en una placa**.

## WebUI nueva

La página de configuración del tracker se ha rehecho con el estilo de la del iGate / digipeater: una sola página, sin
Bootstrap, en español e inglés y con temas claro, oscuro, noche y automático (claro de día y oscuro de noche en la
posición del equipo).

| Sección | Qué hay |
|---|---|
| **Panel** | Indicativo, firmware y placa, LoRa en uso, ruta, KISS, memoria; enviar una baliza |
| **Estación** | Los 3 perfiles APRS y el perfil náutico AIS: indicativo-SSID, símbolo (automático o elegido, con iconos a color), estado Mic-E, comentario, SmartBeacon o intervalo fijo; ruta, altitud y PHG / DFS |
| **Radio y formatos** | Perfiles LoRa / FSK con los canales del plan de bandas de su región IARU, región automática, calibración de frecuencia y CAD |
| **Modos y balizas** | CW (con manipulador y teclado FH-2), WSPR, FT8 / FT4 / FST4W, LR-FHSS, SSDV, RTTY, POCSAG, satélites, rotor, receptor AIS, FM (T-TWR) y radio comercial; solo los que tiene la placa |
| **GNSS y sensores** | Ajustes del receptor GNSS que lleva la placa, batería y telemetría, tiempo de internet, DAPNET, LEDs y zumbador |
| **Equipo y red** | Bluetooth, WiFi, KISS y CAT por red, NMEA por UART, pantalla, arranque y PTT, grupo y EAI, firmware |
| **Comprobar** | Revisión de la configuración; con errores no deja guardar |
| **Acerca de** | Versión, placa, licencia y enlaces |

- **Guardado**: la página edita el mismo documento JSON que guarda el tracker y lo devuelve entero (`POST /api/config`);
  lo que la página no muestra se conserva. El equipo se reinicia al guardar, como antes.
- **Pines**: bajo cada campo de pin se ve si está libre u ocupado; *Comprobar* rechaza un pin ocupado, de solo entrada o
  repetido. En la T-Beam S3 Supreme la guía usa las etiquetas del conector de expansión y propone una asignación.
- **Menos flash**: 85 kB menos en la T-Beam S3 Supreme, 79 kB en la T-Beam v1.2 y la T3 (MAPRS), 96 kB en la T-TWR Plus.

### Lo que cambia respecto a la WebUI anterior

- El **distintivo marítimo** del perfil AIS y su comprobación con MarineTraffic / MARS ya no están en la WebUI: se
  gestionan desde el plotter o la app. Lo que hubiera guardado se conserva.
- Las **estaciones oídas** y los **mensajes** no se muestran en la WebUI: están en la pantalla del equipo y en la app.
- Las reglas comunes de *Comprobar* (indicativo, ruta, contraseña del punto de acceso, PIN, KISS) salen en inglés.

## Balizas

- **Intervalo de baliza fija por perfil**, con un **mínimo de 20 minutos**. Antes era un valor común; al actualizar, cada
  perfil APRS hereda el que había.
- **Estado Mic-E por perfil**, con los códigos estándar: Off Duty, En Route, In Service, Returning, Committed, Special,
  Priority y Emergency.
- **PHG / PHGR / DFS**: los perfiles con intervalo fijo pueden añadir a la baliza la extensión de datos APRS con potencia,
  altura, ganancia y directividad de la antena (PHG), la misma con las balizas por hora (PHGR), o la intensidad de señal
  para radiogoniometría (DFS). Con altura 0 se usa la altitud del GPS. Antena omnidireccional de serie.

## IL2P con CRC

- Las tramas IL2P (AFSK 1200 de la T-TWR y FSK 9600) terminan con el **CRC de IL2P 0.6** (IL2P+CRC), que Dire Wolf 1.8
  exige por defecto (`IL2PRXCRC 1`). Sin él, Dire Wolf descartaba las tramas IL2P del tracker. Es el mismo cambio que
  lleva el iGate 5.5.10.
- En recepción se siguen aceptando las tramas de firmwares anteriores, sin CRC; una trama corregida por Reed-Solomon
  solo se acepta si su CRC coincide. Una trama IL2P ocupa 4 bytes más; si deja de caber, sale como AX.25.
- Verificado en PC con el ejemplo 2B de Dire Wolf; sin probar en placa. Se añadió al rehacer los ficheros de la 5.5.10
  el 2026-12-11.

## Zorro ARDF

En el modo MORSE la baliza CW puede hacer de zorro para la radiolocalización (ARDF), como el del firmware WaveX:

- **MOE, MOI, MOS, MOH o MO5** repetidos durante su minuto de cada cinco, por el reloj UTC (el zorro 1 en los minutos
  0, 5, 10…; el 2 en 1, 6, 11…), y al final «DE indicativo».
- **MO**, la baliza de llegada: «MO MO MO DE indicativo» cada tantos minutos como la baliza.

Se elige en la WebUI, *Modos y balizas > CW > Zorro ARDF* (`cw.fox`). Usa la frecuencia y la potencia del perfil
*CW Beacon* y no añade rayas de potencia. La página CW BEACON del equipo muestra el zorro y la cuenta atrás hasta su
minuto. Sin el reloj en hora (GPS, RTC o NTP) los minutos se cuentan desde el arranque y varios zorros no irán a la par.
Añadido al rehacer la 5.5.10 el 2026-12-11; **sin probar en placa**.

## Ajustes de la WebUI al rehacer la versión (2026-12-11)

- **Todos los símbolos APRS**: bajo el selector de símbolo, «Todos los símbolos» abre las tablas primaria «/» y
  alternativa «\\» completas, con superposición opcional (una cifra o letra sobre el icono).
- **El receptor GPS se recuerda**: en el modo de configuración por WiFi el GPS aún no ha arrancado y la página decía
  «receptor desconocido». El tracker guarda ahora el que detecta en un arranque normal y la página lo muestra con sus
  opciones. Hace falta un arranque normal con esta versión para que quede guardado.
- **«Acerca de»** muestra el nombre de la placa en el proyecto y las fechas, sin la lista de opciones de compilación.

## Sensor ambiental

- **Tres intentos al arrancar** para el BME280 / BMP280 / BME680. En una T-Beam S3 Supreme de fabricación reciente el
  sensor contestaba al escaneo I2C pero la primera inicialización fallaba («BME/BMP sensor Active in config but not
  found») y poco después se identificaba bien. Si tras los tres intentos sigue sin arrancar, el registro indica el
  identificador que devuelve el chip. Este arreglo se añadió al rehacer los ficheros de la 5.5.10 el 2026-12-11.

## Cómo actualizar

Por USB con el instalador web (`https://aprsloraplus.com`) o por Bluetooth desde la app. La configuración guardada se
conserva. Tras actualizar, recarga la página de la WebUI sin caché si el navegador enseña la anterior.

Si la WebUI nueva diera problemas en tu placa, la 5.5.9 lleva la anterior.
