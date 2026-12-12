# DeskOS release roadmap

## Release train

| Release | Product state | Repository state |
|---|---|---|
| **1.0 / RC1** | Published baseline (`v1.0.0`, corrected package `v1.0.1`) | Historical and complete |
| **1.2 / RC2** | Corrective release: working channel selection, mobile-style Contacts, complete parity ledger, actual-device screenshots, and explicit update/fresh-install downloads | Historical (`v1.2.0`) |
| **1.5 / RC3** | Secure BLE companion, signed local update/rollback, public-data QR sharing, diagnostics, and full-feature production activation | Historical (`v1.5.0`) |
| **1.6** | Compact Home, five Contacts sort modes, UI ownership cleanup, truthful simulator states, and touch/copy refinement | Historical (`v1.6.0`) |
| **1.7** | Branded animated opening, distinct DeskOS mark, and coherent product-wide palette | Historical (`v1.7.0`) |
| **1.7.1** | Direct repeater login, optional device-local passwords, command dashboard, and visible request results | Historical (`v1.7.1`) |
| **1.7.5** | Flood-delivered login, human-readable neighbours, manager return navigation, ten-minute lock, top-button wake/advert, and faster cached maps | Historical (`v1.7.5`) |
| **1.7.6** | Guided bridge/SD installation and adjustable local display time | Historical (`v1.7.6`) |
| **1.7.7** | Faster verified-advert admission and Contacts rendering | Historical (`v1.7.7`) |
| **1.7.8** | Dual MQTT uplink, Wi-Fi/BLE coexistence, live recency, map progress, and message time | Historical (`v1.7.8`) |
| **1.7.9** | Stable Wi-Fi/BLE memory ownership and fresh MQTT authentication time | Historical (`v1.7.9`) |
| **1.7.10** | Faster Contacts, retained maps, editable Observer region, hashtag channels, and reliable flood adverts | Historical (`v1.7.10`) |
| **1.7.11** | Crash-safe Wi-Fi/BLE mode switching and an automatic large phone-pairing PIN prompt | Included in `v1.7.12` |
| **1.7.12** | Stable BLE channel sync, visible channel/IATA controls, and live advert recency | Stable (`v1.7.12`) |
| **1.8.0-rc.1** | Radio timing and diagnostics audit, clearer startup/maps, and verified browser installation | Previous candidate |
| **1.8.0-rc.2** | Verify the written update image, reliable cancellation, and correct SD installation paths | Previous candidate; exact acceptance in the tagged release |
| **1.8.0-rc.3** | WadaMesh-guided Chats, paged Contacts and filters, Profile, quick replies, and clearer device controls | Previous candidate |
| **1.8.0-rc.4** | Conversation drafts, plain-text quoted replies and on-device clipboard | Previous candidate; radio BUSY stall reproduced after release |
| **1.8.0-rc.5** | Bounded radio recovery, confirmed companion sends, phone discovery/telemetry and reliable contact edits | Previous candidate; received-path label and phone telemetry restart reproduced |
| **1.8.0-rc.6** | Correct received hop counts and sufficient companion telemetry stack | Published corrective candidate |
| **1.8.0** | Production release of the 1.8 messaging, companion and update improvements | Production acceptance and exact artifacts recorded in the tagged release |
| **1.9.0** | Larger text, mentions, contact auto-add rules and optional automatic daylight saving | Acceptance and exact artifacts recorded in the tagged release |
| **1.9.1** | Verified streaming SD saves for retained history and preferences | Acceptance and measurements recorded in the tagged release |
| **1.9.2** | Background packet filtering/search and bounded 12-row pages | Exact build and device checks recorded in the tagged release |
| **1.10.0** | Saved keyboard layouts and accented Latin entry at both text sizes | Exact build and device checks recorded in the tagged release |
| **1.11.0** | Animated receive alerts for every enabled channel and DMs | Exact build and device checks recorded in the tagged release |
| **1.12.0** | Reliable startup SD writes and large opt-in presentation previews | Exact restart, radio and display checks recorded in the tagged release |
| **1.12.1** | Bridge-compatible card preparation, offline first setup and accurate map readiness | Published as `v1.12.1` |
| **1.12.2** | Background map transfers survive periodic SD checks, with a saved-tile count and separate storage wait diagnostics | Release evidence belongs to the tagged build |

The release firmware is the ordinary public product. A controlled peer, Wi-Fi
credentials, admin password, soak run, qualification firmware, or validation
receipt is not an RC2 requirement.

## 1.0 / RC1 record

Issue #71 records the original release. The `v1.0.1` packaging correction added
clear update and full-clean paths without changing the product line.

