// ============================================================
//  game.cpp  -  Rush Hour Taxi Game (C++ / FreeGLUT)
//  Department of Computing - Programming Fundamentals Project
//
//  Milestone 1: Empty 1020x840 OpenGL window, EASY VIVA CONFIG
//               constants, and custom RGB color palette.
//
//  HOW TO BUILD AND RUN:
//    make clean
//    make
//    ./game
//
//  CONCEPTS USED (First-Semester Programming Fundamentals):
//    - Constants, arrays, functions, and basic FreeGLUT callbacks
//    - No classes, no structs, no STL containers, no new/delete
// ============================================================

#include "util.h"   // Teacher-provided graphics, colors[], Num2Str, FreeGLUT
#include <cstdlib>  // Standard library: exit()
#include <iostream> // Terminal output
#include <string>   // String variables

using namespace std;

// ============================================================
//  EASY VIVA CONFIG (Tweakable Settings & Custom RGB Palette)
// ============================================================

// Window & 20x20 grid geometry (logical canvas + larger startup window).
const int WINDOW_WIDTH = 1020;
const int WINDOW_HEIGHT = 840;
const int START_WIN_WIDTH = 1280;
const int START_WIN_HEIGHT = 1054;
const int BOARD_ROWS = 20;
const int BOARD_COLS = 20;
const int CELL_SIZE = 36;
const int BOARD_START_X = 30;
const int BOARD_START_Y = 30;

// Timer, win threshold, traffic, & collision cooldown.
const int GAME_TIME_LIMIT = 180;
const int WIN_SCORE = 100;
const int TIMER_MS = 50;
const int INITIAL_AI_CARS = 4;
const int MAX_AI_CARS = 10;
const int AI_MOVE_INTERVAL_TICKS = 6;
const int OVERTAKE_COOLDOWN_TICKS = 60;
const int COLLISION_COOLDOWN_TICKS = 6;
const int AUTO_TICKS_YELLOW = 3;
const int AUTO_TICKS_RED = 5;

// Scoring & penalty values (referenced by active penalty pointers).
const int PASSENGER_DROP_REWARD = 10;
const int OVERTAKE_BONUS = 1;
const int YELLOW_OBS_PENALTY = 4;
const int RED_OBS_PENALTY = 2;
const int YELLOW_CAR_PENALTY = 3;
const int RED_CAR_PENALTY = 2;
const int PEDESTRIAN_PENALTY = 5;

// Custom Minimalist Modern Map / High-Contrast Blueprint palette (float[3]).
float COL_BG[3] = {0.93f, 0.95f, 0.97f};         // Soft off-white canvas
float COL_PANEL[3] = {1.00f, 1.00f, 1.00f};      // Pure white elevated cards
float COL_ROAD_A[3] = {0.96f, 0.97f, 0.98f};     // Clean light street
float COL_ROAD_B[3] = {0.92f, 0.94f, 0.96f};     // Subtle alternating street
float COL_LANE_DASH[3] = {0.60f, 0.67f, 0.76f};  // Slate avenue center dash
float COL_CARD[3] = {0.94f, 0.96f, 0.98f};       // Flat pill / keycap fill
float COL_BORDER[3] = {0.74f, 0.79f, 0.86f};     // Hairline grid & shadow
float COL_INK[3] = {0.09f, 0.12f, 0.17f};        // Crisp dark-ink text/outline
float COL_WHITE[3] = {1.00f, 1.00f, 1.00f};      // True white for solid pills
float COL_MUTED[3] = {0.36f, 0.42f, 0.50f};      // Secondary slate label text
float COL_MINT[3] = {0.87f, 0.96f, 0.91f};       // Soft mint building/hover fill
float COL_GOLD[3] = {0.96f, 0.73f, 0.08f};       // Taxi amber-gold accent
float COL_AMBER_TEXT[3] = {0.66f, 0.45f, 0.00f}; // High-contrast amber text
float COL_CYAN[3] = {0.04f, 0.48f, 0.78f};       // Blueprint cobalt accent
float COL_CORAL[3] = {0.84f, 0.21f, 0.24f};      // Crimson penalty / Red taxi
float COL_GREEN[3] = {0.00f, 0.66f, 0.35f};      // Uber emerald route accent
float COL_YELLOW_TINT[3] = {1.00f, 0.96f, 0.83f};
float COL_RED_TINT[3] = {0.99f, 0.91f, 0.91f};
float COL_BLUE_TINT[3] = {0.90f, 0.95f, 0.99f};

// ============================================================
//  OPENGL SETUP & CALLBACKS
// ============================================================

/**
 * FUNCTION: SetCanvasSize
 * Purpose: Configures OpenGL 2D coordinates from (0,0) bottom-left to
 *          (width, height) top-right with z range [-2, 2] so DrawString
 *          (at z=1) never clips at the near plane.
 * Parameters: width, height - logical window dimensions in pixels.
 * Concepts: Orthographic projection setup.
 */
void SetCanvasSize(int width, int height) {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, width, 0, height, -2, 2);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

/**
 * FUNCTION: GameDisplay
 * Purpose: FreeGLUT display callback; clears the 1020x840 window with COL_BG
 *          and swaps double buffers.
 * Concepts: Event-driven display loop and RGB clear color.
 */
void GameDisplay() {
  glClearColor(COL_BG[0], COL_BG[1], COL_BG[2], 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  glutSwapBuffers();
}

/**
 * FUNCTION: PrintableKeys
 * Purpose: FreeGLUT keyboard callback; closes the window when ESC is pressed.
 * Parameters: key - ASCII key code; x, y - mouse position (unused).
 * Concepts: Event-driven keyboard handling.
 */
void PrintableKeys(unsigned char key, int x, int y) {
  if (key == KEY_ESC) {
    exit(0);
  }
}

/**
 * FUNCTION: main
 * Purpose: Entry point; initializes randomizer, opens the empty 1020x840
 *          FreeGLUT window, and starts the event loop.
 * Parameters: argc, argv - command-line argument count and values.
 * Returns: 0 on clean exit.
 * Concepts: Program initialization and callback registration.
 */
int main(int argc, char *argv[]) {
  InitRandomizer();

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowPosition(50, 50);
  glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
  glutCreateWindow("Rush Hour - Department of Computing");
  SetCanvasSize(WINDOW_WIDTH, WINDOW_HEIGHT);

  glutDisplayFunc(GameDisplay);
  glutKeyboardFunc(PrintableKeys);

  glutMainLoop();
  return 0;
}
