# MeshCore DeskOS D1L 1.12.2 User Guide

## Presentation mode for a club demonstration

Open **Settings / Messaging / Notifications**. Set **Visual alerts: On**, then
turn **Presentation: On** and return Home. Send a message from another radio:
a large card shows its sender, channel and text, or its DM sender and text.
The display pulses and stays awake. Each new arrival gets about 6.5 seconds
on screen; tap the card to dismiss it sooner. A newer arrival replaces the
preview, while previous messages remain in their conversations.

Presentation mode also exposes private-channel and DM text. Turn it off after
the demonstration to restore private header alerts and your saved sleep timer.
Manual Lock, muted contacts and quiet hours still apply. While a dialog or
keyboard is open, compact alerts keep those controls accessible. The setting
survives restart, and Home shows **Presentation mode on** while it is enabled.

Accented Latin letters remain readable in the large preview. Long or heavily
line-broken messages fit the card with an ellipsis; open the conversation to
read the complete text.

## Receive animations in normal mode

An envelope banner briefly slides into the header when a new message arrives:
cyan for group messages on any enabled channel (including Public), lime for
DMs, and gold for a mixed burst. Authenticated room posts use the group alert.
It works while you are reading that conversation and does not interrupt typing
or navigation. It contains no message text or sender name.

Use **Settings / Messaging / Notifications / Cycle Alerts** for On, Quiet
hours or Off. Quiet hours are 22:00–07:00 using your display clock; an unavailable
clock stays quiet. Muted contacts remain silent. A locked or sleeping screen
stays asleep, and no old notifications play when you unlock it. Bursts share
one short animation, and duplicate packets and outgoing messages do not alert.

## Keyboard layouts and accents in 1.10.0

Open **Settings / Display & clock**, scroll to **Keyboard**, and tap to cycle
QWERTY, AZERTY and QWERTZ. The saved layout applies to text inputs and survives
restart. Switching it preserves open text, cursor position and letter case.

Tap **áé** or **ÁÉ** for accented Latin letters, **ABC/abc** for case,
**Back** for the alphabet, and **1#** for numbers/symbols. Backspace removes a
whole accented character. Standard and Large text both include these glyphs.
On the symbols page, **2#** opens the remaining punctuation, including dollar
signs, brackets and backslash. All printable ASCII characters are available.
The interface remains English. These are compact letter layouts, not full
national desktop keyboards or input methods for every script.

The composer still counts UTF-8 bytes: accented letters can use two or more.
Keep messages within 138 bytes. The existing too-long warning prevents sending
an over-limit message; layout/page changes never send a message.

## Packet history in 1.9.2

Packets loads filters and searches in the background. Pages contain up to
12 rows; `+` after the range means **Older** has more matches. **Newer** moves
toward recent packets. Loading may take time on SD. You can return Home,
change the filter or press **Pause** while a search is running; that cancels
the old search. A card/read error displays a retry message instead of an
empty result. Tap a filter to try again.

## Text, mentions, contacts and clock in 1.9.0

- **Settings / Display & clock / Text** switches body text and typing between
  Standard (14 px) and Large (18 px). Headings and map attribution retain their
  dedicated sizes. The setting persists; changing it does not clear drafts.
- In the composer, tap **@**, page through saved chat contacts and choose a name.
  DeskOS inserts `@[Advertised name] ` at the cursor. This is ordinary message
  text; names are not unique identities and recipient notifications depend on
  their client. Local aliases are not substituted for an advertised name.
  Names containing brackets cannot be represented and are omitted. Review the
  message and press Send. An over-limit mention leaves the draft unchanged.
- **Settings / Messaging / Auto-add contacts** controls roles (Chat, Repeaters,
  Rooms, Sensors) and hop distance. With role filters off, all roles are allowed;
  with filters on and every role off, new contacts require manual saving.
  Existing saved contacts continue to update. Filtering never deletes contacts,
  evicts a full contact book or hides verified nodes from Discovered. The policy
  is tied to this identity, so a factory reset starts with default admission.
