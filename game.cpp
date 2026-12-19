// ============================================================
//  game.cpp  -  Rush Hour Taxi Game (C++ / FreeGLUT)
//  Department of Computing - Programming Fundamentals Project
//
//  Milestone 4: 8-state machine (gameState 0..7), Main Menu,
//               Instructions screen, and Driver & Taxi Setup screen.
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

// 8-state machine values for gameState (0..7).
const int STATE_MENU = 0;
const int STATE_SETUP = 1;
const int STATE_LEADERBOARD = 2;
const int STATE_INSTRUCTIONS = 3;
const int STATE_PLAYING = 4;
const int STATE_PAUSED = 5;
const int STATE_WIN = 6;
const int STATE_LOSE = 7;

// Taxi types selected on the Driver & Taxi Setup screen.
const int TAXI_YELLOW = 0; // Fast taxi
const int TAXI_RED = 1;    // Armored taxi (lower obstacle penalty)

// Shared UI card and button geometry.
const int MENU_BTN_X = 340;
const int MENU_BTN_W = 340;
const int MENU_BTN_H = 54;
const int MENU_PLAY_Y = 420;
const int MENU_SCORES_Y = 348;
const int MENU_RULES_Y = 276;
const int MENU_EXIT_Y = 204;

const int SETUP_YELLOW_X = 180;
const int SETUP_RED_X = 525;
const int SETUP_TAXI_Y = 345;
const int SETUP_TAXI_W = 315;
const int SETUP_TAXI_H = 122;
const int SETUP_START_X = 180;
const int SETUP_START_Y = 240;
const int SETUP_START_W = 660;
const int SETUP_START_H = 58;

const int BACK_BTN_X = 360;
const int BACK_BTN_Y = 45;
const int BACK_BTN_W = 300;
const int BACK_BTN_H = 50;

const int RESTART_BTN_X = 210;
const int RESTART_BTN_Y = 175;
const int MENU_BTN2_X = 550;
const int MENU_BTN2_Y = 175;
const int END_BTN_W = 260;
const int END_BTN_H = 54;

const string HIGHSCORE_FILE = "highscores.txt";

// ============================================================
//  GLOBAL STATE VARIABLES
// ============================================================

// 2D city grid structure (rows 0..19 top-to-bottom, cols 0..19 left-to-right).
int board[BOARD_ROWS][BOARD_COLS];

// Physical window size updated by ReshapeWindow() for accurate scaling.
int currentWinW = WINDOW_WIDTH;
int currentWinH = WINDOW_HEIGHT;

// 8-state machine & Driver/Taxi setup state.
int gameState = STATE_MENU;
int taxiType = TAXI_YELLOW;
string playerName = "Driver";
bool setupNameEdited = false;
int menuHover = -1; // Hover highlight index for menu/setup buttons
int animTick = 0;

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

/**
 * FUNCTION: formatTime
 * Purpose: Formats seconds into a zero-padded "MM:SS" string.
 * Parameters: totalSeconds - seconds to format.
 * Returns: String such as "03:00" or "00:09".
 * Concepts: Integer division (/ 60), modulo (% 60), string concatenation.
 */
string formatTime(int totalSeconds) {
  if (totalSeconds < 0) {
    totalSeconds = 0;
  }
  int minutes = totalSeconds / 60;
  int seconds = totalSeconds % 60;
  string minText = Num2Str(minutes);
  if (minutes < 10) {
    minText = "0" + minText;
  }
  string secText = Num2Str(seconds);
  if (seconds < 10) {
    secText = "0" + secText;
  }
  return minText + ":" + secText;
}

/**
 * FUNCTION: drawSmallText
 * Purpose: Renders crisp 12px Helvetica bitmap text for hints and badges.
 * Parameters: x, y - bottom-left pixel coordinates; text - string; color[] - RGB.
 * Concepts: FreeGLUT bitmap character loop.
 */
void drawSmallText(int x, int y, string text, float color[]) {
  glColor3fv(color);
  glRasterPos2i(x, y);
  for (int i = 0; i < (int)text.size(); i++) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
  }
}

