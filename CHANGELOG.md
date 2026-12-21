# Changelog — Rush Hour Taxi

## Easy Beginner C++ Edition + Dark Night City Theme
- **Simplified codebase (`game.cpp`):** Reduced from `3,018` lines to a clean, easy-to-read **Dark Night City** version with **no pointers, no structs, no classes, no BFS algorithms, no resize/hover math, and no 400-line test suite**.
- **Simple arrays instead of structs:** Replaced `Passenger`, `ScorePopup`, `AICar`, and `HighScoreEntry` structs with straightforward parallel arrays (`passRow[]`/`passCol[]`/`passActive[]`, `aiRow[]`/`aiCol[]`/`aiDir[]`/`aiColor[]`/`aiOvertakeCooldown[]`/`aiActive[]`, `hsName[]`/`hsScore[]`) and a single floating popup message.
- **Natural `WASD` controls fix:** Removed Auto-Drive (`A` toggle), so **`A` now drives LEFT** cleanly alongside `W`, `S`, `D` and the Arrow Keys!
- **Hand-verified connected 20 × 20 map:** Wide open avenues (`133 / 400` obstacle cells, all empty road cells connected to `(19, 0)` with safe spawn zone) — no BFS queue needed.
- **New Dark Night City color scheme:** Deep midnight background, charcoal asphalt streets with dashed lane markings, glowing night skyscrapers with gold & cyan windows, emerald park trees, amber hazard crates, pulsing cyan passenger rings, pulsing emerald Green Flag, shadowed cars with headlights/tail lights, and a decorative night city skyline on menu screens.
- **Cleaned `Makefile`:** Removed the dead `test` target since `runSelfTests()` was removed.
- **Synced Docs:** Rewrote `README.md` and `VIVA_PREPARATION.md` to match the simplified code and exact line numbers.
