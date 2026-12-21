# Viva Preparation Guide — Rush Hour Taxi (`game.cpp`)

This guide matches our **simplified Dark Night City** `game.cpp` so you can explain every single part to your teacher confidently in a few minutes!

---

## 1. Quick 1-Line Changes (If Your Teacher Asks to Modify Something Live)

All settings sit at the very top of `game.cpp` under **`1. EASY VIVA SETTINGS` (lines `31–64`)**:

| Teacher's Request | Constant in `game.cpp` | Line | Example |
| --- | --- | --- | --- |
| Change time limit | `GAME_TIME_LIMIT` | `41` | `const int GAME_TIME_LIMIT = 120;` (2 min) |
| Change winning score | `WIN_SCORE` | `42` | `const int WIN_SCORE = 50;` |
| Change starting AI cars | `INITIAL_AI_CARS` | `44` | `const int INITIAL_AI_CARS = 6;` |
| Change max AI cars | `MAX_AI_CARS` | `45` | `const int MAX_AI_CARS = 8;` |
| Change AI car speed | `AI_MOVE_INTERVAL` (smaller = faster) | `46` | `const int AI_MOVE_INTERVAL = 3;` |
| Change drop-off points | `DROP_REWARD` | `51` | `const int DROP_REWARD = 15;` |
| Change overtake bonus | `OVERTAKE_BONUS` | `52` | `const int OVERTAKE_BONUS = 2;` |
| Change obstacle penalty | `YELLOW_OBS_PENALTY`, `RED_OBS_PENALTY` | `53–54` | `const int YELLOW_OBS_PENALTY = 5;` |
| Change AI car crash penalty | `YELLOW_CAR_PENALTY`, `RED_CAR_PENALTY` | `55–56` | `const int YELLOW_CAR_PENALTY = 4;` |
| Change passenger hit penalty | `PERSON_PENALTY` | `57` | `const int PERSON_PENALTY = 10;` |
| Change colors (Dark Night City) | `COL_BG`, `COL_GOLD`, `COL_CYAN`, `COL_GREEN`, `COL_RED` | `70–86` | `float COL_GOLD[3] = {1.0f, 0.85f, 0.0f};` |

---

## 2. How `game.cpp` Is Organized (12 Simple Sections)

1. **Lines `27–64` — Settings:** All numbers (board size, timer, score, penalties).
2. **Lines `66–87` — Colors:** Dark Night City RGB colors (`0.0` to `1.0`).
3. **Lines `89–152` — Codes & Buttons:** `CELL_*`, `DIR_*`, `TAXI_*`, `STATE_*`, button `x,y,w,h`.
4. **Lines `154–217` — Global Variables:** `board[20][20]`, player variables, simple 1D arrays for passengers (`passRow[]`, `passCol[]`, `passActive[]`), AI cars (`aiRow[]`, `aiCol[]`, `aiDir[]`, `aiColor[]`, `aiOvertakeCooldown[]`, `aiActive[]`), and leaderboard (`hsName[]`, `hsScore[]`).
5. **Lines `219–330` — Helper Functions:** `colToPixelX()`, `rowToPixelY()`, `randomInt()`, `isInsideBoard()`, `formatTime()`, `cleanName()`, text helpers, `drawOutline()`, `showPopup()`, `changeScore()`.
6. **Lines `332–402` — File Handling (`highscores.txt`):** `sortHighScores()`, `loadHighScores()`, `saveHighScore()`.
7. **Lines `404–635` — Map & Setup:** `placeBlock()`, `initializeBoard()`, `spawnPassenger()`, `spawnDropoffFlag()`, `spawnAiCar()`, `startGame()`.
8. **Lines `637–875` — Game Logic:** `isOpenForAi()`, `updateAiCars()`, `movePlayer()`, `handleSpaceAction()`, `updateTimer()`.
9. **Lines `877–1088` — Map Drawing:** `drawNightSkyline()`, `drawBuilding()`, `drawTree()`, `drawBox()`, `drawPassenger()`, `drawDropoffFlag()`, `drawVehicleShape()`, `drawBoard()`.
10. **Lines `1090–1425` — Screens:** `drawHUD()`, `drawMenu()`, `drawLeaderboard()`, `drawInstructions()`, `drawGameOver()`.
11. **Lines `1427–1635` — FreeGLUT Callbacks:** `SetCanvasSize()`, `GameDisplay()`, `NonPrintableKeys()`, `PrintableKeys()`, `Timer()`, `MouseClicked()`.
12. **Lines `1637–1660` — `main()`:** Sets up window and registers callbacks.

---

## 3. Top Viva Questions & Short Easy Answers

1. **Q: How is the city map stored?**
   - In a 2D integer array `int board[20][20]`. `0` = empty road, `1` = building, `2` = tree, `3` = crate, `4` = waiting passenger, `5` = green drop-off flag.
2. **Q: How do you convert array `(row, col)` to screen pixels `(x, y)`?**
   - `colToPixelX(col) = 30 + col * 36`
   - `rowToPixelY(row) = 30 + (19 - row) * 36` — we do `19 - row` because array row `0` is at the **top**, while OpenGL `y = 0` is at the **bottom**.
3. **Q: Why do you flip `y` inside `MouseClicked()`?**
   - Mouse `y = 0` is at the **top** of the window, OpenGL `y = 0` is at the **bottom**, so `glY = WINDOW_HEIGHT - y`.
4. **Q: How do passengers and drop-off work?**
   - `SPACE` calls `handleSpaceAction()`. It checks Manhattan distance `abs(playerRow - targetRow) + abs(playerCol - targetCol) <= 1` (same cell or directly beside it). Pickup sets `hasPassenger = true` and spawns a Green Flag at least `6` cells away. Drop-off adds `+10` points and respawns passengers.
5. **Q: How is Yellow Taxi different from Red Taxi?**
   - Yellow Taxi is the classic cab (`-4` obstacle, `-3` AI car). Red Taxi is armored (`-2` obstacle, `-2` AI car). Checked with a simple one-line ternary `if` inside `movePlayer()`.
6. **Q: How does the 3-minute timer work without freezing the game?**
   - `Timer()` runs every `50` ms via `glutTimerFunc`. `updateTimer()` adds `50` to `msCounter`; when it hits `1000` (1 second), it subtracts `1` from `timeRemaining`.
7. **Q: How are high scores saved?**
   - Using `<fstream>` (`ifstream` to read, `ofstream` to write) in `highscores.txt`, stored in `hsName[5]` and `hsScore[5]`, sorted from highest to lowest using nested loops in `sortHighScores()`.
8. **Q: Did you use pointers, structs, or classes?**
   - No — this project uses clean first-semester fundamentals: constants, variables, 1D/2D arrays, loops, `if/else`, functions, and file handling.