/**
 * FUNCTION: drawMediumText
 * Purpose: Renders 18px Helvetica bitmap text for headings and menu buttons.
 * Parameters: x, y - bottom-left pixel coordinates; text - string; color[] - RGB.
 * Concepts: Loop-based bitmap character rendering.
 */
void drawMediumText(int x, int y, string text, float color[]) {
  glColor3fv(color);
  glRasterPos2i(x, y);
  for (int i = 0; i < (int)text.size(); i++) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
  }
}

/**
 * FUNCTION: drawKeycap
 * Purpose: Draws a crisp keyboard keycap badge (e.g. "SPACE", "A", "P").
 * Parameters: x, y - bottom-left position; label - key text; width - badge px.
 * Concepts: Reusable flat UI component helper.
 */
void drawKeycap(int x, int y, string label, int width) {
  DrawRectangle(x + 1, y - 1, width, 16, COL_INK);
  DrawRectangle(x, y, width, 16, COL_CARD);
  drawBoxOutline(x, y, width, 16, 1, COL_INK);
  drawSmallText(x + 5, y + 4, label, COL_INK);
}

/**
 * FUNCTION: drawBlueprintBackdrop
 * Purpose: Draws subtle minimalist blueprint grid lines behind UI cards.
 * Concepts: Loop-generated architectural vector grid.
 */
