# APRS LoRa+ tracker 5.5.14

Versión dedicada a la telegrafía (CW, A1A): emisión más limpia, recepción más robusta, el mismo manipulador yámbico que
la DM-32 y la RT-880G, y búsqueda de estaciones fuera de frecuencia.

> **Estado de pruebas:** compila en la CI y pasa las pruebas del repositorio en el PC. **Nada de esta versión se ha
> probado en una placa ni en el aire.** La calidad de la emisión hay que verla con un receptor SDR.

## Emisión más limpia (placas con SX126x)

- La portadora sube y baja en 3,4 ms en lugar de 0,2 ms: menos chasquidos de manipulación a los lados de la señal.
- Entre elemento y elemento el oscilador sigue encendido: cada punto empieza en la misma frecuencia, en vez de arrancar
  el TCXO cada vez (menos gorjeo).
- Al acabar, la radio vuelve a la rampa y al reposo de los paquetes.

## Recepción más robusta (escucha CW y CW de satélites)

- El detector promedia el nivel durante un tercio de punto antes de decidir, pone el umbral según el ruido y la señal
  que mide, e ignora por igual los picos y los huecos cortos. Lo que no sobresale 6 dB del ruido no cuenta como señal.
- El decodificador clasifica puntos y rayas al acabar la letra, con las duraciones de la propia letra: acierta desde la
  primera aunque la estación vaya más despacio o más deprisa de lo configurado, separa las letras que se pegaban al
  principio y descarta una portadora sostenida.
- La T-TWR Plus usa el mismo detector y decodificador.

Medido en el PC con señal y ruido generados (`tools/cw_rx_bench.cpp`; es un modelo del nivel que da el chip, no una
grabación). Errores por cada 100 caracteres, media de cinco casos (12, 20 y 30 WPM, manipulación a mano y
desvanecimiento) de 20 a 5 dB sobre el ruido:

| | 5.5.13 | 5.5.14 |
|---|---|---|
| Nivel promediado de 4 lecturas | 15,9 | 5,9 |
| Nivel leído de una en una | 82,6 | 6,3 |
| Caracteres falsos en 2 min de ruido | 30 | 0 |

Sigue flojo con desvanecimiento por debajo de 8 dB sobre el ruido.

## Manipulador yámbico común, con peso y espaciado automático

El manipulador yámbico A / B pasa a ser el de `aprs-core`, el mismo código y las mismas pruebas que la DM-32 (WAVE-X+) y
la RT-880G. Dos ajustes nuevos en *WebUI > CW*:

- **Peso** (`cw.weight`): raya : punto, de 2,5 a 4,5; 3,0 de serie. Solo cambia la raya.
- **Espaciado automático entre letras** (`cw.acs`): una letra empezada demasiado pronto espera a que pasen tres puntos.
  Apagado de serie.

El manipulador común no recuerda las pulsaciones exactamente igual que el anterior: el tacto con las palas puede variar
algo.

## Búsqueda de centro (placas LoRa)

Ajuste nuevo *WebUI > CW > Escucha: buscar estaciones a ±6 kHz* (`cw.rxSearch`), apagado de serie.

Estas placas escuchan la telegrafía por un filtro de 4,8 kHz: una estación a más de unos 2 kHz (unas pocas ppm en
432 MHz) no se oía. Con el ajuste encendido:

- Tras 15 s sin señal, la escucha recorre la frecuencia en pasos de 1,5 kHz hasta ±6 kHz, 0,7 s en cada uno.
- Si encuentra una señal manipulada (una portadora fija no cuenta), se queda en el centro de los pasos que la oyen y
  sigue decodificando allí. Cuando calla 15 s, vuelve a buscar.
- La pantalla muestra `SRCH` mientras busca y el desplazamiento (`+4.5k`) cuando se queda. La app recibe la frecuencia
  real.
- **Solo mueve la recepción**: la emisión sigue en la frecuencia del perfil.
- Mientras busca, una llamada en la propia frecuencia puede perder su principio (hasta unos 6 s).

La T-TWR no lo usa: tiene el ZIN.

## WebUI

- El modo se llama «APRS FSK (G3RUH)» en lugar de «APRS FSK 9600»: admite 9600 y 4800 bd. Mismo nombre que en el iGate.

## Actualizar

Instalador web por USB o, desde la app Android, por Bluetooth. La configuración se conserva.
