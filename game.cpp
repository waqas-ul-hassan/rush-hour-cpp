// ============================================================
//  game.cpp  -  Rush Hour Game (Beginner C++ Edition)
//  Department of Computing - Programming Fundamentals Project
//
//  HOW TO BUILD AND RUN:
//    make clean
//    make
//    ./game
//
//  CONCEPTS USED (First-Semester Programming Fundamentals):
//    - Variables, constants, if/else, switch, for loops
//    - Simple single-purpose functions
//    - 1D array (menu labels) and 2D array (20 x 20 game board)
//    - No pointers, no dynamic memory allocation, no classes
// ============================================================

#include "util.h"   // Teacher-provided graphics & GLUT helpers
#include <cmath>    // Included by starter template for math helpers
#include <iostream> // For cout (terminal messages)
#include <string>   // For string variables

using namespace std;

// ============================================================
//  CONSTANTS (Fixed Game Settings)
//  Constants never change while the program is running.
// ============================================================

// Window dimensions in pixels (same as starter project).
const int WINDOW_WIDTH = 1020;
const int WINDOW_HEIGHT = 840;

// Official 20 x 20 game board dimensions.
const int BOARD_ROWS = 20;
const int BOARD_COLS = 20;

// Each grid cell is 36 x 36 pixels -> 20 * 36 = 720 x 720 pixel board.
const int CELL_SIZE = 36;

// Bottom-left pixel corner where the 20 x 20 board starts on screen.
const int BOARD_START_X = 30;
const int BOARD_START_Y = 30;

// Official time limit: 3 minutes = 180 seconds.
const int GAME_TIME_LIMIT = 180;

// Official winning score target: 100 or more points within 3 minutes.
const int WIN_SCORE = 100;

// FreeGLUT Timer interval in milliseconds (50 ms = 20 ticks per second).
const int TIMER_MS = 50;

// Game screen states (controls what is drawn and which keys work).
const int STATE_MENU = 0;
const int STATE_INSTRUCTIONS = 1;
const int STATE_PLAYING = 2;
const int STATE_PAUSED = 3;
const int STATE_WIN = 4;
const int STATE_LOSE = 5;

// Movement directions for the player's car.
const int DIR_UP = 0;
const int DIR_DOWN = 1;
const int DIR_LEFT = 2;
const int DIR_RIGHT = 3;

// Board cell values (more object codes will be added after official rules).
const int CELL_EMPTY = 0;

// Main menu button coordinates (shared by drawing and mouse click checks).
const int MENU_BTN_X = 330;
const int MENU_BTN_W = 360;
const int MENU_BTN_H = 60;
const int MENU_FIRST_BTN_Y = 470;
const int MENU_BTN_GAP = 85;
const int MENU_COUNT = 3;

// Back button coordinates on Instructions screen.
const int BACK_BTN_X = 360;
const int BACK_BTN_Y = 50;
const int BACK_BTN_W = 300;
const int BACK_BTN_H = 50;

// Game-over screen button coordinates.
const int RESTART_BTN_X = 210;
const int RESTART_BTN_Y = 180;
const int MENU_BTN2_X = 550;
const int MENU_BTN2_Y = 180;
const int END_BTN_W = 260;
const int END_BTN_H = 54;

// ============================================================
//  GLOBAL VARIABLES (Shared Game Memory)
// ============================================================

// 2D Array representing the 20 x 20 Rush Hour board.
// board[row][col] stores what is inside each cell (0 = empty road).
int board[BOARD_ROWS][BOARD_COLS];

// Preserved starter variables: pixel position of the player's car and score.
int carX = BOARD_START_X;
int carY = BOARD_START_Y;
int score = 0;

// Player position in 2D board coordinates (row 0 = top, row 19 = bottom).
int playerRow = 19;
int playerCol = 0;
int playerDir = DIR_UP;

// Countdown timer state (seconds remaining and millisecond accumulator).
int timeRemaining = GAME_TIME_LIMIT;
int msCounter = 0;

