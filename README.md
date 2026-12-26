# Rush Hour Taxi — Easy Beginner C++ Edition

A clean, **beginner-friendly 20 × 20 city taxi game** written in first-semester **Programming Fundamentals C++** using **only basic variables, constants, 1D/2D arrays, loops, `if/else`, simple functions, and `<fstream>`** (no pointers, no structs, no classes, no BFS).

---

## Features

- **Simple Beginner-Friendly Graphics:** Dark midnight background with a clean skyline on menu screens, single-color asphalt board with grid lines, solid building blocks with outlines, green circle trees with brown trunks, orange roadblock crates, stick-figure passengers, green `"D"` destination square, and simple rectangle cars with a white direction mark and player roof dot (green while carrying a passenger, white when empty).
- **Home Menu (`STATE_MENU`):** Player Name input (type anytime, max 12 chars), **YELLOW TAXI** (classic) vs **RED TAXI** (lower crash penalty) selection cards, **START GAME (ENTER)** button, **Scores (`F1`)**, **Rules (`F2`)**, and **Exit (`ESC`)**.
- **20 × 20 Connected City Grid:** Hand-designed wide avenues so all `267` empty road cells are reachable from `(19, 0)` with `133` obstacle cells (`117` buildings, `8` trees, `8` roadblock crates).
- **Passengers & Green `"D"` Destination:** `4` waiting passengers at a time. Move next to a passenger and press `SPACE` to pick up, then reach the green `"D"` square (`>= 6` cells away) and press `SPACE` to drop off for **`+10` points**.
- **AI Traffic & Overtakes:** Starts with `4` colored AI cars (adds `+1` car after every `2` deliveries, up to `10`). AI cars move every `0.3s` (`6` ticks). Passing right next to an AI car (`Manhattan distance == 1`) gives **`+1` Overtake bonus** (`3s` cooldown per car).
- **Collision Penalties & Feedback:**
  - Building / Tree / Box: **`-4`** pts (**`-2`** for Red Taxi)
  - AI Car Crash: **`-3`** pts (**`-2`** for Red Taxi)
  - Waiting Passenger: **`-5`** pts
  - `0.3s` collision cooldown prevents double penalties while holding a key, plus a board border flash (green/red) and floating popup text (`+10 DROP!`, `PICKUP!`, `+1 Overtake!`, `-4 pts`).
- **3-Minute Timer & Top-5 Leaderboard:** Reach **`100+` points in `03:00`** (`180` seconds) to win. Final scores are automatically sorted and saved to `highscores.txt` using `ifstream` / `ofstream`.

---

## Screenshots

### 1. Main Menu
![Main Menu](screenshots/01-main-menu.png)

### 2. Leaderboard
![Leaderboard](screenshots/02-leaderboard.png)

### 3. How to Play
![How to Play](screenshots/03-how-to-play.png)

### 4. Gameplay
![Gameplay](screenshots/04-gameplay.png)

### 5. Pause Screen
![Pause Screen](screenshots/05-paused.png)

### 6. Win Screen
![Win Screen](screenshots/06-win-screen.png)

### 7. Lose Screen (Time Up)
![Lose Screen](screenshots/07-lose-screen.png)

---

## How to Build and Run

Install required Linux libraries once (if not already installed):

```bash
bash install-libraries.sh
```

Compile and run the game:

```bash
make clean && make && ./game
```

---

## Controls

| Key / Input | Action |
| --- | --- |
| Letters / digits / `_` / space / `Backspace` | Home Menu — Edit Player Name (max 12 chars) |
| `Left` / `Right` / `Tab` or Click Card | Home Menu — Choose Yellow or Red Taxi |
| `Enter` or Click **START GAME (ENTER)** | Home Menu — Start a new 3-minute game |
| `F1` / `F2` / `ESC` or Click Buttons | Home Menu — Scores / Rules / Exit |
| `M` / `B` / `ESC` or Click **BACK TO MENU (M)** | Leaderboard / Rules — Return to Home Menu |
| `W` `A` `S` `D` or **Arrow Keys** | Drive taxi (Up / Left / Down / Right) |
| `SPACE` | Pick up adjacent passenger / Drop off at green `"D"` |
| `P` | Pause / Resume |
| `R` | Restart game (during play, pause, or win/lose) |
| `L` | View Leaderboard from Win / Lose screen |
| `M` or `ESC` | Return to Home Menu |

---

## Project Files

| File | Purpose |
| --- | --- |
| `game.cpp` | Complete Rush Hour Taxi game (simplified drawing UI, unchanged game logic) |
| `util.h`, `util.cpp` | Teacher-provided OpenGL/FreeGLUT graphics helpers (unchanged) |
| `CImg.h` | Bundled image header included by `util.h` (unchanged) |
| `Makefile` | Compiles `./game` (`make`, `make clean`) |
| `install-libraries.sh` | Installs `make`, FreeGLUT, GLEW, and FreeImage on Ubuntu/Debian |
| `highscores.txt` | Stores Top 5 saved driver scores |
| `screenshots/` | Captured PNG screenshots of all 7 game screens |
| `.gitignore` | Ignores compiled build outputs (`game`, `game.o`, `util.o`) |

---

## Notes

- Only the drawing/UI functions in `game.cpp` were simplified into basic OpenGL shapes for beginner readability; all game rules, AI traffic, collision penalties, timer, and leaderboard logic remain unchanged.
- Compiled and verified with `make clean && make` (0 errors and 0 warnings in `game.cpp`; all `267 / 267` open road cells are reachable from `(19, 0)`).

