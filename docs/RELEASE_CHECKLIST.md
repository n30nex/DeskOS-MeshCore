# DeskOS D1L release checklist

This tracks public product deliverables. Controlled peers, credentials, admin
passwords, soak runs, internal evidence, and qualification firmware are not
release deliverables and must not appear in the public package.

The current production profile is `full_feature` with `conditional` storage:
SD-primary retained history when prepared storage is ready, visible live-only
operation otherwise, and without silent default-NVS fallback. Historical RC2
artifacts remain bound to their original `core_1_0` profile.

## 1.12.2 background map downloads

- Confirm that automatic downloads wait for startup draft restoration and
  resume as soon as it finishes, with a two-minute upper limit.
- Confirm that periodic status polls allow a background transfer to finish.
  Check that forced saves, storage maintenance and visible Map still take priority.
- Verify the saved-tile counter survives pauses, counts only successful new
  background saves, and starts over on reboot. Check that a deferred probe
  preserves the last actual SD result.
- Install the signed preserving update on the D1L. Check storage, radio,
  identity, history and provider choice, then verify the public downloads.

## 1.12.1 fresh installation repair

- Compare the prepared cache and root manifests to the deployed RP2040 payload.
  Check that the desktop and browser tools agree and refuse conflicting files.
- Test skipped location, offline startup, invalid providers, and missing or
  changed package files. Preserve existing custom map settings and history.
- Verify the exact signed build, a preserving D1L install, provider and storage
  diagnostics, and the real browser console. Record any untested clean-install
  hardware steps separately. Never reset a user's device to test onboarding.
- Publish matching documentation, flasher assets and recovery guidance.

## 1.12.0 startup storage and presentation release

- Reproduce a slow card write and late-response sequence in the native UART
  reader; require correct request matching without resends or extended read deadlines.
- Restart the exact production candidate repeatedly on the D1L and require
  zero new startup SD write failures, healthy stores and preserved identity/data.
- Exercise presentation preferences, accented 24-pixel text, message replacement,
  tap dismissal, private normal mode, lock/quiet suppression and dialog fallback.
- Receive real Public, another enabled channel and DM messages; verify previews,
  the backlight pulse and retained conversations on the physical D1L.
- Publish exact signed assets and update the guide, website, flasher and
  operations records. Preserve recovery copies and remove temporary build files.

## 1.11.0 receive animation release

- Verify real LVGL timing, group/DM/mixed colours, burst coalescing, touch-through
  behaviour, draft/cursor preservation, cancellation and object deletion.
- Verify receive events follow new admitted rows, with deduplication and muted
  contact guards intact. History loading and outgoing sends must not animate.
- Exercise actual incoming channel and direct messages on the D1L. Confirm the
  alert respects Off, quiet hours and lock/sleep, and leaves navigation usable.
- Verify the signed Actions package and preserving update, then update and
  verify the release, documentation, website and flasher.
- Keep radio/storage and other services operational during scoped Pi cleanup.

## 1.10.0 keyboard release

- Exercise all three layouts, accent/case pages, multibyte backspace, font
  bitmaps and cursor/draft preservation in actual LVGL native tests.
- Verify legacy preference loading, saved choices and failed-write behavior.
- Build the exact source on the Pi; verify its signed Actions package and
  preserving install. Confirm the user's keyboard choice survives restart.
- Check touchscreen accented entry without sending, radio/storage health,
  retained identity/contact data and Windows Bluetooth Unicode messaging.
- Publish exact assets and update the guide, website, flasher and existing
  parity record. Verify public bytes and keep release/recovery files.
- Record official phone and physical signed-SD paths not repeated.

## 1.9.2 maintenance release

- Verify packet queries leave the UI task, bound page reads and cancel old
  requests. Cover failed reads, clear/card changes and task allocation failure.
- Build/test the exact candidate on the Pi; verify its signed Actions package
  and preserving installation on the authorized D1L.
- Check physical Packets filtering and return Home, retained identity/contact
  data, healthy radio/storage, and Windows Bluetooth Public/DM transmission.
- Publish exact assets and update documentation, website and flasher. Verify
  public bytes and keep recovery files before removing obsolete build outputs.
- Explicitly identify official phone and signed-SD hardware paths not repeated.

## 1.9.1 maintenance release

- Verify failed card readback, cancellation, abort failure and media-generation
  changes cannot publish a new retained primary.
- Measure the same contact preference save on 1.9.0 and the exact 1.9.1 image;
  restore the original values and verify the complete contact book.
- Build/test the candidate on the Pi, then verify the signed Actions package
  and preserving install on the exact D1L.
- Exercise Bluetooth Public/DM transmission and retention using the available
  Windows adapter. Identify phone-app and signed-SD paths not repeated.
- Publish exact assets, update the website/flasher, verify public downloads and
  preserve release/recovery files before removing obsolete test builds.

## 1.9.0 production release

The maintainer re-enabled GitHub Actions for this production release. Use the existing
workflow's exact-source signed package; the attached D1L remains the physical
acceptance target on the Pi 5.

- Check actual legacy/current companion message frames for zero, one and
  multiple hops, including two/three-byte path hashes and retained rows.
- Check Standard/Large text and list paging with the production LVGL renderers;
  verify the changed settings and normal screen on the physical D1L.
- Exercise mention paging, cursor insertion and over-limit rejection without
  replacing an existing draft or sending automatically.
- Verify auto-add role/hop filtering, existing-contact updates, failed preference
  writes and identity-reset isolation. Check the supported policy commands in
  the official phone app and restore the original device configuration.