- **Display & clock / DST** cycles Off, US / Canada, and Europe / UK. Set the
  standard (winter) UTC offset with **Time -15m / +15m**. The active offset and
  local clock appear above. Only select a rule if your location follows it;
  places without seasonal changes should keep Off. Other regional rules and a
  database of historical/local exceptions are not supplied. The rule applies to each message's
  timestamp, so winter history stays correct when viewed in summer. Radio,
  certificate and security timestamps remain UTC.

USB console equivalents: `settings set textsize standard|large`,
`settings set dst off|north-america|europe`, and `settings autoadd`.
`settings set autoadd <manual 0|1> <roles mask> <max_hops>` uses MeshCore role bits
2/4/8/16 and max_hops 0 for unlimited, 1 for direct, or N for up to N-1 hops.
Overwriting saved contacts is deliberately unsupported.

## Phone receive paths and telemetry in 1.8.0

Incoming channel messages report the received packet's hop count, including
zero hops when no repeater forwarded it. The radio path can differ from the
sender's physical distance. Messages already cached by the phone can keep
their old labels; the update does not erase phone chat history.

Requesting an ordinary contact's telemetry no longer exhausts the Bluetooth
worker stack and restarts the D1L. A remote peer must still permit and answer
the request for telemetry to appear.

## Radio and phone sending

DeskOS detects a radio that remains busy and attempts to recover it with the
saved RF settings. Recovery does not restart the whole device or replay a
transmission whose outcome is uncertain. Diagnostics show radio faults and
recovery counts; a radio that cannot recover remains unavailable.

Phone channel sends wait for the radio to accept the operation. A failed or
expired request returns an error and leaves the text available in the phone
app. Public channels do not acknowledge receipt from every listener; check
the conversation before manually resending. The firmware limit is 138 UTF-8
bytes, even if a phone client shows a larger allowance for a short node name.

## Messaging changes in 1.8.0-rc.4

- **Drafts:** closing a channel or DM composer keeps its text for that exact
  conversation. Prepared SD saves drafts after typing pauses; the status line
  says **Saving draft**, **Draft saved on SD**, or explains why saving is
  unavailable. Without SD, drafts last only until restart. Wait for the saved
  state before removing power. Unconfirmed SD writes can leave an older draft
  on the card; always check the conversation before resending after recovery.
- **Clear** removes the current draft. A successfully accepted Send clears it;
  a failed Send keeps it for an explicit retry. Opening, restoring or clearing
  a draft never sends a message. There is room for 72 drafts; a full store
  reports the problem rather than silently evicting another draft.
- **Quote reply:** open a channel message's detail or tap a DM bubble to expand
  its actions. The quotation is ordinary MeshCore text, such as
  `> Alice: Meet at noon? | `, placed before your existing draft. Long excerpts
  are shortened at a UTF-8 boundary and marked `...`. Edit and review the whole
  message, then press Send. A quotation that would exceed 138 bytes leaves the
  draft unchanged. A removed DM contact remains copyable but cannot be quoted
  into a new message until a valid contact is available.
- **Copy / Paste:** copy a message from its actions, or copy the current draft
  from the composer. Paste inserts at the cursor and preserves the surrounding
  text. Oversized or invalid text is refused without truncating the draft.
  This clipboard belongs only to the D1L; it is not shared with the phone and
  is cleared on lock or restart.
- Drafts are private SD data under `stores/drafts`. They are excluded from
  support exports and bound to this device's public identity, so moving the
  card to a different identity does not restore them. Factory reset fences old
  drafts without formatting the card. The clipboard is never stored on SD.

## Interface changes in 1.8.0-rc.3

- **Chats** opens channels and recent direct messages together. Tap a channel
  or DM to open it; **Add** manages channels and **DMs** opens the dedicated list.
  Its **Previous / Next** buttons browse five conversations at a time. Paging
  does not mark messages read or send anything; opening a thread marks it read.
