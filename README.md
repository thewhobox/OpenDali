# OpenDali Firmware

ESP-IDF Projekt für die OpenDali Hardware.
Aktuelles Testziel: **ESP32-H2**, später **ESP32-H21**.

## Devcontainer

Ordner `firmware` in VS Code öffnen und **"Reopen in Container"** wählen.
Der Container basiert auf `ubuntu:24.04` und installiert ESP-IDF v5.5.6
mit den Toolchains für `esp32h2` und `esp32h21`.

## Bauen und Flashen

```bash
idf.py set-target esp32h2
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```

ESP32-H21 ist in ESP-IDF noch ein *Preview*-Target:

```bash
idf.py --preview set-target esp32h21
```

## Thread

Thread ist vorbereitet, aber auskommentiert:

- `sdkconfig.defaults`: OpenThread Optionen
- `main/CMakeLists.txt`: `REQUIRES openthread ...`
- `main/main.c`: Include und TODO
- `.devcontainer/Dockerfile`: pyspinel und esp-thread-br
- `.devcontainer/devcontainer.json`: `--network=host`

Nach dem Aktivieren `sdkconfig` löschen (oder `idf.py fullclean`), damit die Defaults neu übernommen werden.
