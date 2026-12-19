// ============================================================
//  game.cpp  -  Rush Hour Taxi Game (C++ / FreeGLUT)
//  Department of Computing - Programming Fundamentals Project
//
//  Milestone 3: City obstacles (trees & crates), 2-cell spawn safe
//               zone around (19, 0), and array-based BFS connectivity.
//
//  HOW TO BUILD AND RUN:
//    make clean
//    make
//    ./game
//
//  CONCEPTS USED (First-Semester Programming Fundamentals):
//    - Constants, 1D/2D arrays, nested loops, single-purpose functions
//    - No classes, no structs, no STL containers, no new/delete
// ============================================================

#include "util.h"   // Teacher-provided graphics, colors[], Num2Str, FreeGLUT
#include <cmath>    // Standard library: abs() for Manhattan distance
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
//  INTERNAL BOARD CELL CONSTANTS
// ============================================================

// Board cell codes stored in board[20][20].
const int CELL_EMPTY = 0;
const int CELL_BUILDING = 1;
const int CELL_TREE = 2;
const int CELL_BOX = 3;

// Keep roads within Manhattan distance 2 of start (19, 0) completely clear.
const int SAFE_START_RADIUS = 2;

// ============================================================
//  GLOBAL STATE VARIABLES
// ============================================================

// 2D city grid structure (rows 0..19 top-to-bottom, cols 0..19 left-to-right).
int board[BOARD_ROWS][BOARD_COLS];

// Physical window size updated by ReshapeWindow() for accurate scaling.
int currentWinW = WINDOW_WIDTH;
int currentWinH = WINDOW_HEIGHT;

// ============================================================
//  COORDINATE & DRAWING HELPERS
// ============================================================

/**
 * FUNCTION: colToPixelX
 * Purpose: Converts a board column index (0..19) into OpenGL pixel X.
 * Parameters: col - zero-based column number.
 * Returns: Horizontal pixel coordinate from left window edge.
 * Concepts: Arithmetic coordinate mapping.
 */
int colToPixelX(int col) { return BOARD_START_X + col * CELL_SIZE; }

/**
 * FUNCTION: rowToPixelY
 * Purpose: Converts a board row index (0..19, 0 = top) into OpenGL pixel Y.
 * Parameters: row - zero-based row number.
 * Returns: Vertical pixel coordinate from bottom window edge.
 * Concepts: Y-flip inversion for bottom-up OpenGL canvas.
 */
int rowToPixelY(int row) {
  return BOARD_START_Y + (BOARD_ROWS - 1 - row) * CELL_SIZE;
}

/**
 * FUNCTION: drawBoxOutline
 * Purpose: Draws a rectangular border using four straight lines.
 * Parameters: (x, y) bottom-left, width, height, line thickness, RGB color[].
 * Concepts: Reusable drawing helper avoiding duplicate DrawLine calls.
 */
void drawBoxOutline(int x, int y, int width, int height, int thickness,
                    float color[]) {
  DrawLine(x, y, x + width, y, thickness, color);
  DrawLine(x, y + height, x + width, y + height, thickness, color);
  DrawLine(x, y, x, y + height, thickness, color);
  DrawLine(x + width, y, x + width, y + height, thickness, color);
}

// ============================================================
//  BOARD INITIALIZATION STRUCTURE
// ============================================================

/**
 * FUNCTION: isInsideBoard
 * Purpose: Checks strictly whether (row, col) lies within [0..19][0..19].
 * Parameters: row, col - candidate grid coordinates.
 * Returns: true if inside board limits; false otherwise.
 * Concepts: Boundary validation using logical OR (||).
 */
bool isInsideBoard(int row, int col) {
  if (row < 0 || row >= BOARD_ROWS) {
    return false;
  }
  if (col < 0 || col >= BOARD_COLS) {
    return false;
  }
  return true;
}

/**
 * FUNCTION: placeCityBlock
 * Purpose: Fills a rectangular city block with CELL_BUILDING safely inside
 *          board bounds.
 * Parameters: startR, startC, height, width - block rectangle on the grid.
 * Concepts: Nested for loops with boundary clamping.
 */
void placeCityBlock(int startR, int startC, int height, int width) {
  for (int r = startR; r < startR + height; r++) {
    for (int c = startC; c < startC + width; c++) {
      if (isInsideBoard(r, c)) {
        board[r][c] = CELL_BUILDING;
      }
    }
  }
}