- **Contacts → Saved / Discovered** switches between your saved contacts and
  other heard nodes. Use **Search contacts**, the role filter, and **Sort**;
  **Previous / Next** reaches all matching entries in pages of 12. The heading's
  heard total includes saved nodes and agrees with Home; the range counts only
  the current filtered view. **Clear heard** still needs a second deliberate tap.
- **Settings → Profile** edits the node name while preserving its identity.
  **Location** opens the existing location control; **Advertise** opens the
  explicit Nearby/Wide Area choice. Merely opening Profile sends nothing.
- **Quick replies** appears in the composer and under Messaging in Settings.
  Six replies can be edited and saved locally, with up to 80 UTF-8 bytes each.
  An empty reply clears that slot. Choosing a reply in the composer inserts at
  the cursor; review it and tap **Send**. If it would exceed the message's
  138-byte limit, the draft stays unchanged. Quick replies survive a preserving
  update and are cleared by an explicit factory reset.
- **Display & clock** offers 30 seconds, 1, 2, 5 or 10 minutes, or Off for the
  display timeout. Time controls adjust the fixed UTC offset by 15 minutes;
  optional automatic daylight-saving rules are available in 1.9.0.

Settings starts with Profile, Radio and Display & clock. Scroll to Connections,
Storage & maps, Messaging, Tools and Support for the other controls. **About**
opens diagnostics. The **Tools** shortcut jumps to packets, diagnostics and the
terminal; page controls also appear below long Contacts lists. References to the older Channels navigation below describe
the channel part of the current Chats page.


This guide covers the production `full_feature` firmware with `conditional` SD
history for the Seeed SenseCAP Indicator D1L. DeskOS is a non-forwarding
MeshCore client: it sends and receives user-requested traffic but does not
repeat other devices' traffic.

DeskOS 1.12.2 includes secure BLE companion access, public-data QR sharing,
signed local updates with rollback, touch-first repeater management, and the
guided bridge and SD installation path. The remaining intentional limits and
D1L adaptations are in
[`KNOWN_LIMITATIONS.md`](KNOWN_LIMITATIONS.md) and
[`DESKOS_MESHCORE_FEATURE_PARITY.md`](DESKOS_MESHCORE_FEATURE_PARITY.md).

## First start

The initial loading bar advances while DeskOS restores saved settings and
history. A populated SD card can take tens of seconds to load. Keep power
connected until the readiness screen appears.

Every boot begins with a full-screen readiness check. It shows live progress
for **Display**, **Identity**, **Radio**, **Storage service**, and **UI** and
does not uncover Home until all five essential rows are green. Prepared
SD-card and NRCan map-provider status is also shown explicitly: missing or
unprepared media is reported separately. A missing map provider no longer
blocks Home on a device that already finished setup.

An already-configured device proceeds to Home without changing its retained
settings. A factory-fresh device opens the first-start wizard:

1. Enter an explicit device name. The field starts blank, and setup cannot
   invent or accept the factory placeholder as the completed name.
2. Optionally enter manual decimal latitude and longitude, or choose **Skip**.
   DeskOS contains no baked-in location.
3. Optionally enter a Wi-Fi network and masked password, or choose **Skip** for
   offline use. The password field is wiped when the page is left.
4. Confirm the fixed Canadian production preset:
   **910.525 MHz, BW 62.5 kHz, SF7, CR5**.
5. Verify the required SD and map readiness. Prepare the FAT32 card on a
   computer; DeskOS firmware never formats cards. The prepared-card workflow
   installs the authorized NRCan manifest at `map/offline-provider.json`.
   **Continue** unlocks when storage and the offline provider are ready.
   You can skip both location and Wi-Fi. No map tile has to download.
   If an older setup left a file named `manifest.json.bad`, keep it as a
   backup. Power off, back up the card and run the current preparation tool
   on your computer. Do not rename the rejected file back or reformat the card.
