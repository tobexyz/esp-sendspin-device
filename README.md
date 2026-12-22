# esp-sendspin-device

What a firmware needs to be a **Sendspin device**, on top of [esp-device-kit](https://github.com/tobexyz/esp-device-kit) (the general parts of a firmware) and
[esp-sendspin-core](https://github.com/tobexyz/esp-sendspin-core) (the protocol):

- **`identity`**: the static key pair of the device (X25519), made on the first start and kept in the kit's store (a factory reset keeps it),
- **`pairing`**: the pairing of a device that is a Sendspin *client* (speaker, visualizer): the pairing PSK and the token, the pairing records in the flash, the **static pairing code**,
  the **pairing window** and the BOOT-button gesture that opens it (`pairing_gesture`),
- **`pairing_page`, `pairing_web`**: the Pairing card of the System tab, its script and its routes (`/api/pairing...`); a product adds them to its page (`PageParts::systemCards`, `extraScript`),
- **`speaker_sink`**: the sink of the Sendspin player role (ring buffer in PSRAM and the sync controller) that feeds the kit's audio output,
- **`link_rules`**: when a second server takes the place of the connection that a device serves (a silent one, or one that only watches and asks for no playback; a server that plays is never thrown out),
- **`web_json`**: the two helpers that give the kit's string API an `sp::Json` face for the routes of a product.

```
esp-sendspin-core     the protocol, no Arduino
esp-device-kit        what every firmware needs, knows nothing of Sendspin
esp-sendspin-device   this repository: depends on both
products              esp-multiroom-server, esp-speaker, esp-musicvisualizer
```

## Use

`lib_deps` of a product: the three libraries by tag (or commit) and the DAC library the board needs.

```ini
lib_deps =
    https://github.com/tobexyz/esp-sendspin-core.git#<tag>
    https://github.com/tobexyz/esp-device-kit.git#<tag>
    https://github.com/tobexyz/esp-sendspin-device.git#<tag>
    https://github.com/yellobyte/TLV320DAC3101.git
```
A client device (the speaker) in `setup()`:

```cpp
kit::Hooks hooks;
hooks.buttonReleased = [](uint32_t ms) { sendspin_device::pairing::buttonReleased(ms); };   // hold BOOT for 2 s: the pairing window
hooks.resetSettings = [] { /* its own settings */ sendspin_device::pairing::factoryReset(); };
kit::begin(config, hooks);
sendspin_device::pairing::begin();
kit::PageParts page = {...};
page.systemCards = sendspin_device::pairing_page::kCard;
page.extraScript = sendspin_device::pairing_page::kScript;
web_core::begin(page);
sendspin_device::pairing_web::begin([] { /* end the connection that relied on a removed pairing */ });
```
and in its Sendspin session: `cfg.records = &sendspin_device::pairing::records()`, `cfg.staticCode`, `cfg.window = &sendspin_device::pairing::window()`.

## Tests

```
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
Only the plain C++ parts (the gesture, the strings of the card) are tested on the computer; the code that needs the Arduino core is built by the CI of the firmwares that use the library.

## License

GNU General Public License version 3 (see `LICENSE`).

## Trademarks

Sendspin is a trademark of the Open Home Foundation. This project is independent: it is not affiliated with, endorsed by or certified by the Open Home Foundation (see the
[trademark policy](https://github.com/Sendspin/spec/blob/main/TRADEMARKS.md)).
