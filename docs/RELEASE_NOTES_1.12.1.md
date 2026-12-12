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

The wizard keeps **Continue** visible during the card check. It changes from
grey to blue once both checks pass, including when Large text is selected.

If the provider file is unreadable, select **Use built-in Canada maps** in
the wizard, or switch **Map > Options > Map source** after setup. This uses
the signed NRCan configuration without modifying the rejected file. Card
settings remain the default and can be reselected. Both sources require SD
storage. An unreliable card still needs separate inspection.

Use the preserving update for an existing installation. Keep a working
RP2040 bridge and existing data. Follow the [card recovery steps](D1L_SD_CARD_GUIDED_INSTALL.md#recover-a-card-from-an-earlier-install)
if a previous preparation left a rejected cache manifest. Never reformat the
card to fix a DeskOS file mismatch. The tagged release records actual checks
and test limits.
