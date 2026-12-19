"""Build an isolated Game Boy Color ROM from the checked-in source snapshot."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
GAMES = ROOT / "games"


def build(game, lcc, destination):
    source = GAMES / game
    manifest = json.loads((source / "build.json").read_text(encoding="utf-8"))
    destination.mkdir(parents=True, exist_ok=True)
    lcc = shutil.which(lcc)
    if not lcc:
        raise SystemExit("GBDK lcc not found. Pass --lcc with its path or add GBDK/bin to PATH.")
    child_flags = getattr(subprocess, "CREATE_NO_WINDOW", 0)
    with tempfile.TemporaryDirectory(prefix="gbdk-portfolio-") as temp:
        directory = Path(temp)
        for path in source.iterdir():
            if path.suffix in (".c", ".h"):
                shutil.copyfile(path, directory / path.name)
        objects = []
        for translation_unit in manifest["sources"]:
            obj = Path(translation_unit).with_suffix(".rel").name
            subprocess.run(
                [lcc, *manifest["compile_flags"], *manifest.get("source_flags", {}).get(translation_unit, []),
                 "-c", translation_unit, "-o", obj],
                cwd=directory, check=True, timeout=45, creationflags=child_flags
            )
            objects.append(obj)
        output = manifest["output"]
        subprocess.run(
            [lcc, *manifest["compile_flags"], *manifest["link_flags"], "-o", output, *objects],
            cwd=directory, check=True, timeout=60, creationflags=child_flags
        )
        rom = destination / output
        shutil.copyfile(directory / output, rom)
    return rom


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", choices=sorted(p.name for p in GAMES.iterdir() if p.is_dir()))
    parser.add_argument("--lcc", default=os.environ.get("LCC", "lcc"))
    parser.add_argument("--out", type=Path, default=ROOT / "build")
    args = parser.parse_args()
    print(build(args.game, args.lcc, args.out.resolve()))
