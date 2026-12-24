# AGENTS.md: maintaining MeshCore-BitChat

This file is the maintainer playbook for this fork. It is tracked on purpose: an agent or a
person starting in a fresh checkout must find it here. Keep private data out of it (phone
names, device serials, home locations, keys).

## What this repository is

MeshCore is a lightweight C++ library for multi-hop packet routing over LoRa radios
(ESP32, NRF52, RP2040, STM32), with minimal memory allocation and simple code.

This fork, `jooray/MeshCore-BitChat`, branch **`feature/bitchat-bridge`**, adds a Bitchat
BLE to MeshCore LoRa bridge (`src/helpers/bitchat/`, NRF52 BLE in `src/helpers/nrf52/`):
Bitchat's `#mesh` channel is relayed to the MeshCore `#mesh` channel and back. User docs and
the protocol baseline are in `docs/bitchat-bridge.md`. A sibling firmware implements the same
bridge on Zephyr: `jooray/zephcore-bitchat`. A protocol fix in one is checked in the other.

| Remote / project | What it is | What we do with it |
|---|---|---|
| `origin` = `git@github.com:jooray/MeshCore-BitChat` | this fork | push `feature/bitchat-bridge` here (fast-forward only); releases are tagged `vX.Y-bitchat` |
| `upstream` = `https://github.com/meshcore-dev/MeshCore` | the firmware we fork | merge its newest `companion-v*` release tag |
| `permissionlesstech/bitchat` (iOS/macOS, `WHITEPAPER.md`) | the protocol we must match | read-only; check for drift on every merge and release |
| `permissionlesstech/bitchat-android` | the app most testing is done with | read-only; check for drift on every merge and release |

History note: the branch was rebased onto upstream `dev` once (v0.9) and the rebased history
merged back, so `git merge-base` with `upstream/main` is not a release tag. Since then we
merge release tags again.

## Merging a new MeshCore release

```bash
git fetch upstream --tags
git tag -l 'companion-v*' --sort=-v:refname | head -3      # newest release tag
git tag backup/feature/bitchat-bridge-pre-<version> feature/bitchat-bridge
git merge --no-ff companion-v<X.Y.Z>                         # never merge upstream main or dev
```

`git merge-tree --write-tree --name-only HEAD companion-v<X.Y.Z>` shows conflicts before you
merge. A clean text merge says nothing about the 37 bitchat envs building: upstream keeps
refactoring the `.ini` layout and the companion constructors that every bitchat env extends.

Conflicts land in the files the bridge patches: `platformio.ini`, `build.sh`,
`examples/companion_radio/main.cpp`, `examples/companion_radio/MyMesh.cpp` and the
`variants/*/platformio.ini` of boards with a bitchat env. After the merge: unit tests, then
**every** env the release ships, plus a plain `Heltec_v3_companion_radio_usb` and
`RAK_4631_companion_radio_usb` (the bridge patches shared companion code).

Things upstream changed before, which tell you where to look when a build breaks:

- 1.17: no single `serial_interface` any more; `MultiSerialInterface interface_manager` owns
  per-transport interfaces and the bridge is created after them in `setup()`. Every interface
  is opt-in, so the bitchat sections must define `-D ENABLE_USB_INTERFACE`, or the companion
  app has no transport at all.
- 1.18: `MyMesh` lost its `AbstractUITask* ui` constructor argument in favour of a
  `_listener`; the bridge keeps its NRF52 static packet pool in the new constructor. The
  meshsolar library's `NONE` macro clashed with `InterfaceType::NONE` (upstream bug), and the
  NRF52 stack diagnostics had to be gated on `ENABLE_BITCHAT`.
- dev / 1.19: UI task refactor; every bitchat env needs its `DISPLAY_CLASS` and the
  `helpers/ui/companion-new` paths of its base companion env.

## Tracking the Bitchat protocol

