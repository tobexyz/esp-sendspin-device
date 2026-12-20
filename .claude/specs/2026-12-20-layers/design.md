# The layers of the ESP firmwares

## Why
The kit had grown Sendspin parts (pairing, the identity key, the player sink) and depended on the core for them (and for its JSON and X25519). A firmware that has nothing to do with
Sendspin would have pulled the protocol in. The rule: the core has everything the protocol needs, the kit what every firmware needs, a Sendspin device depends on both, a device without
Sendspin only on the kit.

## The layers and what is in them
| Layer | Repository | Depends on | Content |
|---|---|---|---|
| protocol | esp-sendspin-core | nothing (no Arduino) | sessions (client, server), Noise, pairing flows, CPace, codecs, `PairingRecords`, `PairingWindow`, the codes |
| general | esp-device-kit | nothing of ours | Wi-Fi + portal + roaming, web server + page, store, event log, board, audio output, tone, volume curve, `mini_json` |
| Sendspin device | esp-sendspin-device | core, kit | identity, pairing of a client (+ static code, window, gesture), the Pairing card and routes, `speaker_sink`, `web_json` |
| product | esp-multiroom-server, esp-speaker, esp-musicvisualizer | the layers it needs | its own tabs, settings, routes, tasks |

## Decisions
- **L-D1** The kit has no JSON library of the protocol: its routes build and read their little JSON with `mini_json` (writer of flat objects, reader of the top level of an object). Its API is strings
  (`web_core::sendJson(code, text)`, `readBody(text)`); a product that has `sp::Json` uses `sendspin_device::web` (`sendJson`, `readBody` with `sp::Json`).
- **L-D2** The kit is extended, not changed, by a kind of device: `PageParts::systemCards` and `extraScript`, `Hooks::buttonReleased(heldMs)`, `Hooks::resetSettings`, `web_core::server()`, `store` strings and bytes.
- **L-D3** The identity (X25519 key) moves to the device layer under the same NVS key (`idkey`) and namespace: existing devices keep their identity.
- **L-D4** The pairing gesture (BOOT held 2 s to under 8 s) is a pure function in the device layer; the kit only reports how long the button was held (and keeps the 10 s factory reset).
- **L-D5** `speaker_sink` moves to the device layer (it is the sink of the Sendspin player role); the audio output, the board, the tone and the volume curve stay in the kit (they know no protocol).
- **L-D6** A test in the kit (`kit_has_no_sendspin_dependency`) fails if a core header, an `sp::` name or a Sendspin library dependency comes in.
- **L-D7** Order: the server first (it uses the least: the sink and the identity, no pairing card); when it works, the speaker and the visualizer take the same structure.

## What is not decided
- Where `ws_hooks` / the session glue of the products (the code that connects a socket to a session) lives: each product has its own for now (they differ); the device layer may take it later.
- The visualizer's own copy of the web server and store (D11 of the kit spec): it moves to the kit when it takes this structure.