6. Review the initial **Public**, **#bot**, and **#test** channels, then choose
   **Finish setup**.

Wi-Fi remains optional for offline MeshCore use. The prepared FAT32 card and
an offline-authorized provider file are required to finish first setup.

If a mounted card has an unreadable provider, choose **Use built-in Canada
maps** at step 5. To switch later, tap **Map / Options / Map source**.
**Canada** uses the NRCan settings in the firmware. **SD card** uses the
provider file on your card. The choice survives reboot and does not replace
an existing provider file. Wi-Fi and a saved location can resume downloads.
The card is still required for storage.

The USB commands are `map provider select canada`, `map provider select card`
and `map provider status`. Verify `provider_refresh_ok` after a few seconds.
An inconsistent read warrants checking the card separately. A rejected
cache manifest still requires the preparation tool.

The dock is **Home**, **Chats**, **Contacts**, **Map**, and **Settings**.
Home uses those same four destination names, so the card you open matches the
selected dock tab. Lists and long pages scroll vertically.

A factory-fresh DeskOS does not advertise before onboarding is complete. When
the entered name is saved, DeskOS starts MeshCore receive and queues the first
signed flood advert for that retained identity. Later boots queue that advert
only for an already-onboarded device. This lets nearby clients attribute later
Public messages instead of showing only `Unknown`.

On first setup, DeskOS adds the standard interoperable `#bot` and `#test`
channels while keeping Public selected. Retained configured devices are not
reseeded.

## Messages, channels and direct messages

The Public channel is always configured. Open **Chats** and tap Public or
any other enabled channel to select it and immediately open its conversation.
Choose **DMs** for private conversations with verified contacts.
Use the channel controls to create or import, select, enable, rename, make
default, and remove with local confirmation. A selected channel can display a
one-time QR containing only its supported public import URI.

To join an interoperable hashtag channel, choose **Add** and enter its exact
name beginning with `#`, such as `#chat`, `#yyc`, or `#yyc-weather`. DeskOS
derives the standard MeshCore channel secret from that exact hashtag. Names
without `#` create a new private channel with a random secret instead.

Public and channel views support send, receive, retained history, search and
unread state. Public display names have the `sender_name_unverified` boundary.
A displayed name never alias-matches into a direct-message destination.
Direct-message compose requires the
complete public key of a retained verified chat contact. Heard-only, truncated,
mismatched and non-chat identities remain read-only.

DM rows report queued, transmitted, acknowledged, retrying or failed state.
Opening or refreshing a thread does not silently retry a failed message.

## Contacts, Finder, Ping and TRACE

Contacts can be imported from the USB console with
`contacts import <meshcore-uri>`. The touchscreen list shows every saved
contact. Use **Search** to match name, role, fingerprint, or public key, and use
**Sort** to cycle **Recent**, **A-Z**, **Role**, and **Signal**. Selecting a row
opens a plain-language summary of its node ID, route, signal quality, and
last-heard path. Verified chat contacts expose **Message** and **Contact
options**; rename, favorite, mute, export, and confirmed removal stay under
Contact options.

**Message** opens the existing DM composer/thread for a verified Chat or
Companion contact. **Manage** opens node detail for a Repeater or Room and
provides its status/login workflow even when the contact has no current
heard-node row. **Export QR** displays only the selected contact's supported
public MeshCore URI and clears the temporary payload after rendering.

The same Contacts area provides:

- **Find** sends a zero-hop discovery request and lists returned full keys,
  role and there/back SNR. Finder results are unverified until a signed advert
  is received and therefore are not automatically promoted to contacts.
- **Ping** on a repeater sends a direct zero-hop TRACE.
- **PATH/TRACE** on a verified contact displays pending, timeout, reply, RTT,
  RSSI and hop SNR state.
- **Clear heard** requires confirmation and removes the retained heard-node
  list without deleting saved contacts.