The apps change the wire protocol without warning and reject non-conforming peers silently
(an unverified peer's public messages are dropped, not just hidden). Re-check on **every**
upstream merge and every release, and update the baseline table and date in
`docs/bitchat-bridge.md` → "Bitchat Protocol Baseline".

Clone both apps (shallow is not enough, you need history since the last check):

```bash
git clone https://github.com/permissionlesstech/bitchat-android.git /tmp/bitchat-ref/android
git clone https://github.com/permissionlesstech/bitchat.git         /tmp/bitchat-ref/ios
# what changed since the commits named in the baseline table:
git -C /tmp/bitchat-ref/android log --oneline <baseline-sha>..HEAD -- core/mesh
git -C /tmp/bitchat-ref/ios log --oneline <baseline-sha>..HEAD -- WHITEPAPER.md localPackages/BitFoundation bitchat/Services/BLE bitchat/Sync
```

Files worth diffing. Android (since the module split, under
`core/mesh/src/main/java/com/bitchat/android/`): `protocol/BinaryProtocol.kt`,
`protocol/PacketPayloadLimits.kt`, `protocol/MessagePadding.kt`, `spam/SpamFilterConfig.kt`,
`model/IdentityAnnouncement.kt`, `model/PeerCapabilities.kt`, `model/RequestSyncPacket.kt`,
`sync/SyncTypeFlags.kt`, `mesh/AnnouncementIdentityValidator.kt`, `mesh/SecurityManager.kt`,
`mesh/BroadcastPacketPolicy.kt`, `mesh/PacketProcessor.kt`, `mesh/MessageHandler.kt`,
`mesh/FragmentManager.kt`, `util/AppConstants.kt`. iOS: `WHITEPAPER.md`,
`localPackages/BitFoundation/Sources/BitFoundation/` (`MessageType.swift`,
`BinaryProtocol.swift`, `BitchatPacket.swift`, `MessagePadding.swift`),
`bitchat/Services/BLE/BLEIngressLinkRegistry.swift`, `bitchat/Services/TransportConfig.swift`,
`bitchat/Sync/` and `bitchat/Services/Spam/SpamFilterConfig.swift`.

Rules the apps enforce that are easy to break from the firmware side:

- `senderID` must equal `SHA-256(noise static pubkey)[0:8]` or the ANNOUNCE is rejected.
- ANNOUNCE must be Ed25519-signed over the PKCS#7-**padded** encoding (the old 256/512/1024/2048
  rule with +16, not the 256-byte wire stride) with TTL forced to 0 and the RSR flag cleared.
- Live packets: iOS drops anything more than **2 minutes** off its clock; Android drops a
  live announce more than 10 minutes off, any packet more than 10 minutes in the future, and a
  public message more than 2 minutes in the future.
- Outgoing TTL should equal the app's `MESSAGE_TTL_HOPS` (7) for direct-neighbour detection.
- Public messages from a peer whose announce was never accepted are dropped silently.
- Spam filter (Android 2.1.0+, iOS 2.x): per sender a burst of 6 messages then 1 per 10 s,
  1200 chars/min, 2 links/min; the bridge paces MeshCore → Bitchat under it.
- iOS (before 2.1.2) verified signatures over a re-encoding that compresses payloads of 100
  bytes or more; hence `BITCHAT_MAX_PUBLIC_PAYLOAD` = 99.
- REQUEST_SYNC replies go out with TTL 0 and the RSR flag `0x10`, and only for rounds whose
  types TLV `0x04` asks for MESSAGE.

## Building and testing

Toolchain, as used for the last release (read the current values with
`grep -h '^PLATFORM:\|toolchain-\|framework-' <build log>`):

| Part | Version | Where it is pinned |
|---|---|---|
| PlatformIO Core | 6.2.x | not pinned (`pio --version`) |
| ESP32 platform | `platformio/espressif32@6.11.0`, Arduino core 2.0.17, xtensa/riscv gcc 8.4.0 | `platformio.ini` `[esp32_base]` |
| ESP32-C6 platform | pioarduino `53.03.13-1` | `platformio.ini` `[esp32c6_base]` (no bitchat env uses it) |
| NRF52 platform | `nordicnrf52` **unpinned** (10.10.0 at the last build), gcc-arm 14.2.1 | `platformio.ini` `[nrf52_base]` |
| NRF52 Arduino core | `meshcore-dev/Adafruit_nRF52_Arduino` commit `d541301` | `platformio.ini` `[nrf52_base]` |
| RadioLib | 7.8.1 | `platformio.ini` `[arduino_base]` |

