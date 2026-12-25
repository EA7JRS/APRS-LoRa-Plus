# Changelog

## Sin publicar

- **SmartBeacon, giros**: el ángulo que hace balizar se calcula con la velocidad en mph, como HamHUD, Dire Wolf y el DM-32; antes, con km/h, balizaba con giros menores. Con «APRS standard» a 50 km/h son 38° (antes 34°). Vale también para los ajustes de corredor, bicicleta y coche. Probado en el PC (`tools/test_sb_turn.cpp`); sin probar en la calle.