Ordinary inspection, scrolling, filtering and refresh are RF-silent.
The retained list is bounded to 512 nodes. At capacity, only an unlocated
least-recent entry may be replaced. A node with a valid signed-advert location
stays on Map until you explicitly clear the node list; if all 512 entries are
located, a new fingerprint is rejected rather than evicting a marker.

## Map

The D1L has no onboard GPS. The GPS/location boundary is explicit: set the
device location from the Map location workflow. An unconfigured device shows
one highlighted **Set up** action; map attribution and node-location status
appear only after a trusted map center exists. DeskOS centers on that
configured location and plots only valid signed peer-advert coordinates.
Markers follow the bounded retained-node list and update when newer signed
data replaces an advert.

Interactive Map supports one-finger pan, **-**, **+**, and **Center** from zoom
8 through 18, limited by the selected provider.
Completed tiles are reused from SD.
Opening and closing Map Options keeps the current frame in memory. Returning
to the same view resumes an interrupted healthy tile pass from the SD cache
instead of restarting all nine tiles.

The built-in OpenStreetMap Standard source displays
`(c) OpenStreetMap contributors` and fetches only the visible current-view 3×3
at one zoom per visible generation while Map is open. Read-only Map probes
never request tiles. Authorized-provider background prefetch pauses while the
interactive Map is open and resumes after it closes.

**Map > Options > Cache status** shows how many tiles the background worker
has saved since startup. The count excludes tiles opened from the card and
downloads for the current view. It survives pauses and changes to the planned
area, and resets when the D1L restarts. The count describes work completed
during this session. It does not measure how much of the area is available
offline. Leave Map for Home to let automatic downloads continue. If saved
drafts are still loading, background maps give them priority for up to two
minutes after startup. The visible map is available during that time.

Automatic download starts in the background only when all of these are true:

- a device location is configured;
- Wi-Fi is enabled and connected;
- SD-backed Map storage is ready;
- the installed provider manifest explicitly permits offline storage and
  background prefetch.

The download bounds include the device location and signed nodes no farther
than 200 km, plus a small edge margin. DeskOS selects the highest zoom from
8–18 that fits the provider and card budget. Map data may use at most 60% of
the card and must leave at least 8 GiB outside the Map allocation. A provider
without explicit prefetch permission remains visible-view-only.

Provider attribution is shown on-device and must remain with distributed map
data. Do not configure a service whose license or tile policy forbids offline
storage or bulk/background retrieval.

## Wi-Fi

Open **Settings → Connections → Wi-Fi** to scan, save profiles, select one,
delete one, connect, disconnect or re-enable automatic reconnect. Passwords
are never printed by status, logs or exports.

Mesh messaging does not require Wi-Fi. If Wi-Fi is unavailable, cached Map
tiles remain usable and RF chat continues.

## Local clock

Open **Settings -> Display & clock** and use **Time -15m** or **Time +15m** to adjust the
displayed local clock in 15-minute steps. The selected fixed UTC offset is saved
across restarts. Mountain Time uses UTC-7 in standard time and UTC-6 in
daylight time.

Keep DST Off for manual adjustment, or choose a supported rule above. Adjust
the offset when the clock changes. This setting changes only human-readable
display time; radio, security, ordering, and retained protocol timestamps stay
in UTC.

## BLE companion

Tap the **BLE** status icon on Home, or open **Settings -> Connections -> BLE**.
DeskOS switches to Bluetooth mode and safely turns Wi-Fi off. When a phone
connects, the display wakes and opens a large six-digit pairing prompt
automatically. Enter that PIN in the MeshCore app. Use **Forget** to remove the
retained bond before changing owners or clients.

