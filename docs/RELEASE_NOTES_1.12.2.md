# DeskOS 1.12.2 for the SenseCAP Indicator D1L

## Background maps

The D1L checks the card every few seconds. Those checks could interrupt
a longer download and make DeskOS request the same tile repeatedly. Routine
checks now let a tile finish. Opening Map, forcing a save or starting storage
maintenance still takes priority. If drafts are loading at startup, automatic
map downloads wait for them for up to two minutes. Opening Map still works.

In **Map > Options > Cache status**, the subtitle counts new background saves
since startup. Cached reads and visible map downloads are separate. A pause
or a new plan keeps the count. Restarting the D1L clears it.

## SD status and installation

A scheduled check that has to wait for history storage now leaves the last
card result intact. USB diagnostics report deferred polls separately from
actual SD errors. Repeated read errors still warrant a backup and a card check.

Use **Update DeskOS** for an existing installation. Keep the current bridge
and card. The update preserves your identity, settings and map source.
No card preparation or reformat is needed.