// Current screen state and highlighted menu option.
int gameState = STATE_MENU;
int menuChoice = 0;

// Short feedback message shown on the right-side panel.
string statusText = "Ready";

// ============================================================
//  COORDINATE & UTILITY HELPERS
// ============================================================

// Converts a board column (0..19) into its OpenGL pixel X position.
int colToPixelX(int col) { return BOARD_START_X + col * CELL_SIZE; }

// Converts a board row (0..19) into its OpenGL pixel Y position.
// Note (Roman Urdu): Array mein row 0 upar hoti hai, lekin OpenGL mein y=0
// neeche hota hai, is liye (BOARD_ROWS - 1 - row) se row flip karte hain.
int rowToPixelY(int row) {
  return BOARD_START_Y + (BOARD_ROWS - 1 - row) * CELL_SIZE;
}

// Updates starter pixel variables carX and carY from board coordinates.
void syncCarPixels() {
  carX = colToPixelX(playerCol);
  carY = rowToPixelY(playerRow);
}

// Formats remaining seconds as "MM:SS" (for example, 180 -> "03:00").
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

// Draws a rectangle border using four straight lines.
void drawBoxOutline(int x, int y, int width, int height, int thickness,
                    float color[]) {
  DrawLine(x, y, x + width, y, thickness, color);
  DrawLine(x, y + height, x + width, y + height, thickness, color);
  DrawLine(x, y, x, y + height, thickness, color);
  DrawLine(x + width, y, x + width, y + height, thickness, color);
}

// ============================================================
//  CORE GAME LOGIC FUNCTIONS
// ============================================================

// Sets every cell of the 20 x 20 board to CELL_EMPTY using nested loops.
void initializeBoard() {
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      board[r][c] = CELL_EMPTY;
    }
  }
}

// Resets board, player position, score, and 3-minute timer to begin playing.
void startGame() {
  initializeBoard();

  playerRow = BOARD_ROWS - 1; // Bottom-left row (row 19)
  playerCol = 0;              // Leftmost column (col 0)
  playerDir = DIR_UP;
  syncCarPixels();

  score = 0;
  timeRemaining = GAME_TIME_LIMIT;
  msCounter = 0;
  statusText = "Driving";
  gameState = STATE_PLAYING;
}

// Checks if (nextRow, nextCol) is inside the 20 x 20 board boundaries.
// Collision checks against obstacles/cars will be added once rules are
// confirmed.
bool checkMove(int nextRow, int nextCol) {
  if (nextRow < 0 || nextRow >= BOARD_ROWS) {
    return false;
  }
  if (nextCol < 0 || nextCol >= BOARD_COLS) {
    return false;
  }
  return true;
}

// Attempts to move the player's car one cell in the given direction.
void moveVehicle(int direction) {
  playerDir = direction; // Turn the car toward the pressed key

  int nextRow = playerRow;
  int nextCol = playerCol;

  if (direction == DIR_UP) {
    nextRow = playerRow - 1;
  } else if (direction == DIR_DOWN) {
    nextRow = playerRow + 1;
  } else if (direction == DIR_LEFT) {
    nextCol = playerCol - 1;
  } else if (direction == DIR_RIGHT) {
    nextCol = playerCol + 1;
  }

  if (checkMove(nextRow, nextCol)) {
    playerRow = nextRow;
    playerCol = nextCol;
    syncCarPixels();
    statusText = "Driving";
  } else {
    statusText = "Boundary Hit";
  }
}

// Checks the official winning rule: 100 or more points within 3 minutes.
bool checkWin() {
  if (score >= WIN_SCORE && timeRemaining >= 0) {
    return true;
  }
  return false;
}