Transport does not become ready until the connection is encrypted,
authenticated, bonded, and subscribed to notifications. The implementation
uses the official MeshCore service/RX/TX UUIDs and presents the existing
three-byte companion protocol to the single-owner MeshCore runtime. Wi-Fi and
BLE do not run together. Tap the **Wi-Fi** status icon to leave Bluetooth mode
and restore online maps and Observer/MQTT; RF messaging and cached maps continue
to work in either mode.
If the same phone presents an expired bond, DeskOS replaces that phone's bond
and retries pairing instead of restarting the device or clearing other peers.

The BLE client can use normal supported messaging, contact, channel, time,
radio, advert, and status operations. Private-key import/export, remote reboot,
and factory reset fail closed over BLE. Pairing secrets and private material
are not written to status, logs, screenshots, or exports.

## Signed local update and rollback

Each trusted release package includes one matching set under `update/`:

```text
d1l-update.manifest
d1l-update.sig
d1l-update.bin
```

Copy all three files from the same release to `deskos/updates/` on the prepared
SD card, inside its existing `deskos` directory. Open **Settings -> Signed Update**, choose **Install from SD**, and tap
the second confirmation within five seconds. DeskOS verifies the product,
target, partition-table hash, image size/hash, signer, Ed25519 signature, and
anti-downgrade security sequence before writing the inactive slot. It also
checks the bytes read back from flash before selecting that slot for boot.
Cancellation is available until writing starts. Once the update is ready,
restart before attempting another install. Updates cannot be triggered over RF.

When the write completes, choose **Reboot to Update** and confirm it. The new
image starts in pending-verification state. A successful normal boot confirms
it; a failed boot rolls back to the previous working slot. The update screen
reports that rollback. SD updates can take tens of minutes; keep D1L powered
until the reboot prompt appears. The published USB
app BIN and full-clean 8 MB BIN remain the recovery paths if local update is
unavailable.

## Repeater and room administration

The administration capability uses an exact verified Repeater or Room key and
a masked password. Choose **Login** beside a saved repeater or room contact, or
open its detail and choose **Login**. DeskOS opens a large password field and
on-screen keyboard. Choose **Admin** after entering a password, or **Guest**
without one for read-only access. **Save On** remembers a non-empty password
for that server on this D1L after login succeeds; **Forget** removes it.

After authentication, DeskOS opens a command dashboard rather than returning
to the contact list. The server reports the session permissions (guest,
read-only, write or admin). Logging out or switching targets clears volatile
session authority. Nested status and command pages use one **Back** action to
return to the manager. **Sign out** ends the session; cancelling a pending
request also says clearly that it signs out.

The on-device admin surface provides:

- login, logout, session state and selected route;
- a compact icon dashboard with focused management pages;
- detailed status/counters and telemetry;
- paged neighbours;
- ACL query and confirmed ACL mutations;
- bounded authenticated CLI request/reply;
- device, radio and advert queries/mutations with local confirmation;
- room posts and current-session transcript.

Every request opens a visible animated working state and then leaves its result
on the relevant page. Guest/admin role checks are enforced locally and by the
remote response. Passwords are never logged or exported. Unsaved and temporary
password input is wiped; saved passwords are device-local and are removed when
the contact is forgotten or the device is factory-reset. Sensitive replies are
redacted and volatile confirmation input is wiped. Remote mutations require a
second local confirmation.
The exact role-aware command surface and USB wrapper syntax are listed in
[ADMIN_REMOTE_CLI_ALLOWLIST.md](ADMIN_REMOTE_CLI_ALLOWLIST.md). Commands
outside that list fail closed.

## SD-first storage and degraded mode

DeskOS uses SD as the primary store for message history, contacts/nodes,
routes, packets, Map tiles and exports. Default NVS holds bounded device,
configuration, boot/recovery and diagnostic metadata, including identity,
Wi-Fi, channel definitions, Observer configuration, display/time, crash and
reset state. Retained history is not redirected there.

- The firmware never formats an SD card.
- Prepare a 32GB-or-larger FAT32 card with the browser flasher or checked-in
  `scripts/prepare_deskos_sd.py` workflow. The first-start flow requires
  the authorized NRCan provider manifest for background/offline Map download.