```bash
# Unit/host tests (the same command CI uses in .github/workflows/run-unit-tests.yml)
PATH=/usr/bin:$PATH pio test -e native -e native_kiss_modem
```

On macOS, Homebrew's binutils `ar` (`/opt/homebrew/bin/ar`) builds archives Apple's linker
cannot read ("64-bit mach-o not 8-byte aligned"), and every native test fails to link. Put
`/usr/bin` first, as above, and delete `.pio/build/native*` once if a broken archive is cached.
The bridge's own tests are `test/test_bitchat_protocol`, `test_bitchat_split` and
`test_bitchat_time_sync`; they compile the bridge sources directly.

```bash
pio run -e <env>                                    # one env
pio project config | grep -E '^env:.*bitchat'       # the envs a release ships
FIRMWARE_VERSION=v0.11-bitchat sh build.sh build-firmware <env>   # one env with version info
FIRMWARE_VERSION=v0.11-bitchat sh build.sh build-bitchat-firmwares
```

`build.sh build-bitchat-firmwares` builds every env whose name **contains** `bitchat`
(`build_all_firmwares_matching`); all of them are named `<Board>_companion_radio_usb_bitchat`
(Bitchat owns the BLE stack, the MeshCore companion talks over USB serial). There are
**37**: 18 ESP32 and 19 NRF52, listed in `docs/bitchat-bridge.md` → "Supported Boards".
If `pio project config | grep -cE '^env:.*bitchat'` and the board tables disagree, fix the
docs. Two traps in `build.sh`: it deletes `out/` at the start of every call, and it does
**not** stop on a failed env (the copy step is `|| true`), so read every env's log or the
`[SUCCESS]` line, never just the exit code.

Bitchat envs extend the board's base env plus `[bitchat_base]` (ESP32) or `[bitchat_nrf52]`
(NRF52) from the root `platformio.ini`.

### Image size limits

The limit is the app partition (ESP32) or the flash left after the SoftDevice and
bootloader (NRF52); PlatformIO prints both as `Flash: ... used X bytes from Y bytes`. Tight
envs, with free bytes after the MeshCore 1.19.0 merge:

| Env | Limit (bytes) | Free |
|---|---|---|
| `LilyGo_TLora_V2_1_1_6_companion_radio_usb_bitchat` | 1,966,080 (`min_spiffs.csv`, 4 MB flash) | about 60 KB, only because the env drops the BME680, VL53L0X and MLX90614 drivers (with them, 75 bytes were left at 1.19.0) |
| `Xiao_C3_companion_radio_usb_bitchat` | 1,310,720 | about 39 KB |
| `Ebyte_EoRa-S3_companion_radio_usb_bitchat` | 1,310,720 | about 77 KB |

Read the current numbers from the build logs:
`grep -H '^Flash:' <logdir>/*.log | sort -t'(' -k2 -n`.

The ESP32 envs on the default 4 MB layout have 1,310,720 bytes; S3 boards with a 16 MB
partition table (Station G2) have far more. NRF52840 envs have 708,608 or 712,704 bytes and
sit near 55-65 %. RAM on NRF52 is the tighter resource: bitchat envs use about 76 % of
235,520 bytes, and the SoftDevice needs free heap at runtime (see below). Any env above 99 %
flash blocks the release: free space in that env (drop sensors it does not need, lower
`MAX_CONTACTS`) rather than dropping the board.

## Releasing

1. Merge, re-check the protocol, run the tests, build every env (above). One failed env
   blocks the release; fix it, do not drop a board silently.
2. Commit, push `feature/bitchat-bridge` to `origin` (fast-forward only).
3. Build the release images **from the commit you tag**, clean tree, with
   `FIRMWARE_VERSION=vX.Y-bitchat`. Asset names come from `build.sh`:
   `<env>-vX.Y-bitchat-<short sha>.bin` and `...-merged.bin` (ESP32, flash the merged one at
   `0x0` for a fresh install), `<env>-vX.Y-bitchat-<short sha>.uf2` and `.zip` (NRF52, UF2
   drag-and-drop or DFU). 37 envs give **74 files** in `out/`.