void drawBlueprintBackdrop() {
  for (int x = 0; x <= WINDOW_WIDTH; x += 60) {
    DrawLine(x, 0, x, WINDOW_HEIGHT, 1, COL_BORDER);
  }
  for (int y = 0; y <= WINDOW_HEIGHT; y += 60) {
    DrawLine(0, y, WINDOW_WIDTH, y, 1, COL_BORDER);
  }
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
//  UI SCREENS (8-STATE MACHINE: STATES 0..7)
// ============================================================

/**
 * FUNCTION: displayMenu
 * Purpose: Draws the Main Menu card (STATE_MENU = 0) with navigation to
 *          Setup, Leaderboard, Instructions, and Exit.
 * Concepts: Hover highlights and clean blueprint card layout.
 */
void displayMenu() {
  drawBlueprintBackdrop();

  DrawRectangle(195, 130, 640, 580, COL_BORDER);
  DrawRectangle(190, 135, 640, 580, COL_PANEL);
  drawBoxOutline(190, 135, 640, 580, 2, COL_INK);
  DrawRectangle(190, 707, 640, 8, COL_GOLD);

  DrawString(385, 635, "RUSH HOUR TAXI", COL_INK);
  drawMediumText(286, 588,
                 "20 x 20 City Dispatch  |  Goal: " + Num2Str(WIN_SCORE) +
                     "+ pts in " + formatTime(GAME_TIME_LIMIT),
                 COL_MUTED);
  DrawLine(240, 558, 780, 558, 1, COL_BORDER);

  // Primary action: go to Driver & Taxi Setup.
  DrawRectangle(MENU_BTN_X + 2, MENU_PLAY_Y - 2, MENU_BTN_W, MENU_BTN_H,
                COL_INK);
  DrawRectangle(MENU_BTN_X, MENU_PLAY_Y, MENU_BTN_W, MENU_BTN_H, COL_GREEN);
  drawBoxOutline(MENU_BTN_X, MENU_PLAY_Y, MENU_BTN_W, MENU_BTN_H,
                 (menuHover == 0) ? 3 : 2, COL_INK);
  DrawString(410, MENU_PLAY_Y + 18, "PLAY (ENTER)", COL_WHITE);

  // Secondary menu buttons.
  DrawRectangle(MENU_BTN_X, MENU_SCORES_Y, MENU_BTN_W, MENU_BTN_H,
                (menuHover == 1) ? COL_MINT : COL_CARD);
  drawBoxOutline(MENU_BTN_X, MENU_SCORES_Y, MENU_BTN_W, MENU_BTN_H,
                 (menuHover == 1) ? 2 : 1, COL_INK);
  drawMediumText(430, MENU_SCORES_Y + 19, "Leaderboard (F1)", COL_INK);

  DrawRectangle(MENU_BTN_X, MENU_RULES_Y, MENU_BTN_W, MENU_BTN_H,
                (menuHover == 2) ? COL_BLUE_TINT : COL_CARD);
  drawBoxOutline(MENU_BTN_X, MENU_RULES_Y, MENU_BTN_W, MENU_BTN_H,
                 (menuHover == 2) ? 2 : 1, COL_INK);
  drawMediumText(455, MENU_RULES_Y + 19, "Rules (F2)", COL_INK);

  DrawRectangle(MENU_BTN_X, MENU_EXIT_Y, MENU_BTN_W, MENU_BTN_H,
                (menuHover == 3) ? COL_RED_TINT : COL_CARD);
  drawBoxOutline(MENU_BTN_X, MENU_EXIT_Y, MENU_BTN_W, MENU_BTN_H,
                 (menuHover == 3) ? 2 : 1, COL_INK);
  drawMediumText(462, MENU_EXIT_Y + 19, "Exit (ESC)",
                 (menuHover == 3) ? COL_CORAL : COL_INK);

  drawSmallText(298, 160,
                "ENTER: Driver Setup  |  F1: Leaderboard  |  F2: Rules  |  ESC: Exit",
                COL_MUTED);
}

/**
 * FUNCTION: displaySetup
 * Purpose: Draws the Driver & Taxi Setup screen (STATE_SETUP = 1) with live
 *          name input and Yellow/Red taxi selection cards.
 * Concepts: Blinking cursor via animTick and toggleable option cards.
 */
void displaySetup() {
  drawBlueprintBackdrop();

  DrawRectangle(135, 90, 760, 655, COL_BORDER);
  DrawRectangle(130, 95, 760, 655, COL_PANEL);
  drawBoxOutline(130, 95, 760, 655, 2, COL_INK);
  DrawRectangle(130, 742, 760, 8, COL_GOLD);

  DrawString(355, 695, "DRIVER & TAXI SETUP", COL_INK);
  drawMediumText(280, 655, "Enter your name and pick a cab before starting",
                 COL_MUTED);
  DrawLine(180, 634, 840, 634, 1, COL_BORDER);

  // Driver name input box.
  drawMediumText(180, 594, "1. Driver Name (type letters, Backspace to edit):",
                 COL_INK);
  DrawRectangle(180, 530, 660, 50, COL_ROAD_A);
  drawBoxOutline(180, 530, 660, 50, 2, COL_INK);
  DrawRectangle(180, 530, 6, 50, COL_GREEN);
  string shownName = playerName.empty() ? "Driver" : playerName;
  string cursor = ((animTick / 8) % 2 == 0) ? "|" : "";
  DrawString(202, 547, shownName + cursor, COL_INK);

  // Taxi selection pills.
  drawMediumText(180, 484, "2. Choose Taxi (Left / Right / Tab or Click):",
                 COL_INK);

  bool yelSel = (taxiType == TAXI_YELLOW);
  DrawRectangle(SETUP_YELLOW_X, SETUP_TAXI_Y, SETUP_TAXI_W, SETUP_TAXI_H,
                yelSel ? COL_YELLOW_TINT
                       : ((menuHover == 4) ? COL_CARD : COL_ROAD_A));
  drawBoxOutline(SETUP_YELLOW_X, SETUP_TAXI_Y, SETUP_TAXI_W, SETUP_TAXI_H,
                 yelSel ? 3 : 1, yelSel ? COL_INK : COL_BORDER);
  if (yelSel) {
    DrawRectangle(SETUP_YELLOW_X, SETUP_TAXI_Y, 6, SETUP_TAXI_H, COL_GOLD);
    drawSmallText(SETUP_YELLOW_X + 228, SETUP_TAXI_Y + 98, "SELECTED",
                  COL_AMBER_TEXT);
  }
  drawMediumText(SETUP_YELLOW_X + 18, SETUP_TAXI_Y + 86, "YELLOW TAXI (Fast)",
                 COL_INK);
  drawSmallText(SETUP_YELLOW_X + 18, SETUP_TAXI_Y + 58,
                "- Faster Auto-Drive cadence", COL_INK);
  drawSmallText(SETUP_YELLOW_X + 18, SETUP_TAXI_Y + 38,
                "- Obstacle: -" + Num2Str(YELLOW_OBS_PENALTY) +
                    "  |  Car: -" + Num2Str(YELLOW_CAR_PENALTY),
                COL_CORAL);
  drawSmallText(SETUP_YELLOW_X + 18, SETUP_TAXI_Y + 18,
                "- High agility city racer", COL_MUTED);

  bool redSel = (taxiType == TAXI_RED);
  DrawRectangle(SETUP_RED_X, SETUP_TAXI_Y, SETUP_TAXI_W, SETUP_TAXI_H,
                redSel ? COL_RED_TINT
                       : ((menuHover == 5) ? COL_CARD : COL_ROAD_A));
  drawBoxOutline(SETUP_RED_X, SETUP_TAXI_Y, SETUP_TAXI_W, SETUP_TAXI_H,
                 redSel ? 3 : 1, redSel ? COL_INK : COL_BORDER);
  if (redSel) {
    DrawRectangle(SETUP_RED_X, SETUP_TAXI_Y, 6, SETUP_TAXI_H, COL_CORAL);
    drawSmallText(SETUP_RED_X + 228, SETUP_TAXI_Y + 98, "SELECTED", COL_CORAL);
  }
  drawMediumText(SETUP_RED_X + 18, SETUP_TAXI_Y + 86, "RED TAXI (Armored)",
                 COL_INK);
  drawSmallText(SETUP_RED_X + 18, SETUP_TAXI_Y + 58,
                "- Armored obstacle penalty (-" + Num2Str(RED_OBS_PENALTY) +
                    ")!",
                COL_GREEN);
  drawSmallText(SETUP_RED_X + 18, SETUP_TAXI_Y + 38,
                "- Obstacle: -" + Num2Str(RED_OBS_PENALTY) +
                    "  |  Car: -" + Num2Str(RED_CAR_PENALTY),
                COL_INK);
  drawSmallText(SETUP_RED_X + 18, SETUP_TAXI_Y + 18,
                "- Heavy-duty armored cab", COL_MUTED);

  DrawRectangle(SETUP_START_X + 2, SETUP_START_Y - 2, SETUP_START_W,
                SETUP_START_H, COL_INK);
  DrawRectangle(SETUP_START_X, SETUP_START_Y, SETUP_START_W, SETUP_START_H,
                COL_GREEN);
  drawBoxOutline(SETUP_START_X, SETUP_START_Y, SETUP_START_W, SETUP_START_H,
                 (menuHover == 0) ? 3 : 2, COL_INK);
  DrawString(378, SETUP_START_Y + 20, "START SHIFT  (ENTER)", COL_WHITE);

  drawSmallText(286, 175,
                "Left/Right/Tab: Switch Taxi  |  ENTER: Start Shift  |  ESC: Main Menu",
                COL_MUTED);

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_PANEL);
  drawBoxOutline(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 2, COL_INK);
  drawMediumText(BACK_BTN_X + 60, BACK_BTN_Y + 18, "Back to Menu (ESC)",
                 COL_INK);
}