- Foreign, non-FAT32 or unmountable media is preserved and reported.
- A missing/unusable card activates a prominent degraded notice.
- Degraded mode keeps basic live RF Public/channel/DM chat available in a
  live-only session, but retained history, Map download/cache and exports are
  unavailable.
- DeskOS does not silently redirect history into default NVS.

Use **Settings → Storage** before removing media or diagnosing a card.

## Diagnostics and Observer

**Settings → Diagnostics → Packet log** provides a bounded parsed packet list,
filters, search, detail and raw preview. The event terminal provides a bounded
structured log without credentials or remote command secrets. Basic board,
radio, storage, Wi-Fi, Map and crash state is available under Diagnostics.

Observer is optional and uses secure WSS/MQTT TLS, QoS 1, and bounded queues.
When enabled, it publishes received packet payloads and health to the redundant
`mqtt1.meshcore.ca` and `mqtt2.meshcore.ca` endpoints under the selected
three-letter region (`YKF` by default). Edit the **Observer region** field to
the local IATA code, such as `YYC`, and choose **Save** before enabling uploads.
**Observer status** shows each link.
An optional secure custom broker can be added over USB. The D1L does not repeat
traffic on RF, and private keys and saved contacts are never published.

## Useful USB diagnostics

Phone diagnostics now report separate direct/flood packet counts, local radio
signal, a recent sampled noise floor, and airtime calculated from frame length
and radio settings. The board reports local SNR in whole dB. The D1L has no
battery sensor; the phone protocol uses a full-battery equivalent for this
externally powered device. Wi-Fi signal strength refreshes while connected
without a scan. The phone's **View Telemetry** uses that same wired-power
equivalent; its voltage value is a compatibility value, not a sensor reading.
Environmental telemetry remains unavailable on this build.

The console emits bounded JSON. Start with:

```text
version
health
board
settings get
mesh status
radio get
identity status
storage status
messages unread
nodes
routes trace status
wifi status
map tiles status
admin status
observer status
terminal status
crashlog
```

`help` lists the active allowlist. RF transmission, remote mutation, evidence
clearing, reboot and factory reset require explicit actions or confirmation.
The supported `ui tab <name>` product-navigation command is equivalent to a
local screen navigation: it wakes the display and clears the ordinary
tap-to-unlock idle cover before showing the requested page. It does not bypass
first-start setup, protected actions, or confirmation prompts.

DeskOS 1.5 also provides a read-only production framebuffer export for support
and documentation. It copies the current 480x480 RGB565 screen only; it cannot
transmit RF, format storage, or enable developer/qualification behavior. From a
repository checkout with `pyserial` and Pillow installed:

```sh
python scripts/ui_capture_d1l.py \
  --port /dev/serial/by-id/usb-1a86_USB_Serial-if00-port0 \
  --prep-command "ui tab home" \
  --png-out deskos-home.png \
  --out deskos-home.json
```

Valid tab names include `home`, `messages`, `nodes`, `map`, and `settings`.
Review the screen before capture: locations may be shown, but do not publish
private-message content, passwords, keys, or admin credentials.

## Installation

Use the guided browser flasher or the published DeskOS D1L 1.12.2 download and
follow its `START_HERE.md`.

The browser waits for DeskOS to finish startup and verifies its exact build,
radio, display, and storage report. An existing installation can finish a
preserving update without an SD card; retained history and cached maps need
prepared storage. A fresh clean installation still requires the complete
ESP32, RP2040 bridge, and prepared-card setup.
On Linux, select the D1L only through the stable by-id path:

```text
/dev/serial/by-id/usb-1a86_USB_Serial-if00-port0
VID:PID 1a86:7523
```

Never substitute `/dev/ttyUSB*` or a guessed Windows COM assignment. Normal
installation preserves NVS and never formats the SD card.