// Advances the 3-minute countdown every 50 ms without freezing the screen.
void updateTimer() {
  if (gameState != STATE_PLAYING) {
    return;
  }

  msCounter = msCounter + TIMER_MS;

  // 1000 milliseconds = 1 full second
  if (msCounter >= 1000) {
    msCounter = 0;
    timeRemaining = timeRemaining - 1;

    if (timeRemaining <= 0) {
      timeRemaining = 0;
      if (checkWin()) {
        gameState = STATE_WIN;
      } else {
        gameState = STATE_LOSE;
      }
    }
  }
}

// ============================================================
//  GRAPHICS & SCREEN DISPLAY FUNCTIONS
// ============================================================

// Preserved from starter code: draws the player's car at (carX, carY)
// with a roof and two front headlights showing which way it is facing.
void drawCar() {
  // Car body inside the 36 x 36 cell (with 4px padding on each side).
  DrawSquare(carX + 4, carY + 4, CELL_SIZE - 8, colors[YELLOW]);

  // Smaller cabin square in the center of the car.
  DrawSquare(carX + 10, carY + 10, CELL_SIZE - 20, colors[DARK_ORANGE]);

  // Front headlights based on current direction.
  if (playerDir == DIR_UP) {
    DrawCircle(carX + 11, carY + CELL_SIZE - 6, 3, colors[YELLOW]);
    DrawCircle(carX + CELL_SIZE - 11, carY + CELL_SIZE - 6, 3, colors[YELLOW]);
  } else if (playerDir == DIR_DOWN) {
    DrawCircle(carX + 11, carY + 6, 3, colors[YELLOW]);
    DrawCircle(carX + CELL_SIZE - 11, carY + 6, 3, colors[YELLOW]);
  } else if (playerDir == DIR_LEFT) {
    DrawCircle(carX + 6, carY + 11, 3, colors[YELLOW]);
    DrawCircle(carX + 6, carY + CELL_SIZE - 11, 3, colors[YELLOW]);
  } else if (playerDir == DIR_RIGHT) {
    DrawCircle(carX + CELL_SIZE - 6, carY + 11, 3, colors[YELLOW]);
    DrawCircle(carX + CELL_SIZE - 6, carY + CELL_SIZE - 11, 3, colors[YELLOW]);
  }
}

// Draws the 20 x 20 game board grid and its outer boundary border.
void displayBoard() {
  int boardWidth = BOARD_COLS * CELL_SIZE;
  int boardHeight = BOARD_ROWS * CELL_SIZE;

  // Dark road background for the whole 20 x 20 board.
  DrawRectangle(BOARD_START_X, BOARD_START_Y, boardWidth, boardHeight,
                colors[DARK_SLATE_GRAY]);

  // Subtle checkerboard shading on cells to make each grid square easy to see.
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      if ((r + c) % 2 == 0) {
        int cellX = colToPixelX(c);
        int cellY = rowToPixelY(r);
        DrawSquare(cellX + 1, cellY + 1, CELL_SIZE - 2, colors[DIM_GRAY]);
      }
    }
  }

  // Horizontal and vertical lines dividing the 20 rows and 20 columns.
  for (int r = 0; r <= BOARD_ROWS; r++) {
    int lineY = BOARD_START_Y + r * CELL_SIZE;
    DrawLine(BOARD_START_X, lineY, BOARD_START_X + boardWidth, lineY, 1,
             colors[GRAY]);
  }
  for (int c = 0; c <= BOARD_COLS; c++) {
    int lineX = BOARD_START_X + c * CELL_SIZE;
    DrawLine(lineX, BOARD_START_Y, lineX, BOARD_START_Y + boardHeight, 1,
             colors[GRAY]);
  }

  // Outer gold border marking the strict 20 x 20 boundary.
  drawBoxOutline(BOARD_START_X - 2, BOARD_START_Y - 2, boardWidth + 4,
                 boardHeight + 4, 3, colors[GOLD]);
}