/**
 * FUNCTION: displayLeaderboard
 * Purpose: Displays the Leaderboard card (STATE_LEADERBOARD = 2). File I/O
 *          loading from highscores.txt will be connected in Milestone 11.
 */
void displayLeaderboard() {
  drawBlueprintBackdrop();

  DrawRectangle(165, 125, 700, 585, COL_BORDER);
  DrawRectangle(160, 130, 700, 585, COL_PANEL);
  drawBoxOutline(160, 130, 700, 585, 2, COL_INK);
  DrawRectangle(160, 707, 700, 8, COL_GREEN);

  DrawString(395, 755, "LEADERBOARD", COL_INK);
  drawMediumText(235, 655, "Top 5 Drivers (" + HIGHSCORE_FILE + ")", COL_MUTED);
  DrawLine(210, 635, 810, 635, 1, COL_BORDER);
  drawMediumText(300, 430, "High score saving arrives in Milestone 11!",
                 COL_MUTED);

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_PANEL);
  drawBoxOutline(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 2, COL_INK);
  drawMediumText(BACK_BTN_X + 42, BACK_BTN_Y + 18, "Back to Menu (M / ESC)",
                 COL_INK);
}

/**
 * FUNCTION: displayInstructions
 * Purpose: Draws controls, scoring, and winning rules (STATE_INSTRUCTIONS = 3).
 */