/**
 * FUNCTION: verifyMapConnectivity
 * Purpose: Checks via array-based Breadth-First Search (BFS) from (19, 0)
 *          that every open road cell on the 20x20 grid is reachable.
 * Returns: true if (19, 0) is open and every CELL_EMPTY cell is connected.
 * Concepts: 2D bool array, parallel 1D queue arrays (qRow/qCol), while loop.
 */
bool verifyMapConnectivity() {
  if (board[BOARD_ROWS - 1][0] != CELL_EMPTY) {
    return false;
  }

  bool visited[BOARD_ROWS][BOARD_COLS];
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      visited[r][c] = false;
    }
  }

  int qRow[BOARD_ROWS * BOARD_COLS];
  int qCol[BOARD_ROWS * BOARD_COLS];
  int front = 0;
  int back = 0;

  qRow[back] = BOARD_ROWS - 1;
  qCol[back] = 0;
  back++;
  visited[BOARD_ROWS - 1][0] = true;

  int dr[4] = {-1, 1, 0, 0};
  int dc[4] = {0, 0, -1, 1};

  while (front < back) {
    int curR = qRow[front];
    int curC = qCol[front];
    front++;

    for (int d = 0; d < 4; d++) {
      int nr = curR + dr[d];
      int nc = curC + dc[d];
      if (isInsideBoard(nr, nc) && !visited[nr][nc] &&
          board[nr][nc] == CELL_EMPTY) {
        visited[nr][nc] = true;
        qRow[back] = nr;
        qCol[back] = nc;
        back++;
      }
    }
  }

  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      if (board[r][c] == CELL_EMPTY && !visited[r][c]) {
        return false;
      }
    }
  }
  return true;
}

/**
 * FUNCTION: countObstacleCells
 * Purpose: Counts static obstacle cells (buildings, trees, boxes) on board.
 * Returns: Integer count of non-road static cells.
 * Concepts: Nested loops and counter accumulator.
 */
int countObstacleCells() {
  int total = 0;
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      if (board[r][c] == CELL_BUILDING || board[r][c] == CELL_TREE ||
          board[r][c] == CELL_BOX) {
        total++;
      }
    }
  }
  return total;
}

/**
 * FUNCTION: initializeBoard
 * Purpose: Builds the structured 20x20 city grid (~33% buildings/trees/boxes)
 *          while protecting the 2-cell spawn zone and guaranteeing full road
 *          connectivity from (19, 0) via BFS.
 * Concepts: 2D array population, helper reuse, connectivity validation.
 */
void initializeBoard() {
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      board[r][c] = CELL_EMPTY;
    }
  }

  // Varied city building shapes (~112 building cells).
  placeCityBlock(1, 2, 2, 3);
  placeCityBlock(1, 7, 1, 3);
  placeCityBlock(2, 7, 1, 2); // L-shaped block
  placeCityBlock(1, 12, 2, 2);
  placeCityBlock(1, 16, 2, 3);

  placeCityBlock(4, 1, 3, 2);
  placeCityBlock(4, 6, 2, 4);
  placeCityBlock(4, 12, 3, 2);
  placeCityBlock(5, 14, 2, 1); // L-shaped complex
  placeCityBlock(4, 17, 2, 2);

  placeCityBlock(8, 2, 1, 3);
  placeCityBlock(8, 7, 2, 2);
  placeCityBlock(8, 11, 2, 3);
  placeCityBlock(8, 16, 2, 2);

  placeCityBlock(12, 1, 2, 3);
  placeCityBlock(12, 6, 3, 2);
  placeCityBlock(13, 8, 2, 1); // L-shaped block
  placeCityBlock(12, 11, 2, 3);
  placeCityBlock(12, 16, 2, 3);

  placeCityBlock(16, 2, 2, 2);
  placeCityBlock(16, 7, 1, 3);
  placeCityBlock(17, 12, 1, 3);
  placeCityBlock(16, 16, 2, 3);

  // Trees along avenues & small parks (12 cells), outside safe zone.
  int treeRows[12] = {0, 0, 3, 3, 7, 7, 10, 10, 15, 15, 18, 18};
  int treeCols[12] = {4, 15, 9, 10, 4, 14, 9, 10, 5, 14, 5, 15};
  for (int i = 0; i < 12; i++) {
    int tr = treeRows[i];
    int tc = treeCols[i];
    if (abs(tr - (BOARD_ROWS - 1)) + abs(tc - 0) > SAFE_START_RADIUS &&
        board[tr][tc] == CELL_EMPTY) {
      board[tr][tc] = CELL_TREE;
      if (!verifyMapConnectivity()) {
        board[tr][tc] = CELL_EMPTY;
      }
    }
  }

  // Roadblock crates placed safely outside the 2-cell spawn zone (10 cells).
  int boxRows[10] = {2, 3, 6, 7, 9, 11, 13, 15, 17, 19};
  int boxCols[10] = {5, 18, 4, 10, 19, 8, 15, 0, 10, 11};
  for (int i = 0; i < 10; i++) {
    int br = boxRows[i];
    int bc = boxCols[i];
    if (abs(br - (BOARD_ROWS - 1)) + abs(bc - 0) > SAFE_START_RADIUS &&
        board[br][bc] == CELL_EMPTY) {
      board[br][bc] = CELL_BOX;
      if (!verifyMapConnectivity()) {
        board[br][bc] = CELL_EMPTY;
      }
    }
  }
}