// Draws the top score/timer bar and right-side information panel.
void displayHUD() {
  // Top bar above the 20 x 20 board.
  DrawRectangle(30, 765, 960, 55, colors[RED]);
  drawBoxOutline(30, 765, 960, 55, 2, colors[SEA_GREEN]);

  if (timeRemaining <= 30) {
    DrawString(50, 784, "TIME: " + formatTime(timeRemaining), colors[TOMATO]);
  } else {
    DrawString(50, 784, "TIME: " + formatTime(timeRemaining),
               colors[LIME_GREEN]);
  }

  DrawString(250, 784, "SCORE: " + Num2Str(score), colors[GOLD]);
  DrawString(450, 784, "GOAL: " + Num2Str(WIN_SCORE) + "+", colors[WHITE]);
  DrawString(650, 784,
             "POS: (" + Num2Str(playerRow) + ", " + Num2Str(playerCol) + ")",
             colors[LIGHT_STEEL_BLUE]);

  // Right-side info panel next to the board.
  int panelX = BOARD_START_X + BOARD_COLS * CELL_SIZE + 20; // 770
  int panelW = 220;
  int panelH = BOARD_ROWS * CELL_SIZE; // 720
  DrawRectangle(panelX, BOARD_START_Y, panelW, panelH, colors[MIDNIGHT_BLUE]);
  drawBoxOutline(panelX, BOARD_START_Y, panelW, panelH, 2, colors[STEEL_BLUE]);

  DrawString(panelX + 20, 705, "RUSH HOUR", colors[GOLD]);
  DrawString(panelX + 20, 660, "Board: 20 x 20", colors[WHITE]);
  DrawString(panelX + 20, 625, "Limit: 03:00", colors[WHITE]);
  DrawString(panelX + 20, 590, "Win: 100+ pts", colors[LIME_GREEN]);

  DrawLine(panelX + 12, 560, panelX + panelW - 12, 560, 1, colors[STEEL_BLUE]);

  DrawString(panelX + 20, 520, "Controls:", colors[CYAN]);
  DrawString(panelX + 20, 485, "Arrows / WASD", colors[WHITE]);
  DrawString(panelX + 20, 450, "P : Pause", colors[WHITE]);
  DrawString(panelX + 20, 415, "R : Restart", colors[WHITE]);
  DrawString(panelX + 20, 380, "M : Main Menu", colors[WHITE]);

  DrawLine(panelX + 12, 345, panelX + panelW - 12, 345, 1, colors[STEEL_BLUE]);

  DrawString(panelX + 20, 310, "Status:", colors[CYAN]);
  DrawString(panelX + 20, 275, statusText, colors[YELLOW]);

  DrawString(panelX + 20, 110, "[Awaiting Official", colors[ORANGE]);
  DrawString(panelX + 20, 80, " Rules & Scoring]", colors[ORANGE]);

  // Draw pause box over the board if the game is paused.
  if (gameState == STATE_PAUSED) {
    DrawRectangle(210, 290, 360, 210, colors[MIDNIGHT_BLUE]);
    drawBoxOutline(210, 290, 360, 210, 3, colors[GOLD]);
    DrawString(325, 455, "PAUSED", colors[GOLD]);
    DrawString(255, 405, "P : Resume Game", colors[WHITE]);
    DrawString(255, 360, "R : Restart Game", colors[WHITE]);
    DrawString(255, 315, "M : Main Menu", colors[WHITE]);
  }
}

