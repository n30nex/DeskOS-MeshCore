<p align="center">
  <img src="branding/deskos-mark-512.png" width="180" alt="DeskOS touch-display mesh mark">
</p>

<h1 align="center">DeskOS MeshCore</h1>

<p align="center"><strong>A bright, touch-first MeshCore desk for the SenseCAP Indicator D1L.</strong></p>

DeskOS **1.12.2** is the stable release for the SenseCAP Indicator D1L.
It uses the production `full_feature` profile with conditional SD-primary retained history
(`conditional` storage mode).

[Stable release](https://github.com/n30nex/DeskOS-MeshCore/releases/tag/v1.12.2)
· [Browser flasher](https://flasher.canadaverse.org/)
· [User guide](docs/USER_GUIDE_D1L.md)
· [Product page](https://canadaverse.org/deskos/)

The previous stable release is
[1.12.1](https://github.com/n30nex/DeskOS-MeshCore/releases/tag/v1.12.1).

## What is new in 1.12.2

Routine SD checks let background map downloads finish. Open **Map > Options >
Cache status** to see how many tiles DeskOS has saved in the background since
startup. The map on screen still takes priority, and a busy history writer no
longer counts as a card timeout. See the [release notes](docs/RELEASE_NOTES_1.12.2.md).

## What is new in 1.12.1

Fresh installations now prepare the map cache expected by the existing RP2040
bridge. The setup wizard checks offline map settings even if you skip location
and Wi-Fi. Existing installations can return to Home while map settings need
attention. Switch to **Canada** under **Map / Options / Map source** to use
the built-in NRCan settings without replacing the file on your card. No bridge
update or card reformat is needed for this fix.

See the [release notes](docs/RELEASE_NOTES_1.12.1.md) and
[card recovery instructions](docs/D1L_SD_CARD_GUIDED_INSTALL.md#recover-a-card-from-an-earlier-install).

## What is new in 1.12.0

Startup SD writes now use a realistic bounded deadline and match late replies
by request ID. Verified writes, recovery and error reporting remain intact.

For a club demonstration, turn on **Messaging / Notifications / Presentation**.
Incoming channel messages and DMs show a large sender/message card with a
colour pulse, and the screen stays awake. Tap to dismiss; the next message
gets a fresh reading interval. This mode shows private message text, so turn
it off afterward. Normal mode keeps private header alerts.

See the [1.12.0 release notes](docs/RELEASE_NOTES_1.12.0.md) for scope and the
tagged release for exact startup, radio and display checks.

## What is new in 1.11.0

Incoming messages now show a brief animated envelope banner in the header:
cyan for group messages on any enabled channel, lime for DMs, and gold when
both arrive together. It leaves your current screen, draft and cursor alone.

The animation follows genuine new receives, including a conversation already
open on screen. Duplicate packets, outgoing messages and restored history do
not trigger it. Muted contacts, Off and quiet-hours settings remain respected;
a sleeping screen stays asleep. See the [release notes](docs/RELEASE_NOTES_1.11.0.md).

## What is new in 1.10.0

Choose QWERTY, AZERTY or QWERTZ under **Display & clock / Keyboard**. The
layout is saved and applies across text inputs without clearing their text or
moving the cursor. Tap **áé** for accented Latin letters, use **ABC/abc** for
case, and **Back** to return to letters. Accents render in Standard and Large
text. The interface remains English and messages retain their 138-byte limit.
The **1# / 2#** pages include all printable ASCII punctuation for messages,
passwords and other text inputs.

See the [1.10.0 release notes](docs/RELEASE_NOTES_1.10.0.md) for scope and the
tagged release for exact build and device acceptance.

## What is new in 1.9.2

Packet filters and searches load in the background so the touchscreen can
keep responding. Pages show 12 rows; a `+` beside the page range means older
matches are available. Changing filters, pausing or leaving Packets cancels
the pending search. Card errors are shown explicitly with a retry action.

See the [1.9.2 release notes](docs/RELEASE_NOTES_1.9.2.md) and tagged release
for the exact build and hardware checks.

## What is new in 1.9.1

SD history saves use the bridge's existing verified transfer instead of
reopening and flushing the card for every small chunk. The complete temporary
file is read back and checked before it replaces the saved copy. Cancellation,
card-change checks and recovery of the previous copy remain in place.

See the [1.9.1 release notes](docs/RELEASE_NOTES_1.9.1.md) and tagged release
for measurements and the exact device checks.

## What is new in 1.9.0

- **Larger text:** choose Standard or Large under Display & clock. Body text,
  inputs and keyboard characters update without clearing an open draft.
- **Mentions:** the composer's **@** button inserts a saved chat contact's
  advertised name at the cursor. Paging reaches the whole saved list; nothing
  is sent until you press Send.
- **Auto-add contacts:** choose which roles and hop distances may enter Saved.
  Other verified nodes remain in Discovered, and existing contacts still update.
  Compatible phone clients can read and change the same policy.
- **Automatic daylight saving:** optional US/Canada or Europe/UK rules adjust
  the display clock and message times while radio/security clocks remain UTC.
  The configured offset is standard time; fixed-offset operation stays default.

The [1.9 release notes](docs/RELEASE_NOTES_1.9.0.md) and tagged release describe
acceptance and remaining limits.

## Included from 1.8.0

- **Received hop counts** use the saved packet path. A nearby Public message
  no longer appears as 63 hops because of a fixed companion placeholder.
- **Contact telemetry** has enough Bluetooth worker stack for identity checks
  and encryption, fixing the restart reproduced with the official phone app.

- **Radio recovery** bounds a stuck BUSY signal and resets the radio with its
  saved RF settings. It does not restart the whole D1L or resend an uncertain
  transmission. Hardware recovery state is visible in diagnostics.
- **Phone channel sends** wait for the radio owner to accept the transmission.
  A stalled or unavailable radio produces an error instead of an early success
  reply, and expired requests cannot be sent later.

- **Conversation drafts** survive closing and reopening the composer, and save
  to prepared SD storage after typing pauses. Each draft belongs to the exact
  channel history or DM public key and this D1L's identity. Without SD, the UI
  says the draft is kept only until restart.
- **Quote reply** adds a short, editable plain-text excerpt before your draft.
  **Copy / Paste** uses an on-device clipboard and inserts at the cursor. Neither
  action transmits; the existing 138-byte Send checks still apply. The clipboard
  clears on lock and restart.

- WadaMesh is the interface parity target, with its exact reviewed revision and
  remaining differences in the [feature matrix](docs/DESKOS_MESHCORE_FEATURE_PARITY.md).
- **Chats** brings channels and recent direct messages onto the same page;
  the DMs list pages through every conversation in the retained message store.
- **Contacts** separates Saved and Discovered, adds role/favourite filters, and
  pages through every matching entry. Home and Contacts agree on heard totals.
- **Profile** exposes the node name, public identity, location and advert entry.
- Six editable **Quick replies** insert at the cursor for review before Send.
- Switching to Bluetooth closes Observer connections before releasing Wi-Fi,
  preventing a crash during an active MQTT connection attempt.
- Settings leads with device controls; keyboards use the dark palette. Display
  timeout offers 30 seconds through 10 minutes, and clock offsets use 15-minute steps.

- Signed SD updates verify the written flash image, honour cancellation before
  writing, and use the correct `deskos/updates` folder with clearer progress.
- The phone app's **View Telemetry** recognizes the D1L's local response.
- Slow LoRa profiles get a transmit deadline that covers their actual frame
  airtime; normal fast profiles retain the existing recovery deadline.
- Local SNR uses the correct units, and phone diagnostics show signal,
  direct/flood packet counts, receive errors, and calculated airtime.
- Wi-Fi signal updates without requiring a scan.
- A loading bar advances while saved history is restored.
- Map labels fit their space, avoid controls, preserve UTF-8 names, and open
  node details when tapped.
- The browser recognizes DeskOS JSON, waits for startup, verifies radio and
  identity readiness, and reads the correct SD status.
- An ordinary update can finish without optional SD storage. Fresh clean
  installations retain the complete three-stage verification.

See the [release notes](docs/RELEASE_NOTES_1.8.0.md) for the full
change and validation record. Earlier releases remain documented in the
[roadmap](docs/ROADMAP.md) and their release notes.

## Everyday use

The dark 480×480 touch interface has **Home**, **Chats**, **Contacts**,
**Map**, and **Settings**. It supports public and hashtag channels, direct
messages with acknowledgement state, contact search and sorting, discovery,
Ping and Trace, and authenticated repeater/room management.

Secure Bluetooth connects the official MeshCore phone app. Wi-Fi supports maps
and the opt-in Observer/MQTT uplink. Wi-Fi and Bluetooth are explicit exclusive
modes; cached maps and mesh messaging remain available in Bluetooth mode.

DeskOS is a non-forwarding client. Prepared FAT32 storage and the paired RP2040
bridge provide retained history and map caching. Missing storage is reported
as live-only operation, without silently moving history into default NVS.

## Install

Download the complete release ZIP, extract it, and open **START_HERE.md**, or use
the [guided browser flasher](https://flasher.canadaverse.org/).

- **Existing DeskOS:** choose the preserving update. The installer verifies the
  application before selecting its boot slot and preserves identity, contacts,
  settings, and SD data.
- **Fresh clean installation:** the full 8 MB image replaces ESP32 identity and
  settings. Complete the ESP32, RP2040 bridge, and prepared-card stages.
- **RP2040 bridge:** hold BOOTSEL while connecting its USB side and install the
  complete production UF2. The same UF2 serves update and fresh-install paths.
- **SD preparation:** use an already-formatted FAT32 card. Preparation adds only
  missing, verified files; it never formats the card or replaces different files.
- **Signed local update:** copy the matching manifest, signature, and app image
  under `deskos/updates/` on the prepared card, then use **Settings → Signed Update**.

The D1L can take tens of seconds to restore a populated card. Keep power and
USB connected while its loading/readiness screens finish.

Linux hardware operations use the stable D1L identity:

```text
/dev/serial/by-id/usb-1a86_USB_Serial-if00-port0
VID:PID 1a86:7523
```

Do not substitute a guessed `/dev/ttyUSB*` path. See the
[guided installation notes](docs/D1L_SD_CARD_GUIDED_INSTALL.md).

## Interface and support

The [physical 1.7.5 reference gallery](docs/screenshots/device-1.7.5/README.md)
records the earlier on-device interface. Historical and simulated images are
labelled with their own versions; they are not current-candidate test evidence.

The [user guide](docs/USER_GUIDE_D1L.md) covers the current controls, USB support
commands, settings, and recovery. The [feature matrix](docs/DESKOS_MESHCORE_FEATURE_PARITY.md)
and [known limitations](docs/KNOWN_LIMITATIONS.md) explain the D1L adaptations.

## Security and recovery

Bluetooth requires authenticated, encrypted, bonded communication. It cannot
export/import private keys, factory-reset the D1L, or reboot it remotely.
Sharing is an explicit owner action. Signed SD updates verify the release and
require local confirmation before writing the inactive slot; an unhealthy
pending image rolls back. USB remains the recovery path.

The D1L has no onboard GPS or battery sensor. The UI is English-only. Remote
administration remains capability-gated, with local confirmation for changes.
See the [companion notes](docs/COMPANION_3BYTE_COMPATIBILITY.md).

## Build and release

Builds and checks run locally on the Pi 5 when requested by the maintainer.
Use the pinned ESP-IDF image, RP2040 core, exact source commit, production
profile, and existing update signer. The public package contains ESP32 update
and clean images, a complete RP2040 UF2, a signed update, checksums, source
provenance, an SBOM, and end-user instructions.

See [build provenance](docs/BUILD_PROVENANCE_D1L.md) and the
[release checklist](docs/RELEASE_CHECKLIST.md). Device backups, credentials,
private messages, and internal test material never belong in release assets.
