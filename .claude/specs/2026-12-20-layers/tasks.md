# Tasks

- [x] L1. This repository: identity, pairing (PSK, token, records, static code, window), pairing page strings and routes, `web_json`, `speaker_sink`, host tests, CI.
- [x] L2. Kit without Sendspin: `mini_json`, string API, extension points, button hook, store bytes/remove, the guard test; the pairing, identity, sink and their tests moved out.
- [x] L3. esp-multiroom-server on the three libraries (identity, sink, `web_json`); CI green (2026-12-20; the firmware compiles, including the pairing code of this library; not heard on the board).
- [x] L4. esp-speaker takes the same structure (pairing card and routes from this library). Done 2026-12-21, branch `feat/layers` of esp-speaker; CI green (host tests, firmware); not heard on a board.
- [x] L5. esp-musicvisualizer takes it (and the kit, D11 of the kit spec). Done 2026-12-21, branch `feat/layers` of esp-musicvisualizer: its own store, Wi-Fi manager, web server, pairing and gesture are gone; the kit is built with `KIT_NO_AUDIO` (new in the kit: a generic board with the BOOT button, no I2S output); pioarduino instead of the Arduino core 2; the classic ESP32 and the ESP32-C3 need the partition table `min_spiffs.csv` (one flash over USB); CI green for all three chips; not tried on a board.
- [x] L6. Tags (pushed by the owner 2026-12-21): esp-sendspin-core v1.1.0, esp-device-kit v0.1.0, esp-sendspin-device v0.1.0. The products and the CMake files of the device layer pin them (CI green).