// Draws the Main Menu using a 1D array of button labels and a for loop.
void displayMenu() {
  string menuItems[MENU_COUNT] = {"1. Start Game", "2. Instructions & Rules",
                                  "3. Exit"};

  DrawRectangle(160, 170, 700, 570, colors[MIDNIGHT_BLUE]);
  drawBoxOutline(160, 170, 700, 570, 3, colors[STEEL_BLUE]);

  DrawString(425, 685, "RUSH HOUR", colors[GOLD]);
  DrawString(260, 635, "Department of Computing  |  PF Lab Project",
             colors[LIGHT_STEEL_BLUE]);
  DrawString(235, 585, "20 x 20 Board  |  Win: 100+ Points in 3 Mins",
             colors[ORANGE]);

  for (int i = 0; i < MENU_COUNT; i++) {
    int btnY = MENU_FIRST_BTN_Y - i * MENU_BTN_GAP;

    if (menuChoice == i) {
      DrawRectangle(MENU_BTN_X, btnY, MENU_BTN_W, MENU_BTN_H,
                    colors[DARK_GOLDEN_ROD]);
      drawBoxOutline(MENU_BTN_X, btnY, MENU_BTN_W, MENU_BTN_H, 3,
                     colors[YELLOW]);
      DrawString(MENU_BTN_X + 45, btnY + 21, menuItems[i], colors[WHITE]);
    } else {
      DrawRectangle(MENU_BTN_X, btnY, MENU_BTN_W, MENU_BTN_H,
                    colors[DARK_SLATE_GRAY]);
      drawBoxOutline(MENU_BTN_X, btnY, MENU_BTN_W, MENU_BTN_H, 1,
                     colors[SILVER]);
      DrawString(MENU_BTN_X + 45, btnY + 21, menuItems[i], colors[GAINSBORO]);
    }
  }

  DrawString(230, 200, "Use UP/DOWN + ENTER, Keys 1-3, or Mouse Click",
             colors[LIGHT_GRAY]);
}

// Draws the Instructions and Rules screen.
void displayInstructions() {
  DrawString(330, 765, "INSTRUCTIONS & RULES", colors[GOLD]);

  DrawRectangle(90, 130, 840, 590, colors[MIDNIGHT_BLUE]);
  drawBoxOutline(90, 130, 840, 590, 2, colors[STEEL_BLUE]);

  DrawString(130, 660, "Controls:", colors[CYAN]);
  DrawString(150, 615, "Arrow Keys or W A S D : Move vehicle on board",
             colors[WHITE]);
  DrawString(150, 570, "P : Pause / Resume timer", colors[WHITE]);
  DrawString(150, 525, "R : Restart game", colors[WHITE]);
  DrawString(150, 480, "M / ESC : Return to Main Menu", colors[WHITE]);

  DrawString(130, 405, "Confirmed Assignment Rules:", colors[LIME_GREEN]);
  DrawString(150, 360, "- Board size is 20 x 20 with strict boundaries.",
             colors[WHITE]);
  DrawString(150, 315, "- Time limit is 3 minutes (180 seconds).",
             colors[WHITE]);
  DrawString(150, 270, "- Win by scoring 100 or more points within 3 mins.",
             colors[WHITE]);

  DrawString(130, 195, "[Official vehicles, obstacles & scoring pending doc]",
             colors[ORANGE]);

  // Back button
  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H,
                colors[DARK_SLATE_GRAY]);
  drawBoxOutline(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 2,
                 colors[GOLD]);
  DrawString(BACK_BTN_X + 35, BACK_BTN_Y + 17, "Back to Menu (M / ESC)",
             colors[WHITE]);
}

// Draws the Win or Game Over screen when a session finishes.
void displayGameOver() {
  DrawRectangle(160, 260, 700, 440, colors[MIDNIGHT_BLUE]);
  drawBoxOutline(160, 260, 700, 440, 3, colors[GOLD]);

  if (gameState == STATE_WIN) {
    DrawString(395, 640, "YOU WON!", colors[LIME_GREEN]);
    DrawString(245, 575, "You achieved 100+ points within 3 minutes!",
               colors[WHITE]);
  } else {
    DrawString(390, 640, "TIME UP!", colors[TOMATO]);
    DrawString(245, 575, "Three minutes finished before reaching 100 points.",
               colors[WHITE]);
  }

  DrawString(260, 495, "Final Score: " + Num2Str(score), colors[GOLD]);
  DrawString(260, 445, "Time Remaining: " + formatTime(timeRemaining),
             colors[WHITE]);

  // Restart button
  DrawRectangle(RESTART_BTN_X, RESTART_BTN_Y, END_BTN_W, END_BTN_H,
                colors[SEA_GREEN]);
  drawBoxOutline(RESTART_BTN_X, RESTART_BTN_Y, END_BTN_W, END_BTN_H, 2,
                 colors[WHITE]);
  DrawString(RESTART_BTN_X + 40, RESTART_BTN_Y + 18, "Restart (R)",
             colors[WHITE]);

  // Main Menu button
  DrawRectangle(MENU_BTN2_X, MENU_BTN2_Y, END_BTN_W, END_BTN_H,
                colors[DARK_SLATE_GRAY]);
  drawBoxOutline(MENU_BTN2_X, MENU_BTN2_Y, END_BTN_W, END_BTN_H, 2,
                 colors[GOLD]);
  DrawString(MENU_BTN2_X + 40, MENU_BTN2_Y + 18, "Main Menu (M)",
             colors[WHITE]);
}

