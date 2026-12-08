# PROJECT PROGRESS REPORT — Rush Hour (Beginner C++ Edition)

## Current Status

- **Rebuilt cleanly from original starter template** (`backup_starter/`) using **first-semester Beginner C++ concepts only** (constants, `if/else`, `for` loops, simple single-purpose functions, 1D array `menuItems[3]`, and 2D array `board[20][20]`).
- **No pointers, no double pointers, no `new`/`delete`, no classes, no templates, no advanced STL** are used in our game code.
- **Completed through Stage 4 (Confirmed Foundation):**
  - Stage 1: Inspected original starter files (`backup_starter/`).
  - Stage 2: Removed advanced modules and restored original `Makefile` (`util.o game.o -> ./game`).
  - Stage 3: Organized `game.cpp` into small single-purpose beginner functions.
  - Stage 4: Implemented 20 × 20 board (`int board[20][20]`), player car rendering (`drawCar()`), boundary checking (`checkMove()`), movement (`moveVehicle()`), 3-minute countdown (`updateTimer()`), official win check (`checkWin()` for `score >= 100`), Menu, Instructions, and Game Over screens.
- **Pending Stages 5–10 (Awaiting Official Teacher Assignment Rules):**
  - Official board obstacles, NPC vehicles, and pickup/delivery objectives.
  - Exact scoring points and penalty deductions.
  - Exact losing conditions (beyond 3-minute timeout) and any required file I/O or extra menu choices.
