# Bitchat Bridge

The Bitchat Bridge enables communication between the [Bitchat](https://bitchat.app) Android app and MeshCore mesh network. Messages sent to the `#mesh` channel in Bitchat are relayed to MeshCore nodes, and vice versa.

## Overview

- **Bridge Direction**: Bidirectional - messages flow both ways between Bitchat and MeshCore
- **Channel**: Only the `#mesh` channel is bridged (hardcoded)
- **MeshCore region**: optional, via the persistent `bitchat_region` setting. Unset by default, which floods unscoped as before
- **Identification**: Messages from Bitchat users appear with a phone emoji prefix on MeshCore nodes
- **Platforms**: ESP32 and NRF52 (both with full protocol and decompression support)

## Supported Boards

### ESP32-based (18 targets)

ESP32 boards support long/compressed messages via ROM-based miniz decompression.

| Board | Target | MCU | Tested |
|-------|--------|-----|--------|
| Heltec LoRa32 V2 | `Heltec_v2_companion_radio_usb_bitchat` | ESP32 | |
| Heltec LoRa32 V3 | `Heltec_v3_companion_radio_usb_bitchat` | ESP32-S3 | |
| Heltec WSL3 | `Heltec_WSL3_companion_radio_usb_bitchat` | ESP32-S3 | ✓ |
| Heltec LoRa32 V4 | `heltec_v4_companion_radio_usb_bitchat` | ESP32-S3 | |
| Heltec CT62 | `Heltec_ct62_companion_radio_usb_bitchat` | ESP32-C3 | |
| Heltec Tracker V2 | `heltec_tracker_v2_companion_radio_usb_bitchat` | ESP32 | |
| LilyGo T3-S3 SX1262 | `LilyGo_T3S3_sx1262_companion_radio_usb_bitchat` | ESP32-S3 | |
| LilyGo T3-S3 SX1276 | `LilyGo_T3S3_sx1276_companion_radio_usb_bitchat` | ESP32-S3 | |
| LilyGo T-Deck | `LilyGo_TDeck_companion_radio_usb_bitchat` | ESP32-S3 | |
| LilyGo T-Lora V2.1 | `LilyGo_TLora_V2_1_1_6_companion_radio_usb_bitchat` | ESP32 | ✓ |
| Station G2 | `Station_G2_companion_radio_usb_bitchat` | ESP32 | |
| Seeed Xiao C3 | `Xiao_C3_companion_radio_usb_bitchat` | ESP32-C3 | |
| Seeed Xiao S3 WIO | `Xiao_S3_WIO_companion_radio_usb_bitchat` | ESP32-S3 | |
| Ebyte EoRa-S3 | `Ebyte_EoRa-S3_companion_radio_usb_bitchat` | ESP32-S3 | |
| Meshadventurer SX1262 | `Meshadventurer_sx1262_companion_radio_usb_bitchat` | ESP32 | |
| Meshadventurer SX1268 | `Meshadventurer_sx1268_companion_radio_usb_bitchat` | ESP32 | |
| ThinkNode M2 | `ThinkNode_M2_companion_radio_usb_bitchat` | ESP32-S3 | |
| ThinkNode M5 | `ThinkNode_M5_companion_radio_usb_bitchat` | ESP32-S3 | |

### NRF52-based (19 targets)

NRF52 boards support long/compressed messages using statically allocated `miniz_tinfl` buffers (zero dynamic heap allocation in the packet path).

| Board | Target | Tested |
|-------|--------|--------|
| Wio Tracker L1 Pro | `WioTrackerL1_companion_radio_usb_bitchat` | ✓ |
| RAK 4631 | `RAK_4631_companion_radio_usb_bitchat` | |
| RAK WisMesh Tag | `RAK_WisMesh_Tag_companion_radio_usb_bitchat` | |
| Seeed Xiao NRF52 | `Xiao_nrf52_companion_radio_usb_bitchat` | |
| LilyGo T-Echo | `LilyGo_T-Echo_companion_radio_usb_bitchat` | |
| Heltec Mesh Solar | `Heltec_mesh_solar_companion_radio_usb_bitchat` | |
| Heltec T114 | `Heltec_t114_companion_radio_usb_bitchat` | |
| Heltec T114 (no display) | `Heltec_t114_without_display_companion_radio_usb_bitchat` | |
| Keepteen LT1 | `KeepteenLT1_companion_radio_usb_bitchat` | |
| Mesh Pocket | `Mesh_pocket_companion_radio_usb_bitchat` | |
| Pro Micro | `ProMicro_companion_radio_usb_bitchat` | |
| SenseCap Solar | `SenseCap_Solar_companion_radio_usb_bitchat` | |
| ThinkNode M1 | `ThinkNode_M1_companion_radio_usb_bitchat` | |
| Nano G2 Ultra | `Nano_G2_Ultra_companion_radio_usb_bitchat` | |
| Ikoka Handheld | `ikoka_handheld_nrf_e22_30dbm_companion_radio_usb_bitchat` | |
| Ikoka Stick | `ikoka_stick_nrf_30dbm_companion_radio_usb_bitchat` | |
| Ikoka Nano | `ikoka_nano_nrf_30dbm_companion_radio_usb_bitchat` | |
| Minewsemi ME25LS01 | `Minewsemi_me25ls01_companion_radio_usb_bitchat` | |
| T1000-E | `t1000e_companion_radio_usb_bitchat` | |

### Long Message Support

| Platform | Long Messages | Reason |
|----------|---------------|--------|
| ESP32/S3/C3 | ✓ Yes | ROM-based miniz |
| NRF52 | ✓ Yes | Static `miniz_tinfl` inflater (no heap usage) |

## Build Targets

### USB + Bitchat (`*_companion_radio_usb_bitchat`)

This is the recommended configuration:

- **MeshCore companion app**: Connects via USB serial
- **Bitchat app**: Connects via standalone BLE

This gives the best experience because:
- The MeshCore web app works reliably via USB serial
- Bitchat has dedicated BLE access without sharing with MeshCore

### Building

```bash
# Build for Heltec Wireless Stick Lite V3
pio run -e Heltec_WSL3_companion_radio_usb_bitchat

# Flash
pio run -e Heltec_WSL3_companion_radio_usb_bitchat -t upload
```

### MeshCore region scope

Set the bridge's persistent region scope with the MeshCore CLI. The leading `#` is optional:

```bash
meshcli -s /dev/ttyACM0 set bitchat_region slc
```

The bridge uses this region for BitChat-to-MeshCore transmissions. Leave it empty to inherit the companion's default flood scope (if configured in the MeshCore app) or flood unscoped — setting it to a region your repeaters do not share will stop the packets propagating.


## Troubleshooting

### I don't see the peer in my Bitchat app

You probably used the same node with Meshcore Companion BLE node and
your phone still connects to it. Unpair it in bluetooth settings.
Bitchat does not require, nor supports pairing.

If the BLE connection is fine but the peer never appears in the peer list, the app is
most likely rejecting the bridge's ANNOUNCE. Current builds drop an announce when:

- the clock is more than 2 minutes off (10 minutes for announces on Android) — set the node's time from the
  MeshCore companion app, or keep a phone with Bitchat next to the bridge until it takes the
  time from that phone's announce (see "Timestamps" in the baseline below);
- the signal is below the app's RSSI threshold for its current power mode;
- the announce is unsigned or its sender ID is not derived from the noise key
  (see [Bitchat Protocol Baseline](#bitchat-protocol-baseline)).

## How It Works

### Channel Bridging

1. **Bitchat to MeshCore**: When a Bitchat user sends a message to `#mesh`, the bridge:
   - Receives the message via BLE
   - Decompresses it (Bitchat uses zlib compression)
   - Extracts the sender nickname and message content
   - Sends it to the MeshCore #mesh with a phone emoji prefix

2. **MeshCore to Bitchat**: When a MeshCore node sends a message to the `#mesh` channel, the bridge:
   - Receives the mesh packet
   - Creates a Bitchat MESSAGE packet with the sender name and content
   - Broadcasts it via BLE

### Message Format

Messages from Bitchat appear on MeshCore as:
```
<sender>: message content
```

Messages from MeshCore appear on Bitchat with the MeshCore sender's name in angle brackets:
```
<sender> message content
```

A message that does not fit into one Bitchat payload of `BITCHAT_MAX_PUBLIC_PAYLOAD`
bytes (default 99, see the baseline below for why) is sent as several messages, each with
the sender and a part counter:
```
<sender> [1/2] first part of a longer message
<sender> [2/2] and the rest of it
```
Parts are cut at whitespace where possible and never inside a UTF-8 character.

Bytes that are not valid UTF-8 (a text or a name cut inside a letter or an emoji by the sender's
length limit) are removed before a message goes out: iOS decodes announces and messages strictly
and ignores one that fails. The node name in the announce is cut to 13 bytes on a character
boundary.

### Long Messages

MeshCore packets have a ~127-byte payload limit. Long Bitchat messages are automatically split into multiple parts with `[1/N]` indicators.

## Limitations

1. **Only #mesh channel**: Only the `#mesh` hashtag channel is bridged. DMs and other channels are ignored.

2. **Message size**: MeshCore packets are limited to ~127 bytes. Long messages are split into multiple parts.

3. **No end-to-end encryption bridge**: Bitchat's Noise protocol encryption and MeshCore's encryption are separate. Messages are decrypted/re-encrypted at the bridge.

4. **No file/image transfer**: Bitchat file transfers (images, etc.) are not supported on the mesh.

5. **Time synchronization**: The bridge takes its clock from Bitchat announces it hears directly (see "Timestamps" below). If its RTC is wrong and no Bitchat phone is nearby, its announces are rejected. Time needs to be accurate for Bitchat to work.

6. **Automatic `#mesh` channel**: The bridge automatically decrypts and bridges `#mesh` even if the channel was not manually added in the MeshCore companion app.

### Can I run this is a MeshCore repeater?

No, it can only work as companion node, not a repeater. Unfortunately these nodes don't have enough RAM to do multiple jobs (MeshCore repeater + bitchat repeater). So you have to pick either-or. Anyway, it is also because you want it placed differently. MeshCore repeater should be on a hill, or on a roof of a very high building. If you put it somewhere close to people, you are basically jamming the spectrum and not helping the network.

On the other hand, the bitchat repeater should be where people are (Bluetooth needs to be really close)- in an office building, apartment, public square, close to ground. So you don't want to run both on the same device anyway.

## Debugging

### Serial output is off by default

The USB companion protocol shares the USB Serial port, so any diagnostic text
written there corrupts the companion stream. By default the Bitchat bridge
(including the boot trace, the nRF52 stack usage report every 10 s and the
hardfault dump) writes nothing to Serial. To enable all of it for a debugging
session, build with `-D BITCHAT_DEBUG_SERIAL=1` and open a plain serial
console. Do not use such a build with a companion app over USB.
`BITCHAT_DEBUG=1` and `BITCHAT_DEBUG_PACKETDUMP=1` (below) imply it.

To enable debug output, use one of these methods:

### Method 1: Environment variable (temporary)

```bash
# Build with debug output enabled
PLATFORMIO_BUILD_FLAGS="-D BITCHAT_DEBUG=1" pio run -e Heltec_WSL3_companion_radio_usb_bitchat
```

### Method 2: Edit platformio.ini (persistent)

Add `-D BITCHAT_DEBUG=1` to your environment's build_flags:

```ini
[env:Heltec_WSL3_companion_radio_usb_bitchat]
build_flags =
  ${Heltec_WSL3_companion_radio_usb.build_flags}
  ${bitchat_base.build_flags}
  -D BITCHAT_DEBUG=1   ; Enable debug output
```

This enables detailed logging of:
- Message parsing
- Relay confirmations
- Peer cache updates
- Fragment reassembly

## Technical Details

### BLE Service

- **Service UUID**: `F47B5E2D-4A9E-4C5A-9B3F-8E1D2C3A4B5C`
- **Characteristic**: Single read/write/notify characteristic
- **MTU**: 517 bytes (max BLE MTU for large messages)

### Channel Key

The `#mesh` channel uses a hashtag-derived key:
```
SHA256("#mesh")[0:16] = 5b664cde0b08b220612113db980650f3
```

This matches MeshCore's hashtag room key derivation.

### Protocol Support

- Message decompression (zlib/raw-deflate via ESP32 ROM miniz or static `miniz_tinfl` on NRF52; handles both v1 2-byte and v2 4-byte original-size prefixes)
- Ed25519 message signing
- Peer announcement/discovery and `LEAVE` cache eviction
- REQUEST_SYNC handling with Golomb-Coded Set (GCS) filtering, `sinceTimestamp` and per-type rounds (replays exact cached wire bytes with TTL 0 and the RSR flag)
- Fragment reassembly for long messages

### Bitchat Protocol Baseline

The bridge is written against the **Bitchat v2.0 binary protocol** (the whitepaper no longer
carries a version number; it is dated "December 2026" and last changed on 2026-12-18 in
`78c4e509`, which dropped the relay of the not-yet-used `ANNOUNCE_V2`). Last cross-checked on
**2026-12-24** against `permissionlesstech/bitchat-android` **v2.2.0** and main at `c6dd0845`
(2026-12-23), and `permissionlesstech/bitchat` (iOS) **v2.2.4** and main at `ac1d3978`
(2026-12-23). The previous check was 2026-12-21 (Android main `718d26db`, iOS v2.2.3 and main
`2088848b`).

What the bridge implements:

| Area | Bridge behaviour |
|------|------------------|
| Packet version | Emits **v1** (14-byte header, 2-byte payload length); parses v1 and v2, skipping the v2 source route (`HAS_ROUTE`). Both apps still accept v1 (`decode()` rejects only versions other than 1 and 2). |
| Peer ID | `senderID` = first 8 bytes of `SHA-256(noise static public key)`, little-endian. **Mandatory**: `AnnouncementIdentityValidator` rejects any ANNOUNCE whose senderID is not derived this way. |
| Noise static key | Curve25519 key derived from the node's Ed25519 identity (birational map). No Noise handshake is implemented, so bridge DMs are not possible. |
| Announce TLVs | `0x01` nickname (at most 13 bytes, valid UTF-8), `0x02` noise pubkey, `0x03` Ed25519 signing key — all three required by the app. Optional `0x04` direct neighbours, `0x05` capabilities and `0x06` bridge geohash are not sent (the bridge supports none of those features; the decoders skip unknown TLVs). Android now also emits and parses `0x06`. |
| Signing | Ed25519 over the **PKCS#7-padded** encoding with TTL forced to `SYNC_TTL_HOPS = 0`, the signature omitted and the RSR flag cleared. The preimage keeps the old padding rule (256/512/1024/2048 with 16 bytes of headroom, iOS `signingBlockSize`), not the 256-byte stride iOS 2.x uses for Noise frames on the wire. |
| iOS signature check | iOS up to 2.1.1 verified by re-encoding the received packet, which zlib-compresses any payload of **100 bytes or more** with under 90% unique bytes, so a longer uncompressed message failed verification. iOS **2.1.2** (#2087) verifies over the received wire payload, as Android does since #863. The bridge still splits MeshCore → Bitchat messages into payloads of at most `BITCHAT_MAX_PUBLIC_PAYLOAD` = **99 bytes** (build flag) so that phones on older iOS builds keep receiving them; raising it is now safe for current apps. Its announces are at most 83 bytes. |
| Padding | Only Noise frames are padded on the wire (iOS 2.x: 256-byte stride up to 2048). The receive path tolerates padded and unpadded input. |
| TTL | Outgoing packets use TTL 7 (`MESSAGE_TTL_HOPS`). An announce is only registered as a direct-link neighbour when its TTL equals the app's max, so 8 would make the bridge look like a relayed peer. |
| Timestamps | iOS drops any live BLE packet more than **2 minutes** off its clock (`TransportConfig.bleMaxTimestampSkewMs`), in either direction. Android drops a live ANNOUNCE more than **10 minutes** off; Android main (#888, not yet released) also drops **any** packet more than 10 minutes in the future (`SecurityManager`) and a public MESSAGE more than **2 minutes** in the future or more than 6 hours old (`BroadcastPacketPolicy`, matching iOS). Sync replies (TTL 0) may carry older announces, up to 6 hours plus the stale-peer grace. So the bridge's clock has to be within 2 minutes of the phones. It uses, in order: time synced from Bitchat, the MeshCore RTC if it is not older than the firmware build date, then the build date. It syncs only from an ANNOUNCE heard directly (TTL 7), after duplicate checks, never from relayed packets or sync replies. A clock with no plausible time takes the first such announce; otherwise the announce must be signed by the key it carries, with the sender ID derived from its noise key. Differences up to 60 s are ignored, a later time is taken from one verified peer, an earlier one only when two different verified peers agree within 10 minutes. The MeshCore RTC is set only when it was implausible (1970 or a reset seed) or was set by the bridge. |
| Sender rate (spam filter) | Android 2.1.0+ and iOS 2.x hide public messages per sender peer ID beyond a token-bucket budget: burst of 6 then 1 per 10 s, 1200 characters/min, 2 links/min; also near-copies of the sender's own recent text and the third near-copy of text from other senders. The bridge is one peer for every MeshCore sender, so MeshCore → Bitchat messages are queued and released under the same buckets with a margin (1 per 11 s, 18 chars/s, 1 link per 33 s). Each part of a split message is one queue entry and one message in the budget; the queue holds 32 parts on ESP32 and 12 on NRF52 (at the default 99-byte limit). The packet timestamp is set at release. If the queue cannot take all parts of a message, the whole (newest) message is dropped. |
| Payload caps | Both apps cap decoded payloads per type (`PacketPayloadLimits`: MESSAGE and GROUP_MESSAGE 128 KiB, ANNOUNCE 4 KiB, FRAGMENT 1280 B, REQUEST_SYNC 8 KiB) and media types to a 32:1 deflate ratio. The bridge sends uncompressed, unfragmented messages of at most 99 bytes and small announces, far below the caps. |
| REQUEST_SYNC | Requests addressed to another peer are ignored. The apps now sync in rounds per packet type (TLV `0x04`, a little-endian bitfield: bit 0 ANNOUNCE, 1 MESSAGE, 5 FRAGMENT, 7 FILE_TRANSFER, 10 GROUP_MESSAGE); the bridge replays its cached messages only for a round that includes MESSAGE, or for a request without the TLV. Cached packets go back with TTL 0, as the apps' `GossipSyncManager` does, and with the request-sync-response flag `0x10` (RSR), without which iOS drops a replayed packet older than 2 minutes as clock skew. The flag is outside the signature and Android ignores it. Every request is also answered with a TTL 0 announce. The apps send replies only to the requesting peer; the bridge's BLE layer has no per-connection send and notifies all connected clients, normally just the requester. |
| Ignored types | `FILE_TRANSFER` (0x22), `VOICE_FRAME` (0x29, live push-to-talk), `0x2A`/`0x2B` (reserved by iOS for courier acks), `ANNOUNCE_V2` (0x2C, not emitted yet) and `0x2D` (reserved for live video in an iOS PR) are never bridged to LoRa. The newer types `0x04` courier envelope, `0x23` board post, `0x24` prekey bundle, `0x25` private group message, `0x26`/`0x27` ping/pong and `0x28` Nostr carrier are unknown to the bridge and ignored. |

Known gaps against current Bitchat builds:

- MeshCore nodes do not appear as individual Bitchat peers. An announce must be signed by
  the key it announces, which the bridge cannot do on another node's behalf, so proxying
  identities is impossible by design — MeshCore senders are named inside the message text
  instead. Advertising the bridge itself (capability bit `BRIDGE` + `bridgeGeohash` TLV
  `0x06`) is how the apps' own Nostr bridge announces itself; it is not what the bridge does.
- No Noise session support: private messages to/from the bridge peer are not possible,
  only the `#mesh` channel. Private groups (`0x25`) are not bridged.
- The bridge sends no capabilities TLV. Android advertises `PRIVATE_MEDIA | GROUPS`, plus the
  runtime bits `GATEWAY`/`BRIDGE` when its Nostr bridge is on.
- Rate pacing only covers the rate buckets. The apps' repeat checks (the same sender
  posting near-identical text more than once in 10 minutes, or the third copy of text
  other senders posted) can still hide a MeshCore message that repeats an earlier one.
- A single phone whose clock is more than 2 minutes ahead can pull the bridge's clock ahead
  (forward jumps need one verified peer), after which other phones drop the bridge's
  messages until two peers agree on an earlier time.

Found in the check of 2026-12-21 and fixed in the bridge: REQUEST_SYNC replies lacked the RSR
flag, so iOS dropped every replayed packet older than 2 minutes, and the bridge replayed its
messages for every sync round, including rounds that asked only for fragments or files. The
new future-timestamp bounds (Android #888 and `BroadcastPacketPolicy`) need nothing from the
bridge beyond what iOS already required; the packet format, type values, signing and announce
TLVs are unchanged.

The check of 2026-12-24 found no change in the packet format, type values, signing, announce TLVs,
REQUEST_SYNC, rate limits or BLE UUIDs. Fixed in the bridge by reading the apps' decoders: a node
name cut inside a character made iOS reject the announce and with it every message of the bridge,
and a clock corrected backwards kept two limits in the future, which muted phone messages.

Found in the check of 2026-11-12 and fixed then: longer MeshCore messages were dropped by iOS
(signature preimage, above); the clock was synced from any received packet, including relayed
and synced ones, before the duplicate check; REQUEST_SYNC replies went out with TTL 7 and
requests for other peers were answered.

## Release Builds

The release procedure (env list, naming, size limits, `gh release create`, hardware check)
is in [`AGENTS.md`](../AGENTS.md). The short version:

```bash
export FIRMWARE_VERSION=v0.10-bitchat

# Build individual targets
sh build.sh build-firmware Heltec_WSL3_companion_radio_usb_bitchat

# Build all 37 Bitchat bridge targets
sh build.sh build-bitchat-firmwares
```

Output files:
- ESP32: `.bin` + `-merged.bin` files
- NRF52: `.uf2` + `.zip` files