// ============================================================
//  STARTER-PRESERVED OPENGL / FREEGLUT CALLBACKS
// ============================================================

// Sets up the 2D screen coordinate system: (0,0) bottom-left to (width,height)
// top-right.
void SetCanvasSize(int width, int height) {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, width, 0, height, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

// Called automatically whenever the screen needs to be redrawn.
void GameDisplay() {
  glClearColor(0.06, 0.08, 0.12, 1.0);
  glClear(GL_COLOR_BUFFER_BIT);

  if (gameState == STATE_MENU) {
    displayMenu();
  } else if (gameState == STATE_INSTRUCTIONS) {
    displayInstructions();
  } else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
    displayBoard();
    drawCar();
    displayHUD();
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    displayGameOver();
  }

  glutSwapBuffers();
}

// Runs the selected Main Menu option (0 = Start, 1 = Instructions, 2 = Exit).
void activateMenuChoice(int choice) {
  if (choice == 0) {
    startGame();
  } else if (choice == 1) {
    gameState = STATE_INSTRUCTIONS;
  } else if (choice == 2) {
    exit(0);
  }
}

// Called automatically when arrow keys are pressed.
void NonPrintableKeys(int key, int x, int y) {
  if (gameState == STATE_MENU) {
    if (key == GLUT_KEY_UP) {
      menuChoice = menuChoice - 1;
      if (menuChoice < 0) {
        menuChoice = MENU_COUNT - 1;
      }
    } else if (key == GLUT_KEY_DOWN) {
      menuChoice = menuChoice + 1;
      if (menuChoice >= MENU_COUNT) {
        menuChoice = 0;
      }
    }
  } else if (gameState == STATE_PLAYING) {
    if (key == GLUT_KEY_UP) {
      moveVehicle(DIR_UP);
    } else if (key == GLUT_KEY_DOWN) {
      moveVehicle(DIR_DOWN);
    } else if (key == GLUT_KEY_LEFT) {
      moveVehicle(DIR_LEFT);
    } else if (key == GLUT_KEY_RIGHT) {
      moveVehicle(DIR_RIGHT);
    }
  }

  glutPostRedisplay();
}

// Called automatically when normal keys (letters, numbers, Enter, Escape) are
// pressed.
void PrintableKeys(unsigned char key, int x, int y) {
  if (gameState == STATE_MENU) {
    if (key == 13) { // Enter key
      activateMenuChoice(menuChoice);
    } else if (key == '1') {
      menuChoice = 0;
      activateMenuChoice(0);
    } else if (key == '2') {
      menuChoice = 1;
      activateMenuChoice(1);
    } else if (key == '3' || key == KEY_ESC) {
      exit(0);
    }
  } else if (gameState == STATE_INSTRUCTIONS) {
    if (key == KEY_ESC || key == 'm' || key == 'M' || key == 'b' ||
        key == 'B') {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
    if (key == 'p' || key == 'P') {
      if (gameState == STATE_PLAYING) {
        gameState = STATE_PAUSED;
        statusText = "Paused";
      } else {
        gameState = STATE_PLAYING;
        statusText = "Resumed";
      }
    } else if (key == 'r' || key == 'R') {
      startGame();
    } else if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    } else if (gameState == STATE_PLAYING) {
      if (key == 'w' || key == 'W') {
        moveVehicle(DIR_UP);
      } else if (key == 's' || key == 'S') {
        moveVehicle(DIR_DOWN);
      } else if (key == 'a' || key == 'A') {
        moveVehicle(DIR_LEFT);
      } else if (key == 'd' || key == 'D') {
        moveVehicle(DIR_RIGHT);
      }
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    if (key == 'r' || key == 'R') {
      startGame();
    } else if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    }
  }

  glutPostRedisplay();
}