void displayInstructions() {
  drawBlueprintBackdrop();

  DrawRectangle(95, 120, 840, 600, COL_BORDER);
  DrawRectangle(90, 125, 840, 600, COL_PANEL);
  drawBoxOutline(90, 125, 840, 600, 2, COL_INK);
  DrawRectangle(90, 717, 840, 8, COL_CYAN);

  DrawString(332, 760, "INSTRUCTIONS & RULES", COL_INK);

  drawMediumText(130, 672, "Controls:", COL_CYAN);
  drawKeycap(150, 636, "WASD / ARROWS", 116);
  drawMediumText(278, 638, "Drive your taxi on the 20 x 20 city map", COL_INK);
  drawKeycap(150, 600, "SPACE", 56);
  drawMediumText(218, 602, "Pick up waiting passenger / Drop off at Flag",
                 COL_INK);
  drawKeycap(150, 564, "A", 22);
  drawMediumText(182, 566, "Toggle Auto-Drive   |   ", COL_INK);
  drawKeycap(402, 564, "P", 22);
  drawMediumText(434, 566, "Pause", COL_INK);
  drawKeycap(150, 528, "R", 22);
  drawMediumText(182, 530, "Restart Shift   |   ", COL_INK);
  drawKeycap(356, 528, "M / ESC", 66);
  drawMediumText(432, 530, "Main Menu", COL_INK);

  DrawLine(130, 502, 890, 502, 1, COL_BORDER);

  drawMediumText(130, 466, "Scoring & Penalties:", COL_GREEN);
  drawMediumText(150, 430,
                 "+" + Num2Str(PASSENGER_DROP_REWARD) +
                     " pts : Drop off passenger at Green Flag",
                 COL_GREEN);
  drawMediumText(150, 394,
                 "+" + Num2Str(OVERTAKE_BONUS) +
                     " pt   : Cleanly overtake an AI car",
                 COL_CYAN);
  drawMediumText(150, 358,
                 "-" + Num2Str(YELLOW_OBS_PENALTY) +
                     " pts  : Hit Building / Tree / Box (-" +
                     Num2Str(RED_OBS_PENALTY) + " Red Taxi)",
                 COL_CORAL);
  drawMediumText(150, 322,
                 "-" + Num2Str(YELLOW_CAR_PENALTY) +
                     " pts  : Hit AI Car with Yellow Taxi (-" +
                     Num2Str(RED_CAR_PENALTY) + " Red Taxi)",
                 COL_CORAL);
  drawMediumText(150, 286,
                 "-" + Num2Str(PEDESTRIAN_PENALTY) +
                     " pts  : Drive directly into waiting pedestrian",
                 COL_CORAL);

  DrawLine(130, 260, 890, 260, 1, COL_BORDER);

  drawMediumText(130, 224, "Winning Rule:", COL_INK);
  drawMediumText(150, 188,
                 "Score " + Num2Str(WIN_SCORE) + " or more points within " +
                     formatTime(GAME_TIME_LIMIT) + " (" +
                     Num2Str(GAME_TIME_LIMIT) + "s).",
                 COL_MUTED);

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_PANEL);
  drawBoxOutline(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 2, COL_INK);
  drawMediumText(BACK_BTN_X + 42, BACK_BTN_Y + 18, "Back to Menu (M / ESC)",
                 COL_INK);
}

/**
 * FUNCTION: displayGameOver
 * Purpose: Draws the Win/Lose summary card (STATE_WIN = 6 / STATE_LOSE = 7).
 */