| ID | Delivered result | State |
|---|---|---|
| R1 | Production `core_1_0` firmware and end-user package | Complete |
| R2 | ESP32 app BIN, full clean 8 MB BIN, complete RP2040 UF2, checksums, and `START_HERE.md` | Complete |
| R3 | Windows and Linux instructions for existing DeskOS and blank/non-DeskOS devices | Complete |
| R4 | Published and freshly downloaded public assets | Complete |

The public `v1.0.1` assets matched their staged files byte-for-byte. Known RC1
UI defects became the bounded RC2 work; they do not rewrite the historical RC1
record.

DeskOS supports the configured Map as normal product use; it is not a
release-lab prerequisite.

## 1.2 / RC2: corrective mobile parity

[Issue #322](https://github.com/n30nex/DeskOS-MeshCore/issues/322) controls RC2.
The current Android/iOS comparison and accepted D1L adaptations are recorded in
[`DESKOS_MESHCORE_FEATURE_PARITY.md`](DESKOS_MESHCORE_FEATURE_PARITY.md).

| ID | Work | Completion predicate | Current state |
|---|---|---|---|
| C0 | Mobile baseline audit | Every user-facing mobile area and primary action has a DeskOS outcome or an explicit D1L adaptation | Complete in parity ledger |
| C1 | Shared UI structure | Dark touch shell, list/detail hierarchy, selection, and primary actions are consistent and discoverable | Complete |
| C2 | Channels and chat | Selecting `#Public` or another enabled channel opens its conversation; read, send, search, unread, and channel-management flows remain usable | Complete for #320 |
| C3 | Contacts and nodes | Search, Recent/A-Z/Role/Signal sorting, node detail/status, repeater/room management, and companion DM actions are directly reachable | Complete for #321 |
| C4 | Remaining parity | Home, DMs, Finder, PATH/TRACE, Map, Wi-Fi, radio/device settings, administration, storage, diagnostics, and Observer have a documented normal-use outcome | Complete in parity ledger |
| C5 | Actual-device README images | Production read-only framebuffer export yields fresh 480x480 Home, Channels, Contacts, Map, and Settings PNGs from the attached D1L | Complete for #323; Map shows 9/9 local SD tiles |
| C6 | Public package | Exact Actions build contains update BIN, full clean 8 MB BIN, one complete RP2040 UF2, checksums, and current end-user instructions | Complete |
| C7 | Publication | Merge RC2, tag/release it, download every public asset again, and match published checksums | Complete (`v1.2.0`) |

RC2 is complete. Internal test plans remain developer material and are not
shipped in the production package or firmware.

## 1.5 / RC3: full-feature release

RC3 activates the product work deliberately held outside the corrective 1.2
profile. Its source is [`RC3_BACKLOG.md`](RC3_BACKLOG.md):

- BLE companion completion (#324);
- advanced QR, deep-link, and sharing workflows;
- signed OTA/update/rollback and on-device recovery;
- broad UI architecture work;
- optional telemetry and diagnostic expansion; and
- remaining feature and documentation debt already recorded in the backlog.

The production Actions candidate uses the `full_feature` profile. Pull requests
compile and test that profile without receiving the update-signing secret;
trusted branch builds alone produce the signed release package.

## 1.6: daily-use refinement

DeskOS 1.6 keeps the 1.5 radio, BLE, storage, sharing, and signed-update
boundaries while improving the 480x480 product surface. Home now owns its
compact status bar and lock action, Contacts exposes search and five useful
sort orders, common actions use shorter labels, diagnostics fit without
clipping, and simulator state matches the full-feature firmware profile.

## 1.7: product identity

DeskOS 1.7 adds a non-blocking 3.2-second LVGL opening scene and applies the
DeskOS cyan, cobalt, lime, and charcoal palette across the complete interface.
The repository now carries the transparent production mark, deterministic boot
preview, and clearly labeled simulator images. The loader remains bounded and
falls through to Home if its small object tree cannot be allocated.

## 1.7.1: repeater management

DeskOS 1.7.1 puts **Login** beside managed repeater and room contacts, opens a
large masked password keyboard, and can remember a password per server on the
device. Authenticated sessions open a compact icon dashboard with focused
status, telemetry, neighbours, access, tools, room, and console pages. Every
request has a visible animated pending state and a persistent result. Saved
passwords are excluded from logs and exports and are removed when their contact
is forgotten or the device is factory-reset.

## 1.7.5: reliable remote management

DeskOS 1.7.5 sends every server login request by flood so a saved repeater can
be reached through another repeater without trusting a stale direct path.
Authenticated commands still use the normal learned route. Result pages return
to the signed-in manager, and Neighbours resolves saved names with readable age
and signal data. Cached map tiles render without network pacing. The display
locks after ten idle minutes, the lock screen owns the entire top layer, and the
top button wakes it or sends one normal advert on a deliberate double press.

## 1.7.7: faster radio-to-screen updates

DeskOS 1.7.7 publishes verified contact updates to the UI before ambient SD
persistence, then coalesces those writes through the existing retained-store
worker. User-initiated contact edits remain synchronous. Heard-node queries
also use an efficient library sort while retaining the same filters and order.

## 1.7.8: connectivity and screen-response repair

DeskOS 1.7.8 replaces the single status-only MQTT placeholder with the standard
two-broker MeshCore Canada packet uplink, using signed identity tokens and a
bounded handoff away from the radio/UI task. Wi-Fi and Bluetooth can coexist,
Recent Contacts reflects the current boot, map retries remain progressive, and
new channel messages retain a truthful local display time. A deliberate
top-button double press now sends one cooldown-protected flood advert.

## 1.7.9: connectivity stability

DeskOS 1.7.9 moves the Bluetooth host and Observer control allocations that do
not require internal RAM into PSRAM. Wi-Fi, BLE companion advertising, MQTT,
the radio, and the touch interface can therefore remain active together
without exhausting the ESP32-S3 internal heap. Observer also waits for a fresh
SNTP or authenticated companion clock before signing broker credentials.

## 1.7.10: radio-to-screen reliability

DeskOS 1.7.10 removes the synchronous top-button advert timeout, makes repeat
BLE pairing recover the exact stale bond, and reserves more internal memory for
encrypted companion traffic. Contacts uses a bounded presentation query and
lightweight sorting, while Map retains and resumes the current frame across
ordinary UI navigation. Observer gains an editable IATA region, Channels can
join standard hashtag-derived channels directly, and received messages fall
back to trusted local arrival time when the packet timestamp is unusable.

## 1.7.11: explicit connectivity modes

DeskOS 1.7.11 stops and releases one ESP32-S3 radio stack before starting the
other. Home Wi-Fi and BLE status icons now select that mode directly, and old
saved configurations with both enabled migrate to BLE mode. A phone connection
wakes the display and automatically shows the fixed six-digit MeshCore pairing
PIN in a large live panel.

## 1.7.12: companion sync and discoverability

DeskOS 1.7.12 moves BLE receive and transmit frame scratch space out of the
small NimBLE host-task stack and into PSRAM, preventing the phone's initial
channel synchronization burst from resetting the D1L. Channels always exposes
an **Add** entry, Connections names **MQTT / Observer** explicitly, and the
editable IATA field is labelled in place. Repeated verified adverts now update
boot-local recency and refresh Contacts without mutating retained identity or
location history.

The final 1.7.12 correction also exposes empty channel slots to phone clients,
reports actual DM acknowledgement references and delivery events, admits
authenticated repeater console replies, preserves valid UTF-8 responses, and
uses a fresh authenticated PATH response for subsequent server requests.
Login and unproven/stale routes retain flood delivery. The local production
package now includes the same preserving update and SD preparation helpers as
the standard production package, with explicit local provenance and the
existing signed-update identity.

## 1.8.0-rc.1: end-to-end release audit

This candidate corrects slow-profile transmit deadlines, local SNR units,
phone statistics, connected Wi-Fi signal refresh, map labels and label taps,
and the early loading display. Signed-update boot acceptance also requires a
working identity. The browser installation path recognizes DeskOS JSON,
waits for stored history to load, verifies radio readiness, reads the nested
SD status correctly, and treats SD setup as optional for preserving updates.
Fresh clean installation retains its three-stage verification.

Builds, protocol checks, hardware work, and packaging run locally at the
maintainer's request. Publication uses the exact validated source, signed
update bundle, public checksums, current documentation, product page, and
flasher catalog.

## 1.8.0-rc.2: signed-update acceptance

The updater now verifies the inactive flash contents against the signed digest,
honours cancellation until writing begins, and blocks another install while
waiting for reboot. Package destinations and instructions match the bridge's
`deskos/updates` directory. The update screen uses clearer progress text and
shows no install action while a write is active.

## 1.8.0-rc.3: standalone interface parity

WadaMesh is the maintainer-selected interface target. The existing
[parity record](DESKOS_MESHCORE_FEATURE_PARITY.md) now pins the reviewed source,
separates shipped workflows from remaining gaps, and documents D1L adaptations.
This candidate fixes unreachable Contacts rows with independent Saved and
Discovered pages, gives Chats a shared channel/DM landing, and adds editable
Profile and six quick replies. Device settings lead the menu, keyboard colours
are consistent, sleep intervals are selectable, and clock offsets support
quarter-hour regions. No new RF traffic follows from browsing or picking text.

## 1.8.0-rc.4: conversation continuity

Channel and DM composers restore exact-conversation drafts. The existing SD
worker coalesces saves without storage I/O on the UI task; unavailable or
failed storage remains visible. Drafts bind to the D1L identity and channel
history or full DM public key, including protection after older-image resets.
Copy/Paste is local to the D1L and clears on lock/restart. Quote reply prepends
a bounded plain-text excerpt without replacing the user's draft or sending.

Remaining target differences include mentions, localization/font scaling,
auto-add policy controls, and WadaMesh's separate Lua/web/remote applications.
The release record distinguishes implementation from physical acceptance.

## 1.8.0-rc.5: radio recovery and companion send errors

A physical RC4 radio BUSY stall left one channel message queued while the
phone displayed Sent; later attempts returned an error. The radio wait now
has a deadline, later SPI operations fail closed after a fault, and the owner
recovers the peripheral under the driver's IRQ claim before restoring its
saved RF settings. Companion channel sends wait for radio-owner acceptance
through the existing cancellable request path. Diagnostics expose recovery
and channel-command outcomes. The physical touchscreen retains its
asynchronous composer, and uncertain transmissions are not automatically
replayed after a radio reset.

The expanded official-phone check also adds nearby discovery and telemetry for
ordinary contacts/sensors to the BLE adapter. Contact edits now wait for
foreground storage ownership, preserving the existing durable-write and media
generation guarantees. Both new phone response formats have native byte-level
checks; physical acceptance belongs to the exact candidate release record.

## 1.8.0-rc.6: received paths and phone telemetry

The official-phone check of the published RC5 binary reproduced channel
messages showing 63 hops and a stack overflow when requesting an ordinary
contact's telemetry. RC6 encodes retained receive-path metadata instead of a
fixed marker, including multi-hop DMs, and gives the companion worker the same
stack budget as the radio owner. USB diagnostics expose its minimum free
stack so the physical test can verify the remaining margin. It preserves
existing message stores and does not erase already-cached phone history.

## 1.8.0: production release

The stable release collects the 1.8 candidate improvements: conversation
drafts, quotes and clipboard; paged Chats/Contacts and editable Profile/quick
replies; bounded radio recovery; confirmed phone sends and correct receive
paths; and signed local-SD updates with flash verification and rollback.
The final release record identifies the exact Actions package and physical
device observations. Missing remote responses must remain explicit.

Subsequent feature work remains separate: mentions, adjustable text size,
language/keyboard improvements, automatic daylight-saving handling,
selectable contact admission policies, and additional phone commands.
Optional sensors and the WadaMesh Lua/web/remote application suite are future
scope decisions. UI modularization (#6) and developer-check consolidation
(#17) remain maintenance work rather than stable-release requirements.

## 1.9.0: everyday controls and standalone parity

Standard/Large body text, a paged mention picker, role/distance auto-add controls,
and optional US/Canada or Europe/UK daylight-saving rules are implemented.
Settings keep the 1.8 identity envelope unchanged for preserving updates and
rollback. New contact preferences are tied to the current identity. Phone
clients share the same role/manual/hop policy, without contact eviction.

Remaining work: localization and keyboard layouts, structured cross-client
replies, other regional time rules, advanced phone commands, storage throughput,
and the optional sensors/application suite. Complete WadaMesh parity is not
claimed. Physical acceptance and exact artifacts belong in the tagged release.

## 1.9.1: storage responsiveness

Retained stores reuse the production bridge's verified file stream. One flush
and complete readback replace repeated 192-byte open/flush/close cycles, while
the existing temporary-file rename, card-generation checks and reset lineage
remain the commit boundary. Failed readback keeps the previous primary;
foreground cancellation remains bounded between transfer chunks. This closes
the repeated-flush issue, not every possible slow-card or remote-response case.

## 1.9.2: packet browser responsiveness

Packet filtering/search runs in a storage worker and never reads SD from the
touchscreen task. Twelve-row pages stop after one lookahead match instead of
counting the whole archive. Navigation, Pause and changed searches cancel the
old scan; card changes and history clears invalidate its results. Loading and
read failures remain visible. Localization, keyboard layouts, structured
replies, optional sensors and the wider WadaMesh app suite remain future work.

## 1.10.0: keyboard layouts and Latin entry

QWERTY, AZERTY and QWERTZ letter layouts are selectable and saved. A dedicated
accent page supports lower/uppercase Latin characters with bundled Standard
and Large glyphs. Changing layouts preserves existing inputs, cursors and
drafts. Two symbols pages make all printable ASCII reachable, including
password punctuation. Radio messages keep the 138-byte UTF-8 limit. This closes the initial
keyboard-layout gap; interface translations, additional scripts/input methods
and complete national desktop layouts remain future scope.