- Test the supported daylight-saving transition boundaries, confirm local
  display changes leave protocol time unchanged, and verify saved preferences
  across a normal device restart.
- Repeat the official-phone telemetry request that overflowed RC5's worker;
  require the same boot identity, a live radio and measured stack headroom.
- Verify a newly received channel message in the official app, then release
  the phone with test settings restored.
- Reproduce BUSY timeout and expander read failure in the native driver checks;
  verify no SPI after a latched fault, exclusive reset, timer reuse, profile
  restoration and companion rejection before publishing.
- Run the complete host suite and the focused native radio, companion, storage,
  update, connectivity, map, and startup checks in the existing Actions jobs.
- Build the exact clean source with the pinned ESP-IDF SDK, `full_feature`,
  `conditional`, and all four reviewed BSP patches. Record the Actions run.
- Package and verify both ESP32 install paths, the complete production RP2040
  UF2, and the signed SD update using the existing production signer.
- Use only the stable D1L USB identity. Preserve identity, settings and SD data;
  verify application bytes before changing the boot selector.
- Check the candidate's version, health, radio, connectivity, retained storage,
  normal UI screens, and direct-message/repeater behavior on the attached D1L.
  Record phone-app results with the version actually tested; earlier results
  are not new-candidate phone acceptance.
- Exercise the actual flasher console against the D1L and verify its normal
  update, clean-install, failure and storage readiness paths locally.
- Publish `v1.9.0` as the latest stable release tied to the tested source. Freshly
  download and compare every public asset, update the product page and flasher,
  and verify public downloads and desktop/mobile layouts.
- Retain the signed release, a device recovery copy and deployment rollback;
  remove obsolete task build outputs after publication.

The release notes and GitHub release record the observed results. A checklist
item or an older screenshot is not proof of a new device run.

## 1.0 / RC1 record

- [x] `v1.0.0-rc.1`, `v1.0.0`, and the `v1.0.1` packaging correction are
  published.
- [x] The package provides an app update BIN, full clean 8 MB BIN, complete
  RP2040 UF2, checksums, and Windows/Linux instructions.
- [x] All nine `v1.0.1` public assets were freshly downloaded and matched
  staging byte-for-byte.

Release record: source `b796f5eeb080f520ab162e37430e69a1845dcfbe`, main
Actions run `31260655342`.

## 1.2 / RC2 corrective publication

### Product and documentation

- [x] The parity ledger covers every current mobile area and primary action.
- [x] #320 implementation opens the selected enabled channel conversation.
- [x] #321 implementation provides Contacts search, four useful sort orders,
  direct Message/Manage actions, companion DM, and repeater/room management.
- [x] The production framebuffer export is read-only and independent of test or
  qualification hooks.
- [x] Firmware and generated package docs identify version `1.2.0` from runtime
  source truth.
- [x] 1.0/RC1 remains historical; 1.2/RC2 is corrective; 1.5/RC3 remains the
  deferred expansion line.
- [x] README embeds fresh 480x480 Home, Channels, Contacts, Map, and Settings
  captures from the attached D1L (#323); Map was captured at 9/9 local SD tile
  cache hits and 9/9 rendered.

### Exact public artifacts

- [x] The exact final commit has a successful GitHub Actions build/package run.
- [x] The attached D1L runs production `1.2.0`; its version receipt identifies
  the exact Actions-built firmware commit. No separate validation firmware or
  controlled-peer gate is required.
- [x] The public package contains only production/user files and includes:
  - app update BIN for an existing DeskOS installation;
  - full clean 8 MB BIN for a blank/non-DeskOS device;
  - one complete RP2040 UF2 for either path;
  - `START_HERE.md`, user docs, and checksums.
- [x] PR #325 is merged and the exact main artifact is published as 1.2/RC2.
- [x] Every release asset is freshly downloaded and matches the published
  checksums.
- [x] Issues #320, #321, #322, and #323 are closed with links to the shipped
  release.

## 1.5 / RC3 boundary

BLE companion transport, richer QR/deep-link sharing, signed update/recovery,
localization expansion, broad UI architecture, optional telemetry, and debt in
[`RC3_BACKLOG.md`](RC3_BACKLOG.md) remain outside RC2.

## 1.6 release boundary

The 1.6 release keeps the established full-feature radio and storage safety
boundaries. Its release proof requires green host and Actions checks, exact-SHA
artifacts, a non-erasing flash to the stable D1L USB identity, and physical
480x480 UI acceptance. It never formats SD or substitutes an arbitrary serial
device.

## 1.7 release boundary

The 1.7 release keeps every 1.6 radio, storage, update, and device-safety
boundary. The animated opening must remain non-blocking, allocation failure
must fall through to Home, and the exact Actions-built `1.7.0` image must pass
a non-erasing flash and physical D1L UI check on the stable USB identity.

## 1.7.1 release boundary

The exact Actions-built `1.7.1` image must pass the complete host suite, the
105-view UI audit, a 1,000-transition UI lifecycle run, a non-erasing flash to
the stable D1L USB identity, and physical checks of direct Login, masked entry,
saved-password reuse, command navigation, pending animation, and result/error
states. Qualification must not expose a password, format SD, or transmit an
unrequested public message.

## 1.7.5 release boundary

The exact Actions-built `1.7.5` image must preserve every 1.7.1 safety boundary
and prove flood login packet construction, manager return navigation, saved-name
neighbour rendering, ten-minute display lock, top-layer lock coverage, button
wake/double-press behavior, and cache-only map pacing. Device acceptance uses a
non-erasing flash to the stable D1L USB identity. Automated tests do not send RF;
the button advert is checked physically only after an explicit double press.
