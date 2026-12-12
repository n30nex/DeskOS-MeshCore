# DeskOS D1L 1.12.1

This maintenance release addresses [fresh-install issue #365](https://github.com/n30nex/DeskOS-MeshCore/issues/365).
The desktop and browser installers now use the same cache manifest as the
deployed RP2040 bridge. The NRCan offline settings live in a separate file.
The desktop helper checks provider conflicts before writing and identifies
extra or modified package files. The checksum requirements remain strict.

Step 5 checks the card and offline provider even if location and Wi-Fi were
skipped. A working network and downloaded tiles are unnecessary. The flasher
checks both for a fresh installation. A configured D1L can reach Home while
map settings need attention. USB diagnostics identify the rejected field
without displaying provider credentials.

The USB command `map provider repair CONFIRM` can back up a rejected offline
provider and restore the included default. It refuses a working provider,
a changed file or an existing backup. Check `map provider status` afterward.

Use the preserving update for an existing installation. Keep a working
RP2040 bridge and existing data. Follow the [card recovery steps](D1L_SD_CARD_GUIDED_INSTALL.md#recover-a-card-from-an-earlier-install)
if a previous preparation left a rejected cache manifest. Never reformat the
card to fix a DeskOS file mismatch. The tagged release records actual checks
and test limits.