// Called automatically every 50 ms by FreeGLUT.
void Timer(int unused) {
  updateTimer();

  glutTimerFunc(TIMER_MS, Timer, 0);
  glutPostRedisplay();
}

// Called when the mouse moves without holding a button down.
void MouseMoved(int x, int y) {
  if (gameState == STATE_MENU) {
    int glX = x;
    int glY =
        WINDOW_HEIGHT - y; // Convert top-left mouse Y to bottom-left OpenGL Y

    for (int i = 0; i < MENU_COUNT; i++) {
      int btnY = MENU_FIRST_BTN_Y - i * MENU_BTN_GAP;
      if (glX >= MENU_BTN_X && glX <= MENU_BTN_X + MENU_BTN_W && glY >= btnY &&
          glY <= btnY + MENU_BTN_H) {
        if (menuChoice != i) {
          menuChoice = i;
          glutPostRedisplay();
        }
        break;
      }
    }
  }
}

// Called when the mouse moves while a button is held down.
void MousePressedAndMoved(int x, int y) {}

// Called when a mouse button is clicked inside the window.
void MouseClicked(int button, int state, int x, int y) {
  if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
    return;
  }

  int glX = x;
  int glY =
      WINDOW_HEIGHT - y; // Convert top-left mouse Y to bottom-left OpenGL Y

  if (gameState == STATE_MENU) {
    for (int i = 0; i < MENU_COUNT; i++) {
      int btnY = MENU_FIRST_BTN_Y - i * MENU_BTN_GAP;
      if (glX >= MENU_BTN_X && glX <= MENU_BTN_X + MENU_BTN_W && glY >= btnY &&
          glY <= btnY + MENU_BTN_H) {
        menuChoice = i;
        activateMenuChoice(i);
        break;
      }
    }
  } else if (gameState == STATE_INSTRUCTIONS) {
    if (glX >= BACK_BTN_X && glX <= BACK_BTN_X + BACK_BTN_W &&
        glY >= BACK_BTN_Y && glY <= BACK_BTN_Y + BACK_BTN_H) {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    if (glX >= RESTART_BTN_X && glX <= RESTART_BTN_X + END_BTN_W &&
        glY >= RESTART_BTN_Y && glY <= RESTART_BTN_Y + END_BTN_H) {
      startGame();
    } else if (glX >= MENU_BTN2_X && glX <= MENU_BTN2_X + END_BTN_W &&
               glY >= MENU_BTN2_Y && glY <= MENU_BTN2_Y + END_BTN_H) {
      gameState = STATE_MENU;
    }
  }

  glutPostRedisplay();
}

// ============================================================
//  main  -  Program Entry Point
// ============================================================
int main(int argc, char *argv[]) {
  InitRandomizer();
  initializeBoard();
  syncCarPixels();

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowPosition(50, 50);
  glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
  glutCreateWindow("Rush Hour - Department of Computing");
  SetCanvasSize(WINDOW_WIDTH, WINDOW_HEIGHT);

  glutDisplayFunc(GameDisplay);
  glutSpecialFunc(NonPrintableKeys);
  glutKeyboardFunc(PrintableKeys);
  glutMouseFunc(MouseClicked);
  glutPassiveMotionFunc(MouseMoved);
  glutMotionFunc(MousePressedAndMoved);
  glutTimerFunc(TIMER_MS, Timer, 0);

  glutMainLoop();
  return 0;
}