4. Tag and release (no CI builds these; upstream's workflows only know `companion-`,
   `repeater-` and `room-server-` tags):
   ```bash
   git tag -a vX.Y-bitchat -m "MeshCore-BitChat vX.Y-bitchat"
   git push origin vX.Y-bitchat
   gh release create vX.Y-bitchat -R jooray/MeshCore-BitChat --target feature/bitchat-bridge \
     --title vX.Y-bitchat --notes-file <notes.md> out/*
   gh release view vX.Y-bitchat -R jooray/MeshCore-BitChat --json assets --jq '.assets|length'   # 74
   ```
5. Release notes: what changed in MeshCore since the last merged tag, what changed in the
   bridge, the protocol re-check result, the firmware file list. Previous notes are the
   template (`gh release view vX.Y-bitchat --json body`). Releases are not labelled as untested
   on hardware.
6. Update the release link in `README.md` and, separately, the project page
   (cypherpunk.today/meshcore-bitchat) if it names a version.

## Hardware check (five minutes)

Do not flash from an agent session unless asked, and never attach a serial monitor from one
(`pio device monitor` freezes the agent's terminal).

1. Flash one ESP32 board (the dev board is a Heltec WSL3:
   `pio run -e Heltec_WSL3_companion_radio_usb_bitchat -t upload --upload-port <port>`) and,
   when there is time, one NRF52 board (Wio Tracker L1 or RAK 4631: copy the `.uf2` to the
   board's bootloader drive after a double reset).
2. Open the Bitchat app (Android and, if available, iOS) near the board. The bridge appears as
   a peer within a minute; if not, see "I don't see the peer" in `docs/bitchat-bridge.md`.
3. Send one message in Bitchat `#mesh`; it arrives on a MeshCore node with the 📱 prefix.
4. Send one message from a MeshCore companion on `#mesh`; it appears in Bitchat under the
   bridge's name. Send a 200-character one too: it arrives in parts, none hidden.
5. Restart the app: the history it syncs from the bridge appears once, without duplicates.

If upload fails with "port doesn't exist", another process holds the port: `lsof <port>`.
ADB logs from the Android app help with BLE problems:
`adb -s <serial> logcat -v time | grep -iE "BluetoothGatt|BluetoothMeshService|PacketProcessor|SecurityManager"`.

## NRF52 constraints

- `printf` does not support `%llu`, `%zu` and friends; cast to `(unsigned)` or use `Serial.print()`.
- `_characteristic.setMaxLen()` must stay at **512** or less in `BitchatBLEService.cpp`; 700
  breaks BLE service discovery (the app cannot find the characteristic).
- Two stacks: the ISR/MSP stack (2 KB, SoftDevice callbacks, canary `0xa5a5a5a5`) and the loop
  task stack (`-D LOOP_STACK_SZ=<words>`; 2048 words = 8 KB is the recommended value).
- The FreeRTOS high-water mark reads **inverted** on these boards ("min free" stays near
  800-1100 bytes whatever the stack size). Trust the canary headroom printed by
  `print_stack_usage()`, not the percentage.
- Stack competes with heap: the SoftDevice takes its BLE buffers from the heap, so if the
  board crashes on long BLE writes, **reduce** the stack. Keep more than 10 KB heap free.
- Long and compressed messages work on NRF52 through the static `miniz_tinfl` inflater (no
  heap); keep the packet path free of dynamic allocation.

## Bitchat BLE discovery

The app filters scans on the service UUID `F47B5E2D-4A9E-4C5A-9B3F-8E1D2C3A4B5C` in the
**main advertisement packet**, not the scan response.

## Debug output

The USB companion protocol shares the serial port, so the bridge prints nothing by default.
For a debugging session (not with a companion app attached) add `-D BITCHAT_DEBUG_SERIAL=1`
(`BITCHAT_DEBUG=1` and `BITCHAT_DEBUG_PACKETDUMP=1` imply it) to the env's build flags.

## Contributing upstream

- PRs to MeshCore go against its `dev` branch; open an issue first for impactful changes.
- No dynamic memory allocation except in setup/begin functions.
- Keep the existing brace and indent style; do not reformat existing code.
