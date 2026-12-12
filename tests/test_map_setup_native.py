"""Drive the real card reader, setup gates and offline portion of the map worker."""
import json
import os
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def test_offline_first_setup_and_provider_revalidation(tmp_path):
    # Stop just before the networking half of the worker. Reaching it with
    # a skipped location is itself a regression.
    worker = (ROOT / "main/map/map_prefetch_service.c").read_text()
    start = worker.index("static bool waiting_for_drafts(")
    assert worker.index("if (waiting_for_drafts(now_us))") < worker.index(
        "const size_t marker_count = collect_points();"
    )
    end = worker.index("        if (!provider.configured ||", start)
    wizard = (ROOT / "main/ui/ui_first_start.c").read_text(encoding="utf-8")
    gates = wizard[wizard.index("bool d1l_ui_first_start_sd_prepared("):
                   wizard.index("static void update_readiness_rows(")]
    (tmp_path / "setup.inc").write_text(
        gates + worker[start:end] + '\n    assert(0 && "location check bypassed");\n}\n',
        encoding="utf-8",
    )
    exe = tmp_path / ("map-setup.exe" if os.name == "nt" else "map-setup")
    subprocess.run([
        shutil.which("gcc") or "clang", "-std=c11", "-Wall", "-Wextra", "-Werror",
        "-DESP_ERR_INVALID_RESPONSE=0x108", "-I", str(ROOT / "tests/native/stubs"),
        "-I", str(ROOT / "main"), "-I", str(tmp_path),
        str(ROOT / "tests/native/map_setup_test.c"),
        str(ROOT / "main/map/map_tile_provider.c"), "-o", str(exe),
    ], check=True)
    provider = ROOT / "sdcard/offline-tile-provider.json"
    old = tmp_path / "sorted.json"
    old.write_bytes((json.dumps(json.loads(provider.read_bytes()), sort_keys=True, indent=2)
                     + "\n").encode("ascii"))
    for path in (provider, old):
        subprocess.run([str(exe), str(path)], check=True)
