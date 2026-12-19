# ResoArc GBDK game portfolio

Six Game Boy Color development snapshots from ResoArc's C/GBDK projects. Each game has its own source directory and import commit.

| Game | Code highlights |
| --- | --- |
| [Star Network RPG](games/rpg) | Banked maps, dialogue, party and battle state |
| [GBDK Puzzle](games/puzzle) | Grid puzzle rules and input-driven state transitions |
| [Coin Laundry](games/coin-laundry) | Laundry-shop simulation |
| [Astro Yasai](games/astro-yasai) | Crop, seed and crossbreeding systems |
| [Garakuta Rogue](games/garakuta-rogue) | Roguelike gameplay and streamed fields |
| [MC Factory](games/mc-factory) | Manufacturing-themed events and terminals |

## Build

Install [GBDK-2020](https://gbdk.org/) and Python 3.10 or newer. For example:

```sh
python build.py puzzle --lcc /path/to/gbdk/bin/lcc
```

On Windows, pass the path to `lcc.exe`. The build writes the resulting ROM under `build/` by default. Select a different game by using the directory name listed above.

These are source snapshots, not game releases. The repository does not ship prebuilt ROMs, save states, SDK binaries, historical archives, or private build infrastructure. The original game's compiled-in assets remain part of the game source. See [third-party notices](THIRD_PARTY_NOTICES.md).
