# Rush Hour Taxi — Easy Beginner C++ Edition (Dark Night City)

A clean, **beginner-friendly 20 × 20 city taxi game** written in first-semester **Programming Fundamentals C++** using **only basic variables, constants, 1D/2D arrays, loops, `if/else`, simple functions, and `<fstream>`** (no pointers, no structs, no classes, no BFS).

---

## Features

- **Dark Night City Theme:** Deep midnight background, charcoal asphalt streets with dashed lane stripes, glowing night skyscrapers (gold & cyan windows), emerald park trees, amber hazard crates, pulsing cyan passenger rings, pulsing emerald Green Flag destination, and sleek shadowed cars with headlights & roof beacon.
- **Simple Home Menu (`STATE_MENU`):** Decorative night skyline, Driver Name input (type anytime), **Yellow Taxi (Classic)** vs **Red Taxi (Armored)** selection cards, emerald **Start Shift** button, plus **Leaderboard (`F1`)**, **Rules (`F2`)**, and **Exit (`ESC`)**.
- **20 × 20 Connected City Grid:** Hand-designed wide avenues so every road cell is reachable from `(19, 0)` with a clear starting zone (`133 / 400` obstacle cells).
- **Passengers & Green Flag:** `4` waiting passengers at a time. Press `SPACE` near a passenger to pick up, then deliver to the pulsing **Green Flag** (`>= 6` cells away) for **`+10` points**.
- **AI Traffic & Overtakes:** Starts with `4` bright AI cars (adds `+1` car after every `2` deliveries, up to `10`). Passing right next to an AI car gives **`+1` Overtake bonus**.
- **Fair Collision Penalties & Feedback:**
  - Building / Tree / Box: **`-4`** pts (**`-2`** for Red Taxi)
  - AI Car Crash: **`-3`** pts (**`-2`** for Red Taxi)
  - Waiting Passenger: **`-5`** pts
  - Brief cooldown prevents double-penalties while holding a key, plus a border flash (green/red) and floating popup text (`+10 DROP!`, `PICKUP!`, `+1 Overtake!`, `-4 pts`).
- **3-Minute Timer & Top-5 Leaderboard:** Reach **`100+` points in `03:00`** to win. Scores save automatically in `highscores.txt` via `ifstream` / `ofstream`.

---

## How to Build and Run

```bash
make clean
make
./game
```

---

## Controls

| Key / Input | Action |
| --- | --- |
| Type letters / digits / `Backspace` | Home Menu — Edit Driver Name (max 12 chars) |
| `Left` / `Right` / `Tab` or Click Card | Home Menu — Choose Yellow or Red Taxi |
| `Enter` or Click **START SHIFT** | Home Menu — Start a new 3-minute game |
| `F1` / `F2` / `ESC` (or Click Buttons) | Home Menu — Leaderboard / Rules / Exit |
| `W` `A` `S` `D` or **Arrow Keys** | Drive taxi (Up / Left / Down / Right) |
| `SPACE` | Pick up nearby passenger / Drop off at Green Flag |
| `P` | Pause / Resume |
| `R` | Restart game |
| `L` | View Leaderboard on Win / Time-Up screen |
| `M` or `ESC` | Return to Home Menu |

---

## Project Files

| File | Purpose |
| --- | --- |
| `game.cpp` | Complete simplified Dark Night City game (no pointers, no structs, no BFS) |
| `util.h`, `util.cpp` | Teacher-provided OpenGL/FreeGLUT graphics helpers (unchanged) |
| `CImg.h` | Bundled image header included by `util.h` (unchanged) |
| `Makefile` | Compiles `./game` (`make`, `make clean`) |
| `highscores.txt` | Stores Top 5 saved driver scores |
| `VIVA_PREPARATION.md` | Simple viva guide with exact line numbers & teacher Q&As |
| `CHANGELOG.md` | Summary of changes made from the complex 3,018-line version |
