# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

Team: Ali Asghar (26i-2593) and Noor Ul Ain (26i-2586)
Section: DS-C
Release tag: v1.0.262593-262586

## Folder structure
| Folder | Contents |
|---|---|
| `include/` | Header files (the contract between modules) |
| `src/core/` | Source files |
| `data/` | `building.txt`, `initial-state.txt` and the test input scripts |
| `out/` | `savegame.txt`, `game_summary.txt` and a committed sample run |
| `docs/` | Architecture diagram, flowchart and console screenshot |


## Source files
| File | Purpose |
|---|---|
| `main_core.cpp` | Creates the game state, loads the map and initial state, starts the game |
| `level.cpp` | Parses `building.txt` and `initial-state.txt`, validates the starting room |
| `physics.cpp` | Room connectivity, traversal rules, resource and score changes, inventory |
| `switches.cpp` | Lift conditions, fuse installation, cabinet code check |
| `simulator.cpp` | Game loop, the command handlers (move, inspect, collect, use, unlock) and the session log |
| `viewer_iface_core.cpp` | Dashboard, room details, building map, objectives checklist |
| `logger.cpp` | Save, load and the final summary report |
| `util.cpp` | Small helpers (clamp, string compare, header printing) |

## Build Instructions (g++ C++17)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
./last_train
```

## About
The Last Train is a deterministic text-based rescue game in C++17. The player explores a
5-floor, 20-room building, rescues an injured passenger and a stranded cat, finds clue
digits to open a cabinet containing the Train Key, restores Lift 2, and prepares the train
before Energy or Time runs out. The maximum score is 520.

The project is procedural. It uses no structs and no classes, only primitive types and
arrays. The session log in `simulator.cpp` uses dynamic memory: a heap array of strings
that grows as commands are entered and is freed with `delete[]` when the game ends.

## Run
Run from the repository root, because all file paths are relative.
```bash
mkdir -p out
./last_train
```
1. Type a starting floor and room, for example `4 2`. The start is checked: both the
   Reception (F1-R2) and the Train Platform (F5-R2) must be reachable from it without
   the locked door.
2. Type commands at the `Enter a command:` prompt. The map and status are shown after
   every action.






## Commands
| Command | Example | Effect |
|---|---|---|
| `move <floor> <room>` | `move 2 1` | Move to a connected room (door, window, stairs, lift) |
| `inspect` | `inspect` | Search the room and reveal clue digits |
| `collect <symbol>` | `collect <` | Pick up an item |
| `use <symbol>` | `use %` | Use an item in the correct room |
| `unlock <code>` | `unlock 427` | Open the cabinet in F5-R1 |
| `map` | `map` | Show the building |
| `objectives` | `objectives` | Show the objectives checklist |
| `save` / `load` | `save` | Write or restore `out/savegame.txt` |
| `help` | `help` | List the commands |
| `quit` | `quit` | End the game and write the report |

Invalid or rejected actions print a message and cost no Energy or Time.

## Files written at run time
- `out/savegame.txt`: snapshot of the game, used by `load`
- `out/game_summary.txt`: final report (result, score, remaining Energy and Time,
  objective checklist, a score audit and a log of every command)

## Test scripts and expected results
Each script is fed to the game through input redirection.

| Script | Command | Expected result |
|---|---|---|
| `data/test_win.txt` | `./last_train < data/test_win.txt` | VICTORY, score 520, `AUDIT: OK` |
| `data/test_invalid.txt` | `./last_train < data/test_invalid.txt` | Every bad input rejected, score 0, Energy 100, Time 100 |
| `data/test_fail_energy.txt` | `./last_train < data/test_fail_energy.txt` | DEFEAT, Energy reaches 0 |
| `data/test_save_load.txt` | `./last_train < data/test_save_load.txt` | State restored after `load` |

## Verifying determinism
Run the same input twice and compare the outputs.
```bash
./last_train < data/test_win.txt > out/run1.txt
cp out/game_summary.txt out/summary1.txt
./last_train < data/test_win.txt > out/run2.txt
diff out/run1.txt out/run2.txt
diff out/game_summary.txt out/summary1.txt
```
No output from `diff` means both runs are identical.

## Sample run
`out/` contains the files from a completed winning run: `game_summary.txt` (VICTORY, 520)
and `savegame.txt`.

## Division of work
- Ali Asghar: `util.cpp`, `level.cpp`, `physics.cpp`, `switches.cpp`
- Noor Ul Ain: `viewer_iface_core.cpp`, `logger.cpp`, `simulator.cpp`