// ============================================================
//  CITY & BUILDING RENDERING
// ============================================================

/**
 * FUNCTION: drawBuildingCell
 * Purpose: Renders a soft mint blueprint city block with subtle drop shadow,
 *          dark-ink outline, and crisp roof window squares.
 * Parameters: px, py - bottom-left pixel coordinates of the 36x36 cell.
 * Concepts: Layered rectangle/square drawing inside a grid cell.
 */
void drawBuildingCell(int px, int py) {
  DrawSquare(px + 4, py + 1, CELL_SIZE - 5, COL_BORDER);
  DrawSquare(px + 2, py + 2, CELL_SIZE - 4, COL_MINT);
  drawBoxOutline(px + 2, py + 2, CELL_SIZE - 4, CELL_SIZE - 4, 2, COL_INK);

  // Minimalist blueprint roof windows (white panes with dark-ink frames).
  DrawSquare(px + 7, py + 20, 8, COL_WHITE);
  drawBoxOutline(px + 7, py + 20, 8, 8, 1, COL_INK);
  DrawSquare(px + 21, py + 20, 8, COL_WHITE);
  drawBoxOutline(px + 21, py + 20, 8, 8, 1, COL_INK);
  DrawSquare(px + 7, py + 7, 8, COL_WHITE);
  drawBoxOutline(px + 7, py + 7, 8, 8, 1, COL_INK);
  DrawSquare(px + 21, py + 7, 8, COL_WHITE);
  drawBoxOutline(px + 21, py + 7, 8, 8, 1, COL_INK);
}

/**
 * FUNCTION: drawTreeCell
 * Purpose: Renders a minimalist park tree with ground shadow, dark-ink ring,
 *          and emerald map canopy.
 * Parameters: px, py - bottom-left pixel coordinates of the 36x36 cell.
 * Concepts: Overlapping circles for modern flat map iconography.
 */
void drawTreeCell(int px, int py) {
  DrawCircle((float)(px + 19), (float)(py + 16), 11.0f, COL_BORDER);
  DrawRectangle(px + 16, py + 4, 4, 10, COL_INK);
  DrawCircle((float)(px + 18), (float)(py + 20), 11.0f, COL_INK);
  DrawCircle((float)(px + 18), (float)(py + 20), 9.5f, COL_GREEN);
  DrawCircle((float)(px + 15), (float)(py + 23), 4.0f, COL_MINT);
}

/**
 * FUNCTION: drawBoxCell
 * Purpose: Renders a high-contrast blueprint hazard crate with amber fill,
 *          bold dark-ink outline, and diagonal cross brace.
 * Parameters: px, py - bottom-left pixel coordinates of the 36x36 cell.
 * Concepts: Square + diagonal lines for roadblock barrier iconography.
 */
void drawBoxCell(int px, int py) {
  DrawSquare(px + 6, py + 4, CELL_SIZE - 11, COL_BORDER);
  DrawSquare(px + 5, py + 5, CELL_SIZE - 10, COL_GOLD);
  drawBoxOutline(px + 5, py + 5, CELL_SIZE - 10, CELL_SIZE - 10, 2, COL_INK);
  DrawLine(px + 7, py + 7, px + CELL_SIZE - 7, py + CELL_SIZE - 7, 2, COL_INK);
  DrawLine(px + 7, py + CELL_SIZE - 7, px + CELL_SIZE - 7, py + 7, 2, COL_INK);
}

/**
 * FUNCTION: displayBoard
 * Purpose: Draws the 20x20 minimalist blueprint road grid, avenue center
 *          dashes, hairline grid lines, buildings, trees, and crates.
 * Concepts: Nested loops and painter's order rendering.
 */