void displayGameOver() {
  drawBlueprintBackdrop();

  DrawRectangle(165, 155, 700, 545, COL_BORDER);
  DrawRectangle(160, 160, 700, 545, COL_PANEL);
  drawBoxOutline(160, 160, 700, 545, 2, COL_INK);
  DrawRectangle(160, 697, 700, 8,
                (gameState == STATE_WIN) ? COL_GREEN : COL_CORAL);

  if (gameState == STATE_WIN) {
    DrawString(410, 635, "YOU WON!", COL_GREEN);
    drawMediumText(280, 580,
                   "Goal reached: " + Num2Str(WIN_SCORE) + "+ points within " +
                       formatTime(GAME_TIME_LIMIT) + "!",
                   COL_INK);
  } else {
    DrawString(410, 635, "TIME UP!", COL_CORAL);
    drawMediumText(265, 580,
                   "Time (" + formatTime(GAME_TIME_LIMIT) +
                       ") ended before reaching " + Num2Str(WIN_SCORE) +
                       " points.",
                   COL_INK);
  }

  DrawRectangle(250, 385, 520, 130, COL_ROAD_A);
  drawBoxOutline(250, 385, 520, 130, 1, COL_BORDER);
  drawMediumText(290, 465, "Driver: " + playerName, COL_CYAN);
  drawMediumText(290, 420,
                 "Taxi: " +
                     string((taxiType == TAXI_RED) ? "Red (Armored)"
                                                   : "Yellow (Fast)"),
                 COL_INK);

  DrawRectangle(RESTART_BTN_X + 2, RESTART_BTN_Y - 2, END_BTN_W, END_BTN_H,
                COL_INK);
  DrawRectangle(RESTART_BTN_X, RESTART_BTN_Y, END_BTN_W, END_BTN_H, COL_GREEN);
  drawBoxOutline(RESTART_BTN_X, RESTART_BTN_Y, END_BTN_W, END_BTN_H, 2,
                 COL_INK);
  drawMediumText(RESTART_BTN_X + 68, RESTART_BTN_Y + 19, "Play Again (R)",
                 COL_WHITE);

  DrawRectangle(MENU_BTN2_X, MENU_BTN2_Y, END_BTN_W, END_BTN_H, COL_CARD);
  drawBoxOutline(MENU_BTN2_X, MENU_BTN2_Y, END_BTN_W, END_BTN_H, 2, COL_INK);
  drawMediumText(MENU_BTN2_X + 64, MENU_BTN2_Y + 19, "Main Menu (M)", COL_INK);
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
 * Purpose: FreeGLUT display callback; clears screen and renders whichever of
 *          the 8 states (gameState 0..7) is active.
 * Concepts: Event-driven display dispatch across an 8-state machine.
 */
void GameDisplay() {
  glClearColor(COL_BG[0], COL_BG[1], COL_BG[2], 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  if (gameState == STATE_MENU) {
    displayMenu();
  } else if (gameState == STATE_SETUP) {
    displaySetup();
  } else if (gameState == STATE_LEADERBOARD) {
    displayLeaderboard();
  } else if (gameState == STATE_INSTRUCTIONS) {
    displayInstructions();
  } else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
    displayBoard();
    if (gameState == STATE_PAUSED) {
      DrawRectangle(250, 390, 280, 74, COL_PANEL);
      drawBoxOutline(250, 390, 280, 74, 2, COL_INK);
      DrawString(332, 422, "PAUSED", COL_INK);
      drawSmallText(286, 402, "Press P to resume | M: Menu", COL_MUTED);
    } else {
      drawSmallText(BOARD_START_X, 10,
                    "Board preview  |  P: Pause  |  M / ESC: Menu  (Driving arrives in Milestone 5)",
                    COL_MUTED);
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    displayGameOver();
  }

  glutSwapBuffers();
}

/**
 * FUNCTION: NonPrintableKeys
 * Purpose: Handles special keys (F1/F2 shortcuts on Menu, Left/Right taxi
 *          toggle on Setup).
 * Parameters: key - GLUT_KEY_* constant; x, y - mouse position (unused).
 * Concepts: State-dependent special-key dispatch.
 */
void NonPrintableKeys(int key, int x, int y) {
  if (gameState == STATE_MENU) {
    if (key == GLUT_KEY_F1) {
      gameState = STATE_LEADERBOARD;
    } else if (key == GLUT_KEY_F2) {
      gameState = STATE_INSTRUCTIONS;
    }
  } else if (gameState == STATE_SETUP) {
    if (key == GLUT_KEY_LEFT) {
      taxiType = TAXI_YELLOW;
    } else if (key == GLUT_KEY_RIGHT) {
      taxiType = TAXI_RED;
    }
  }
  glutPostRedisplay();
}

/**
 * FUNCTION: PrintableKeys
 * Purpose: Handles ASCII keyboard navigation across all 8 game states,
 *          including live Driver Name typing on STATE_SETUP.
 * Parameters: key - ASCII key code; x, y - mouse position (unused).
 * Concepts: Event-driven keyboard handling and character validation.
 */
void PrintableKeys(unsigned char key, int x, int y) {
  if (gameState == STATE_MENU) {
    if (key == 13 || key == 10) {
      gameState = STATE_SETUP;
    } else if (key == 'l' || key == 'L') {
      gameState = STATE_LEADERBOARD;
    } else if (key == 'i' || key == 'I') {
      gameState = STATE_INSTRUCTIONS;
    } else if (key == KEY_ESC) {
      exit(0);
    }
  } else if (gameState == STATE_SETUP) {
    if (key == 13 || key == 10) {
      if (playerName.empty()) {
        playerName = "Driver";
      }
      gameState = STATE_PLAYING;
    } else if (key == KEY_ESC) {
      gameState = STATE_MENU;
    } else if (key == 9) { // Tab toggles Yellow <-> Red taxi
      taxiType = (taxiType == TAXI_YELLOW) ? TAXI_RED : TAXI_YELLOW;
    } else if (key == 8 || key == 127) { // Backspace
      if (!playerName.empty()) {
        playerName.erase(playerName.size() - 1, 1);
      }
      setupNameEdited = true;
    } else if (key >= 32 && key <= 126 && (int)playerName.size() < 16) {
      if (!setupNameEdited && playerName == "Driver") {
        playerName = "";
        setupNameEdited = true;
      }
      playerName += (char)key;
    }
  } else if (gameState == STATE_LEADERBOARD ||
             gameState == STATE_INSTRUCTIONS) {
    if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
    if (key == 'p' || key == 'P') {
      gameState = (gameState == STATE_PLAYING) ? STATE_PAUSED : STATE_PLAYING;
    } else if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    if (key == 'r' || key == 'R') {
      gameState = STATE_PLAYING;
    } else if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    }
  }
  glutPostRedisplay();
}

/**
 * FUNCTION: MouseMoved
 * Purpose: Updates hover highlights on Menu and Setup buttons.
 * Parameters: x, y - physical mouse coordinates.
 * Concepts: Mouse scaling and Y-inversion for OpenGL coordinates.
 */
void MouseMoved(int x, int y) {
  int glX = (x * WINDOW_WIDTH) / currentWinW;
  int glY = WINDOW_HEIGHT - ((y * WINDOW_HEIGHT) / currentWinH);
  int nextHover = -1;

  if (gameState == STATE_MENU) {
    if (glX >= MENU_BTN_X && glX <= MENU_BTN_X + MENU_BTN_W) {
      if (glY >= MENU_PLAY_Y && glY <= MENU_PLAY_Y + MENU_BTN_H) {
        nextHover = 0;
      } else if (glY >= MENU_SCORES_Y && glY <= MENU_SCORES_Y + MENU_BTN_H) {
        nextHover = 1;
      } else if (glY >= MENU_RULES_Y && glY <= MENU_RULES_Y + MENU_BTN_H) {
        nextHover = 2;
      } else if (glY >= MENU_EXIT_Y && glY <= MENU_EXIT_Y + MENU_BTN_H) {
        nextHover = 3;
      }
    }
  } else if (gameState == STATE_SETUP) {
    if (glX >= SETUP_START_X && glX <= SETUP_START_X + SETUP_START_W &&
        glY >= SETUP_START_Y && glY <= SETUP_START_Y + SETUP_START_H) {
      nextHover = 0;
    } else if (glX >= SETUP_YELLOW_X && glX <= SETUP_YELLOW_X + SETUP_TAXI_W &&
               glY >= SETUP_TAXI_Y && glY <= SETUP_TAXI_Y + SETUP_TAXI_H) {
      nextHover = 4;
    } else if (glX >= SETUP_RED_X && glX <= SETUP_RED_X + SETUP_TAXI_W &&
               glY >= SETUP_TAXI_Y && glY <= SETUP_TAXI_Y + SETUP_TAXI_H) {
      nextHover = 5;
    }
  }

  if (nextHover != menuHover) {
    menuHover = nextHover;
    glutPostRedisplay();
  }
}

/**
 * FUNCTION: MouseClicked
 * Purpose: Handles left clicks across Menu, Setup, Leaderboard, Instructions,
 *          and Game Over buttons.
 * Parameters: button, state, x, y - mouse event data.
 * Concepts: Hit-box checks with scaled OpenGL coordinates.
 */
void MouseClicked(int button, int state, int x, int y) {
  if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
    return;
  }

  int glX = (x * WINDOW_WIDTH) / currentWinW;
  int glY = WINDOW_HEIGHT - ((y * WINDOW_HEIGHT) / currentWinH);

  if (gameState == STATE_MENU) {
    if (glX >= MENU_BTN_X && glX <= MENU_BTN_X + MENU_BTN_W) {
      if (glY >= MENU_PLAY_Y && glY <= MENU_PLAY_Y + MENU_BTN_H) {
        gameState = STATE_SETUP;
      } else if (glY >= MENU_SCORES_Y && glY <= MENU_SCORES_Y + MENU_BTN_H) {
        gameState = STATE_LEADERBOARD;
      } else if (glY >= MENU_RULES_Y && glY <= MENU_RULES_Y + MENU_BTN_H) {
        gameState = STATE_INSTRUCTIONS;
      } else if (glY >= MENU_EXIT_Y && glY <= MENU_EXIT_Y + MENU_BTN_H) {
        exit(0);
      }
    }
  } else if (gameState == STATE_SETUP) {
    if (glX >= SETUP_YELLOW_X && glX <= SETUP_YELLOW_X + SETUP_TAXI_W &&
        glY >= SETUP_TAXI_Y && glY <= SETUP_TAXI_Y + SETUP_TAXI_H) {
      taxiType = TAXI_YELLOW;
    } else if (glX >= SETUP_RED_X && glX <= SETUP_RED_X + SETUP_TAXI_W &&
               glY >= SETUP_TAXI_Y && glY <= SETUP_TAXI_Y + SETUP_TAXI_H) {
      taxiType = TAXI_RED;
    } else if (glX >= SETUP_START_X && glX <= SETUP_START_X + SETUP_START_W &&
               glY >= SETUP_START_Y && glY <= SETUP_START_Y + SETUP_START_H) {
      if (playerName.empty()) {
        playerName = "Driver";
      }
      gameState = STATE_PLAYING;
    } else if (glX >= BACK_BTN_X && glX <= BACK_BTN_X + BACK_BTN_W &&
               glY >= BACK_BTN_Y && glY <= BACK_BTN_Y + BACK_BTN_H) {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_LEADERBOARD ||
             gameState == STATE_INSTRUCTIONS) {
    if (glX >= BACK_BTN_X && glX <= BACK_BTN_X + BACK_BTN_W &&
        glY >= BACK_BTN_Y && glY <= BACK_BTN_Y + BACK_BTN_H) {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    if (glX >= RESTART_BTN_X && glX <= RESTART_BTN_X + END_BTN_W &&
        glY >= RESTART_BTN_Y && glY <= RESTART_BTN_Y + END_BTN_H) {
      gameState = STATE_PLAYING;
    } else if (glX >= MENU_BTN2_X && glX <= MENU_BTN2_X + END_BTN_W &&
               glY >= MENU_BTN2_Y && glY <= MENU_BTN2_Y + END_BTN_H) {
      gameState = STATE_MENU;
    }
  }
  glutPostRedisplay();
}

/**
 * FUNCTION: Timer
 * Purpose: Advances animation tick every TIMER_MS milliseconds (blinking text
 *          cursor on the Setup screen) and redraws the window.
 * Parameters: unused - required GLUT timer callback parameter.
 * Concepts: Periodic callback loop.
 */
void Timer(int unused) {
  animTick++;
  if (gameState == STATE_SETUP) {
    glutPostRedisplay();
  }
  glutTimerFunc(TIMER_MS, Timer, 0);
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
  glutSpecialFunc(NonPrintableKeys);
  glutKeyboardFunc(PrintableKeys);
  glutPassiveMotionFunc(MouseMoved);
  glutMouseFunc(MouseClicked);
  glutTimerFunc(TIMER_MS, Timer, 0);

  glutMainLoop();
  return 0;
}