void displayBoard() {
  int boardWidth = BOARD_COLS * CELL_SIZE;
  int boardHeight = BOARD_ROWS * CELL_SIZE;

  // Soft outer drop shadow for clean elevated map sheet look.
  DrawRectangle(BOARD_START_X + 4, BOARD_START_Y - 4, boardWidth, boardHeight,
                COL_BORDER);
  DrawRectangle(BOARD_START_X, BOARD_START_Y, boardWidth, boardHeight,
                COL_ROAD_A);

  // Subtle checkerboard tiles & dashed avenue centerlines on open roads.
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      int px = colToPixelX(c);
      int py = rowToPixelY(r);
      if ((r + c) % 2 == 0) {
        DrawSquare(px + 1, py + 1, CELL_SIZE - 2, COL_ROAD_B);
      }
      if (board[r][c] == CELL_EMPTY) {
        if (r == 0 || r == 3 || r == 7 || r == 11 || r == 15 || r == 18) {
          DrawRectangle(px + 10, py + CELL_SIZE / 2 - 1, 16, 2, COL_LANE_DASH);
        } else if (c == 0 || c == 5 || c == 10 || c == 15 || c == 19) {
          DrawRectangle(px + CELL_SIZE / 2 - 1, py + 10, 2, 16, COL_LANE_DASH);
        }
      }
    }
  }

  // Hairline blueprint grid lines.
  for (int r = 0; r <= BOARD_ROWS; r++) {
    int lineY = BOARD_START_Y + r * CELL_SIZE;
    DrawLine(BOARD_START_X, lineY, BOARD_START_X + boardWidth, lineY, 1,
             COL_BORDER);
  }
  for (int c = 0; c <= BOARD_COLS; c++) {
    int lineX = BOARD_START_X + c * CELL_SIZE;
    DrawLine(lineX, BOARD_START_Y, lineX, BOARD_START_Y + boardHeight, 1,
             COL_BORDER);
  }

  // Draw city buildings, trees, and crates on top of the road layer.
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      int px = colToPixelX(c);
      int py = rowToPixelY(r);
      if (board[r][c] == CELL_BUILDING) {
        drawBuildingCell(px, py);
      } else if (board[r][c] == CELL_TREE) {
        drawTreeCell(px, py);
      } else if (board[r][c] == CELL_BOX) {
        drawBoxCell(px, py);
      }
    }
  }

  drawBoxOutline(BOARD_START_X, BOARD_START_Y, boardWidth, boardHeight, 2,
                 COL_INK);
}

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
 * FUNCTION: ReshapeWindow
 * Purpose: Keeps OpenGL viewport and logical coordinate scaling accurate
 *          whenever the user resizes or maximizes the game window.
 * Parameters: w, h - new physical window width and height in pixels.
 * Concepts: FreeGLUT reshape callback (glutReshapeFunc) and viewport scaling.
 */
void ReshapeWindow(int w, int h) {
  if (w <= 0) {
    w = 1;
  }
  if (h <= 0) {
    h = 1;
  }
  currentWinW = w;
  currentWinH = h;
  glViewport(0, 0, w, h);
  SetCanvasSize(WINDOW_WIDTH, WINDOW_HEIGHT);
}

/**
 * FUNCTION: GameDisplay
 * Purpose: FreeGLUT display callback; clears canvas, draws the 20x20 city
 *          board, and swaps double buffers.
 * Concepts: Event-driven display loop.
 */
void GameDisplay() {
  glClearColor(COL_BG[0], COL_BG[1], COL_BG[2], 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  displayBoard();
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
 * Purpose: Entry point; initializes the 20x20 city board, opens the scaled
 *          FreeGLUT window, registers callbacks, and starts the event loop.
 * Parameters: argc, argv - command-line argument count and values.
 * Returns: 0 on clean exit.
 * Concepts: Program initialization and callback registration.
 */
int main(int argc, char *argv[]) {
  InitRandomizer();
  initializeBoard();

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowPosition(50, 50);
  glutInitWindowSize(START_WIN_WIDTH, START_WIN_HEIGHT);
  glutCreateWindow("Rush Hour - Department of Computing");
  SetCanvasSize(WINDOW_WIDTH, WINDOW_HEIGHT);

  glutDisplayFunc(GameDisplay);
  glutReshapeFunc(ReshapeWindow);
  glutKeyboardFunc(PrintableKeys);

  glutMainLoop();
  return 0;
}
