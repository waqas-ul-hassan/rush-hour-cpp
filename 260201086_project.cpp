// Name : Waqas Ul Hassan
// Rollnumber : 260201086
// Class : CS7A

// ============================================================
//  game.cpp  -  Rush Hour Taxi (Easy Beginner C++ Edition)
//  Department of Computing - Programming Fundamentals Project
//
//  HOW TO BUILD AND RUN:
//    make clean && make && ./game
//
//  SIMPLE CONCEPTS USED:
//    - Variables, loops, if/else, simple functions, <fstream>
//    - Basic pointers & dynamic memory (new / delete[])
// ============================================================

#include "util.h"   // Drawing helpers, colors[], Num2Str(), FreeGLUT
#include <cmath>    // abs() for distance checks
#include <cstdlib>  // rand(), exit()
#include <fstream>  // ifstream / ofstream for highscores.txt
#include <iostream> // cout for simple console info
#include <string>   // string variables

using namespace std;

// ============================================================
//  1. EASY VIVA SETTINGS (Change numbers here to customize!)
// ============================================================

// Window & 20x20 grid size (1-to-1 simple pixel coordinates).
const int WINDOW_WIDTH = 1020;
const int WINDOW_HEIGHT = 840;
const int BOARD_ROWS = 20;
const int BOARD_COLS = 20;
const int CELL_SIZE = 36;
const int BOARD_START_X = 30;
const int BOARD_START_Y = 30;

// Timer, goal, traffic speed & cooldown settings.
const int GAME_TIME_LIMIT = 180;  // 3 minutes (in seconds)
const int WIN_SCORE = 100;        // Score needed to win
const int TIMER_MS = 50;          // Timer tick every 50 ms (20 ticks = 1 sec)
const int INITIAL_AI_CARS = 4;    // Cars at the start of the game
const int MAX_AI_CARS = 10;       // Max AI cars on the road
const int AI_MOVE_INTERVAL = 6;   // AI moves every 6 ticks (0.3 sec)
const int OVERTAKE_COOLDOWN = 60; // 3 sec cooldown before next overtake bonus
const int COLLISION_COOLDOWN = 6; // Prevents double penalty while holding a key

// Rewards & penalties.
const int DROP_REWARD = 10;       // Drop off passenger at Green Flag
const int OVERTAKE_BONUS = 1;     // Pass right next to an AI car
const int YELLOW_OBS_PENALTY = 4; // Yellow taxi hits building/tree/box
const int RED_OBS_PENALTY = 2;    // Red taxi hits building/tree/box
const int YELLOW_CAR_PENALTY = 2; // Yellow taxi hits AI car
const int RED_CAR_PENALTY = 3;    // Red taxi hits AI car
const int PERSON_PENALTY = 5;     // Driving into a waiting passenger

// Passengers & leaderboard settings.
const int MAX_PASSENGERS = 4;
const int MIN_DROPOFF_DIST = 6; // Green flag spawns at least 6 cells away
const int MAX_HIGH_SCORES = 5;
const string HIGHSCORE_FILE = "highscores.txt";

// ============================================================
//  2. DARK NIGHT CITY COLOR PALETTE (Red, Green, Blue: 0.0..1.0)
// ============================================================

float COL_BG[3] = {0.05f, 0.07f, 0.11f};         // Deep midnight background
float COL_PANEL[3] = {0.09f, 0.12f, 0.18f};      // Dark slate HUD & cards
float COL_CARD[3] = {0.13f, 0.17f, 0.25f};       // Lighter card / button fill
float COL_ROAD_A[3] = {1.00f, 1.00f, 1.00f};     // White road tile A (rubric B1)
float COL_ROAD_B[3] = {1.00f, 1.00f, 1.00f};     // White road tile B (rubric B1)
float COL_GRID[3] = {0.22f, 0.27f, 0.36f};       // Subtle road grid lines
float COL_LANE[3] = {0.38f, 0.46f, 0.58f};       // Dashed avenue stripes
float COL_BLDG[3] = {0.00f, 0.00f, 0.00f};       // Black building blocks (rubric B1)
float COL_SHADOW[3] = {0.03f, 0.04f, 0.07f};     // Soft dark drop shadow
float COL_WHITE[3] = {0.95f, 0.97f, 1.00f};      // Clean bright white text
float COL_MUTED[3] = {0.58f, 0.66f, 0.77f};      // Soft silver label text
float COL_GOLD[3] = {1.00f, 0.78f, 0.12f};       // Taxi gold / lit windows
float COL_CYAN[3] = {0.16f, 0.84f, 0.92f};       // Electric cyan accent
float COL_GREEN[3] = {0.12f, 0.84f, 0.52f};      // Emerald green flag / trees
float COL_DARK_GREEN[3] = {0.06f, 0.46f, 0.28f}; // Tree outer ring shadow
float COL_RED[3] = {0.95f, 0.28f, 0.34f};        // Coral red taxi / penalties
float COL_ORANGE[3] = {0.96f, 0.53f, 0.18f};     // Amber roadblock crates

// ============================================================
//  3. BOARD CODES, DIRECTIONS, SCREENS & BUTTON POSITIONS
// ============================================================

// Values stored inside board[20][20].
const int CELL_EMPTY = 0;
const int CELL_BUILDING = 1;
const int CELL_TREE = 2;
const int CELL_BOX = 3;
const int CELL_PASSENGER = 4;
const int CELL_DROPOFF = 5;

// Taxi movement directions.
const int DIR_UP = 0;
const int DIR_DOWN = 1;
const int DIR_LEFT = 2;
const int DIR_RIGHT = 3;

// Taxi types.
const int TAXI_YELLOW = 0; // Classic taxi (-4 obstacle, -3 car)
const int TAXI_RED = 1;    // Armored taxi (-2 obstacle, -2 car)

// Game screen states.
const int STATE_MENU = 0;
const int STATE_LEADERBOARD = 1;
const int STATE_INSTRUCTIONS = 2;
const int STATE_PLAYING = 3;
const int STATE_PAUSED = 4;
const int STATE_WIN = 5;
const int STATE_LOSE = 6;

// Right-side HUD panel box.
const int HUD_X = 770;
const int HUD_Y = 30;
const int HUD_W = 220;
const int HUD_H = 790;

// Menu button positions (shared by drawing and mouse click checks).
const int YELLOW_BTN_X = 180;
const int RED_BTN_X = 525;
const int TAXI_BTN_Y = 345;
const int TAXI_BTN_W = 315;
const int TAXI_BTN_H = 122;

const int START_BTN_X = 180;
const int START_BTN_Y = 240;
const int START_BTN_W = 660;
const int START_BTN_H = 58;

const int SUB_BTN_Y = 152;
const int SUB_BTN_W = 204;
const int SUB_BTN_H = 50;
const int SCORES_BTN_X = 180;
const int RULES_BTN_X = 408;
const int EXIT_BTN_X = 636;

// Back, Restart & Home button positions.
const int BACK_BTN_X = 360;
const int BACK_BTN_Y = 45;
const int BACK_BTN_W = 300;
const int BACK_BTN_H = 50;

const int RESTART_BTN_X = 210;
const int HOME_BTN_X = 550;
const int END_BTN_Y = 175;
const int END_BTN_W = 260;
const int END_BTN_H = 54;

// ============================================================
//  4. GLOBAL GAME VARIABLES (Simple Arrays & Variables)
// ============================================================

// 2D city grid (allocated dynamically in allocateMemory()).
int **board = NULL;

// Player taxi position, direction, score & profile.
int playerRow = 0;
int playerCol = 0;
int playerDir = DIR_RIGHT;
int taxiType = TAXI_YELLOW;
string playerName = "Driver";
bool nameEdited = false;
int score = 0;
bool hasPassenger = false;
int deliveredCount = 0;
int moveCount = 0;

// Waiting passengers (dynamic parallel arrays).
int *passRow = NULL;
int *passCol = NULL;
bool *passActive = NULL;

// Current Green Flag drop-off cell (-1 means none active).
int dropoffRow = -1;
int dropoffCol = -1;

// AI traffic cars (dynamic parallel arrays).
int *aiRow = NULL;
int *aiCol = NULL;
int *aiDir = NULL;
int *aiColor = NULL;
int *aiOvertakeCooldown = NULL;
bool *aiActive = NULL;
int aiTickCounter = 0;

// Timer & visual effect counters.
int timeRemaining = GAME_TIME_LIMIT;
int msCounter = 0;
int animTick = 0;
int collisionCooldown = 0;
int redMoveCooldown = 0; // Makes red taxi slower than yellow taxi
int flashTicks = 0; // Brief colored border flash after score/crash
int flashKind = 0;  // 1 = green reward, 2 = red penalty

// One simple floating text popup on the board.
string popupText = "";
int popupX = 0;
int popupY = 0;
int popupTicks = 0;
int popupKind = 0; // 0 = green, 1 = cyan, 2 = red

// Current screen state & status message.
int gameState = STATE_MENU;
string statusText = "Ready";

// Top-5 leaderboard arrays (saved in highscores.txt).
string hsName[MAX_HIGH_SCORES];
int hsScore[MAX_HIGH_SCORES];
int hsCount = 0;
bool scoreSaved = false;

// Allocate dynamic memory for board, passengers, and AI cars.
void allocateMemory() {
  board = new int *[BOARD_ROWS];
  for (int r = 0; r < BOARD_ROWS; r++)
    board[r] = new int[BOARD_COLS];
  passRow = new int[MAX_PASSENGERS];
  passCol = new int[MAX_PASSENGERS];
  passActive = new bool[MAX_PASSENGERS];
  aiRow = new int[MAX_AI_CARS];
  aiCol = new int[MAX_AI_CARS];
  aiDir = new int[MAX_AI_CARS];
  aiColor = new int[MAX_AI_CARS];
  aiOvertakeCooldown = new int[MAX_AI_CARS];
  aiActive = new bool[MAX_AI_CARS];
}

// Release all dynamically allocated memory before exiting.
void freeMemory() {
  if (board != NULL) {
    for (int r = 0; r < BOARD_ROWS; r++)
      delete[] board[r];
    delete[] board;
    board = NULL;
  }
  delete[] passRow;
  delete[] passCol;
  delete[] passActive;
  delete[] aiRow;
  delete[] aiCol;
  delete[] aiDir;
  delete[] aiColor;
  delete[] aiOvertakeCooldown;
  delete[] aiActive;
  passRow = passCol = aiRow = aiCol = aiDir = aiColor = aiOvertakeCooldown =
      NULL;
  passActive = aiActive = NULL;
}

// ============================================================
//  5. SIMPLE HELPER FUNCTIONS
// ============================================================

// Convert board column (0..19) to OpenGL pixel X.
int colToPixelX(int col) { return BOARD_START_X + col * CELL_SIZE; }

// Convert board row (0 = top, 19 = bottom) to OpenGL pixel Y.
int rowToPixelY(int row) {
  return BOARD_START_Y + (BOARD_ROWS - 1 - row) * CELL_SIZE;
}

// Return a random integer from minVal to maxVal inclusive.
int randomInt(int minVal, int maxVal) {
  if (maxVal <= minVal) {
    return minVal;
  }
  return (rand() % (maxVal - minVal + 1)) + minVal;
}

// Check if (row, col) is inside the 20x20 board.
bool isInsideBoard(int row, int col) {
  if (row < 0 || row >= BOARD_ROWS) {
    return false;
  }
  if (col < 0 || col >= BOARD_COLS) {
    return false;
  }
  return true;
}

// Format seconds into MM:SS (example: 125 -> "02:05").
string formatTime(int totalSeconds) {
  if (totalSeconds < 0) {
    totalSeconds = 0;
  }
  int mins = totalSeconds / 60;
  int secs = totalSeconds % 60;
  string minText = (mins < 10) ? ("0" + Num2Str(mins)) : Num2Str(mins);
  string secText = (secs < 10) ? ("0" + Num2Str(secs)) : Num2Str(secs);
  return minText + ":" + secText;
}

// Replace spaces with '_' so highscores.txt stays easy to read.
string cleanName(string raw) {
  string result = "";
  for (int i = 0; i < (int)raw.size(); i++) {
    if (raw[i] == ' ') {
      result += '_';
    } else {
      result += raw[i];
    }
  }
  if (result.empty()) {
    return "Driver";
  }
  return result;
}

// Draw small 12px bitmap text.
void drawSmallText(int x, int y, string text, float color[]) {
  glColor3fv(color);
  glRasterPos2i(x, y);
  for (int i = 0; i < (int)text.size(); i++) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
  }
}

// Draw medium 18px bitmap text.
void drawMediumText(int x, int y, string text, float color[]) {
  glColor3fv(color);
  glRasterPos2i(x, y);
  for (int i = 0; i < (int)text.size(); i++) {
    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
  }
}

// Draw a rectangle outline using 4 straight lines.
void drawOutline(int x, int y, int w, int h, int thickness, float color[]) {
  DrawLine(x, y, x + w, y, thickness, color);
  DrawLine(x, y + h, x + w, y + h, thickness, color);
  DrawLine(x, y, x, y + h, thickness, color);
  DrawLine(x + w, y, x + w, y + h, thickness, color);
}

// Show a brief floating message above cell (row, col).
void showPopup(int row, int col, string text, int kind) {
  popupText = text;
  popupX = colToPixelX(col) - 6;
  if (popupX < BOARD_START_X + 6) {
    popupX = BOARD_START_X + 6;
  }
  if (popupX > BOARD_START_X + BOARD_COLS * CELL_SIZE - 90) {
    popupX = BOARD_START_X + BOARD_COLS * CELL_SIZE - 90;
  }
  popupY = rowToPixelY(row) + CELL_SIZE;
  if (popupY > BOARD_START_Y + BOARD_ROWS * CELL_SIZE - 20) {
    popupY = BOARD_START_Y + BOARD_ROWS * CELL_SIZE - 20;
  }
  popupTicks = 24;
  popupKind = kind;
}

// Simple pointer helpers: update a value or swap two items via addresses.
void updateScore(int *scorePtr, int delta) { *scorePtr += delta; }
void swapInt(int *a, int *b) {
  int t = *a;
  *a = *b;
  *b = t;
}
void swapString(string *a, string *b) {
  string t = *a;
  *a = *b;
  *b = t;
}

// Update score, trigger popup message & brief map border flash.
void changeScore(int delta, string label, int kind) {
  updateScore(&score, delta);
  showPopup(playerRow, playerCol, label, kind);
  flashTicks = 10;
  flashKind = (delta >= 0) ? 1 : 2;
}

// ============================================================
//  6. LEADERBOARD FILE I/O (highscores.txt)
// ============================================================

// Sort hsName[] and hsScore[] from highest score to lowest.
void sortHighScores() {
  for (int i = 0; i < hsCount - 1; i++) {
    for (int j = i + 1; j < hsCount; j++) {
      if (hsScore[j] > hsScore[i]) {
        swapInt(&hsScore[i], &hsScore[j]);
        swapString(&hsName[i], &hsName[j]);
      }
    }
  }
}

// Load saved scores from highscores.txt into hsName[] & hsScore[].
void loadHighScores() {
  hsCount = 0;
  ifstream file(HIGHSCORE_FILE.c_str());
  if (!file.is_open()) {
    return; // File does not exist yet on first run
  }

  string name;
  int value;
  while (file >> name >> value) {
    if (hsCount < MAX_HIGH_SCORES) {
      hsName[hsCount] = name;
      hsScore[hsCount] = value;
      hsCount++;
      sortHighScores();
    } else if (value > hsScore[MAX_HIGH_SCORES - 1]) {
      hsName[MAX_HIGH_SCORES - 1] = name;
      hsScore[MAX_HIGH_SCORES - 1] = value;
      sortHighScores();
    }
  }
  file.close();
}

// Add new score, keep top 5 sorted, and write back to highscores.txt.
void saveHighScore(string rawName, int finalScore) {
  loadHighScores();
  string name = cleanName(rawName);

  if (hsCount < MAX_HIGH_SCORES) {
    hsName[hsCount] = name;
    hsScore[hsCount] = finalScore;
    hsCount++;
    sortHighScores();
  } else if (finalScore > hsScore[MAX_HIGH_SCORES - 1]) {
    hsName[MAX_HIGH_SCORES - 1] = name;
    hsScore[MAX_HIGH_SCORES - 1] = finalScore;
    sortHighScores();
  }

  ofstream file(HIGHSCORE_FILE.c_str());
  if (!file.is_open()) {
    return;
  }
  for (int i = 0; i < hsCount; i++) {
    file << hsName[i] << " " << hsScore[i] << "\n";
  }
  file.close();
}

// ============================================================
//  7. CITY MAP & GAME SETUP
// ============================================================

// Fill a rectangular building block inside board[20][20].
void placeBlock(int startR, int startC, int height, int width) {
  for (int r = startR; r < startR + height; r++) {
    for (int c = startC; c < startC + width; c++) {
      if (isInsideBoard(r, c)) {
        board[r][c] = CELL_BUILDING;
      }
    }
  }
}

// Build a clean 20x20 city layout with wide, connected avenues.
// Rows 0, 3, 7, 10, 14, 15, 18, 19 and Cols 0, 4, 5, 9, 10, 14, 15, 19 are
// open.
void initializeBoard() {
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      board[r][c] = CELL_EMPTY;
    }
  }

  // City building blocks (total: 117 cells).
  placeBlock(1, 2, 2, 2);
  placeBlock(1, 6, 2, 3);
  placeBlock(1, 11, 2, 3);
  placeBlock(1, 16, 2, 2);

  placeBlock(4, 1, 3, 3);
  placeBlock(4, 6, 2, 3);
  placeBlock(4, 11, 3, 2);
  placeBlock(4, 16, 2, 3);

  placeBlock(8, 2, 2, 2);
  placeBlock(8, 6, 2, 3);
  placeBlock(8, 11, 2, 3);
  placeBlock(8, 16, 2, 2);

  placeBlock(11, 1, 3, 3);
  placeBlock(11, 6, 3, 2);
  placeBlock(11, 11, 2, 3);
  placeBlock(11, 16, 3, 3);

  placeBlock(16, 2, 2, 2);
  placeBlock(16, 6, 2, 3);
  placeBlock(16, 11, 2, 3);
  placeBlock(16, 16, 2, 2);

  // Decorative park trees (8 cells) — placed on wide lanes so nothing is
  // blocked.
  int treeR[8] = {0, 0, 3, 7, 10, 14, 15, 18};
  int treeC[8] = {4, 14, 9, 4, 14, 9, 4, 14};
  for (int i = 0; i < 8; i++) {
    board[treeR[i]][treeC[i]] = CELL_TREE;
  }

  // Roadblock hazard crates (8 cells) — all far from start cell (0, 0).
  int boxR[8] = {2, 5, 6, 9, 12, 13, 16, 19};
  int boxC[8] = {5, 10, 15, 5, 10, 15, 9, 10};
  for (int i = 0; i < 8; i++) {
    board[boxR[i]][boxC[i]] = CELL_BOX;
  }
}

// Count true values in a bool array using pointer traversal.
int countActive(bool *arr, int size) {
  int total = 0;
  for (int i = 0; i < size; i++) {
    if (*(arr + i))
      total++;
  }
  return total;
}
int countPassengers() { return countActive(passActive, MAX_PASSENGERS); }
int countAiCars() { return countActive(aiActive, MAX_AI_CARS); }

// Return index of AI car at (r, c), or -1 if no AI car is there.
int findAiCarAt(int r, int c) {
  for (int i = 0; i < MAX_AI_CARS; i++) {
    if (aiActive[i] && aiRow[i] == r && aiCol[i] == c) {
      return i;
    }
  }
  return -1;
}

// Place one waiting passenger on a free road cell.
void spawnPassenger(int slot) {
  for (int attempt = 0; attempt < 200; attempt++) {
    int r = randomInt(0, BOARD_ROWS - 1);
    int c = randomInt(0, BOARD_COLS - 1);
    int distFromStart = abs(r - 0) + abs(c - 0);

    if (board[r][c] == CELL_EMPTY && distFromStart > 2 &&
        !(r == playerRow && c == playerCol) && findAiCarAt(r, c) == -1) {
      board[r][c] = CELL_PASSENGER;
      passRow[slot] = r;
      passCol[slot] = c;
      passActive[slot] = true;
      return;
    }
  }
}

// Make sure all 4 passenger slots are filled.
void spawnAllPassengers() {
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    if (!passActive[i]) {
      spawnPassenger(i);
    }
  }
}

// Spawn a Green Flag destination at least 6 cells away from the player.
void spawnDropoffFlag() {
  if (isInsideBoard(dropoffRow, dropoffCol) &&
      board[dropoffRow][dropoffCol] == CELL_DROPOFF) {
    board[dropoffRow][dropoffCol] = CELL_EMPTY;
  }

  for (int attempt = 0; attempt < 250; attempt++) {
    int r = randomInt(0, BOARD_ROWS - 1);
    int c = randomInt(0, BOARD_COLS - 1);
    int dist = abs(r - playerRow) + abs(c - playerCol);

    if (board[r][c] == CELL_EMPTY && dist >= MIN_DROPOFF_DIST &&
        findAiCarAt(r, c) == -1) {
      board[r][c] = CELL_DROPOFF;
      dropoffRow = r;
      dropoffCol = c;
      return;
    }
  }

  // Simple fallback: pick the farthest empty road cell.
  int bestDist = -1;
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      if (board[r][c] == CELL_EMPTY) {
        int dist = abs(r - playerRow) + abs(c - playerCol);
        if (dist > bestDist) {
          bestDist = dist;
          dropoffRow = r;
          dropoffCol = c;
        }
      }
    }
  }
  board[dropoffRow][dropoffCol] = CELL_DROPOFF;
}

// Spawn one AI traffic car in an empty slot away from the player.
void spawnAiCar() {
  int slot = -1;
  for (int i = 0; i < MAX_AI_CARS; i++) {
    if (!aiActive[i]) {
      slot = i;
      break;
    }
  }
  if (slot == -1) {
    return;
  }

  // Bright colors that look crisp against dark night roads.
  int carPalette[10] = {CYAN,          SKY_BLUE,   MEDIUM_PURPLE, HOT_PINK,
                        LIME_GREEN,    SILVER,     TURQUOISE,     ORCHID,
                        DEEP_SKY_BLUE, LIGHT_CORAL};

  for (int attempt = 0; attempt < 200; attempt++) {
    int r = randomInt(0, BOARD_ROWS - 1);
    int c = randomInt(0, BOARD_COLS - 1);
    int distFromPlayer = abs(r - playerRow) + abs(c - playerCol);

    if (board[r][c] == CELL_EMPTY && distFromPlayer >= 4 &&
        findAiCarAt(r, c) == -1) {
      aiRow[slot] = r;
      aiCol[slot] = c;
      aiDir[slot] = randomInt(0, 3);
      aiColor[slot] = carPalette[slot % 10];
      aiOvertakeCooldown[slot] = 0;
      aiActive[slot] = true;
      return;
    }
  }
}

// Reset everything and start a fresh 3-minute game shift.
void startGame() {
  initializeBoard();

  playerRow = 0;
  playerCol = 0;
  playerDir = DIR_RIGHT;
  score = 0;
  hasPassenger = false;
  deliveredCount = 0;
  moveCount = 0;
  dropoffRow = -1;
  dropoffCol = -1;
  timeRemaining = GAME_TIME_LIMIT;
  msCounter = 0;
  collisionCooldown = 0;
  redMoveCooldown = 0;
  flashTicks = 0;
  popupTicks = 0;
  aiTickCounter = 0;
  scoreSaved = false;
  statusText = "Driving";
  gameState = STATE_PLAYING;

  for (int i = 0; i < MAX_PASSENGERS; i++) {
    passActive[i] = false;
  }
  for (int i = 0; i < MAX_AI_CARS; i++) {
    aiActive[i] = false;
    aiOvertakeCooldown[i] = 0;
  }

  spawnAllPassengers();
  for (int i = 0; i < INITIAL_AI_CARS; i++) {
    spawnAiCar();
  }
}

// ============================================================
//  8. MOVEMENT, COLLISIONS, AI TRAFFIC & TIMER
// ============================================================

// Check if an AI car can move onto cell (r, c).
bool isOpenForAi(int r, int c, int myIndex) {
  if (!isInsideBoard(r, c)) {
    return false;
  }
  if (board[r][c] != CELL_EMPTY && board[r][c] != CELL_DROPOFF) {
    return false;
  }
  if (r == playerRow && c == playerCol) {
    return false;
  }
  int other = findAiCarAt(r, c);
  if (other != -1 && other != myIndex) {
    return false;
  }
  return true;
}

// Move all active AI cars along open streets.
void updateAiCars() {
  // Count down overtake cooldowns every tick.
  for (int i = 0; i < MAX_AI_CARS; i++) {
    if (aiActive[i] && aiOvertakeCooldown[i] > 0) {
      aiOvertakeCooldown[i]--;
    }
  }

  aiTickCounter++;
  int speedInterval = AI_MOVE_INTERVAL - (deliveredCount / 2);
  if (speedInterval < 2) speedInterval = 2;
  if (aiTickCounter < speedInterval) {
    return;
  }
  aiTickCounter = 0;

  // Direction offsets for UP, DOWN, LEFT, RIGHT.
  int dr[4] = {-1, 1, 0, 0};
  int dc[4] = {0, 0, -1, 1};
  int opposite[4] = {DIR_DOWN, DIR_UP, DIR_RIGHT, DIR_LEFT};

  for (int i = 0; i < MAX_AI_CARS; i++) {
    if (!aiActive[i]) {
      continue;
    }

    int curD = aiDir[i];
    int nextR = aiRow[i] + dr[curD];
    int nextC = aiCol[i] + dc[curD];

    // Usually keep going straight if the road ahead is clear.
    if (isOpenForAi(nextR, nextC, i) && randomInt(1, 10) <= 8) {
      aiRow[i] = nextR;
      aiCol[i] = nextC;
      continue;
    }

    // Otherwise try a side turn, straight, or U-turn.
    int chosenDir = -1;
    for (int d = 0; d < 4; d++) {
      if (d != curD && d != opposite[curD] &&
          isOpenForAi(aiRow[i] + dr[d], aiCol[i] + dc[d], i)) {
        chosenDir = d;
        break;
      }
    }
    if (chosenDir == -1 && isOpenForAi(nextR, nextC, i)) {
      chosenDir = curD;
    }
    if (chosenDir == -1 && isOpenForAi(aiRow[i] + dr[opposite[curD]],
                                       aiCol[i] + dc[opposite[curD]], i)) {
      chosenDir = opposite[curD];
    }

    if (chosenDir != -1) {
      aiDir[i] = chosenDir;
      aiRow[i] += dr[chosenDir];
      aiCol[i] += dc[chosenDir];
    }
  }
}

// Move the player taxi one cell and handle collisions & overtake bonus.
void movePlayer(int dir) {
  if (gameState != STATE_PLAYING) {
    return;
  }
  if (taxiType == TAXI_RED && redMoveCooldown > 0) return;

  playerDir = dir;
  int nextR = playerRow;
  int nextC = playerCol;

  if (dir == DIR_UP) {
    nextR--;
  } else if (dir == DIR_DOWN) {
    nextR++;
  } else if (dir == DIR_LEFT) {
    nextC--;
  } else if (dir == DIR_RIGHT) {
    nextC++;
  }

  // 1. Check board border wall.
  if (!isInsideBoard(nextR, nextC)) {
    statusText = "Wall!";
    return;
  }

  // 2. Check AI traffic car crash.
  if (findAiCarAt(nextR, nextC) != -1) {
    if (collisionCooldown == 0) {
      int penalty =
          (taxiType == TAXI_RED) ? RED_CAR_PENALTY : YELLOW_CAR_PENALTY;
      changeScore(-penalty, "-" + Num2Str(penalty) + " pts", 2);
      collisionCooldown = COLLISION_COOLDOWN;
      statusText = "Car Crash! -" + Num2Str(penalty);
    }
    return;
  }

  int target = board[nextR][nextC];

  // 3. Check hitting a waiting passenger.
  if (target == CELL_PASSENGER) {
    if (collisionCooldown == 0) {
      changeScore(-PERSON_PENALTY, "-" + Num2Str(PERSON_PENALTY) + " pts", 2);
      collisionCooldown = COLLISION_COOLDOWN;
      statusText = "Hit Person! -" + Num2Str(PERSON_PENALTY);
    }
    return;
  }

  // 4. Check hitting a building, tree, or crate.
  if (target == CELL_BUILDING || target == CELL_TREE || target == CELL_BOX) {
    if (collisionCooldown == 0) {
      int penalty =
          (taxiType == TAXI_RED) ? RED_OBS_PENALTY : YELLOW_OBS_PENALTY;
      changeScore(-penalty, "-" + Num2Str(penalty) + " pts", 2);
      collisionCooldown = COLLISION_COOLDOWN;
      statusText = "Obstacle! -" + Num2Str(penalty);
    }
    return;
  }

  // 5. Move onto the empty road or Green Flag!
  playerRow = nextR;
  playerCol = nextC;
  moveCount++;
  if (taxiType == TAXI_RED) redMoveCooldown = 3;
  statusText = "Driving";

  // 6. Check overtake bonus (+1) if passing right next to an AI car.
  for (int i = 0; i < MAX_AI_CARS; i++) {
    if (aiActive[i] && aiOvertakeCooldown[i] == 0) {
      int dist = abs(playerRow - aiRow[i]) + abs(playerCol - aiCol[i]);
      if (dist == 1) {
        changeScore(OVERTAKE_BONUS, "+1 Overtake!", 1);
        aiOvertakeCooldown[i] = OVERTAKE_COOLDOWN;
        statusText = "Overtake! +1";
      }
    }
  }
}

// Handle SPACE key: pick up adjacent passenger or drop off at Green Flag.
void handleSpaceAction() {
  if (gameState != STATE_PLAYING) {
    return;
  }

  // Pick up waiting passenger if standing next to them.
  if (!hasPassenger) {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
      if (passActive[i]) {
        int dist = abs(playerRow - passRow[i]) + abs(playerCol - passCol[i]);
        if (dist <= 1) {
          board[passRow[i]][passCol[i]] = CELL_EMPTY;
          passActive[i] = false;
          hasPassenger = true;
          spawnAllPassengers();
          spawnDropoffFlag();
          showPopup(playerRow, playerCol, "PICKUP!", 1);
          statusText = "Go to GREEN flag!";
          return;
        }
      }
    }
    statusText = "No passenger near";
    return;
  }

  // Drop off passenger if at or next to the Green Flag.
  if (dropoffRow != -1) {
    int dist = abs(playerRow - dropoffRow) + abs(playerCol - dropoffCol);
    if (dist <= 1) {
      board[dropoffRow][dropoffCol] = CELL_EMPTY;
      dropoffRow = -1;
      dropoffCol = -1;
      hasPassenger = false;
      deliveredCount++;
      changeScore(DROP_REWARD, "+" + Num2Str(DROP_REWARD) + " DROP!", 0);
      statusText = "Dropped! +" + Num2Str(DROP_REWARD);
      spawnAllPassengers();

      // Add +1 AI traffic car after every 2 deliveries.
      if (deliveredCount % 2 == 0 && countAiCars() < MAX_AI_CARS) {
        spawnAiCar();
      }
      return;
    }
  }

  statusText = "Go to GREEN flag!";
}

// Update the 3-minute countdown timer every 50 ms tick.
void updateTimer() {
  if (gameState != STATE_PLAYING) {
    return;
  }

  msCounter += TIMER_MS;
  if (msCounter >= 1000) {
    msCounter = 0;
    timeRemaining--;

    if (timeRemaining <= 0) {
      timeRemaining = 0;
      if (!scoreSaved) {
        saveHighScore(playerName, score);
        scoreSaved = true;
      }
      if (score >= WIN_SCORE) {
        gameState = STATE_WIN;
      } else {
        gameState = STATE_LOSE;
      }
    }
  }
}

// ============================================================
//  9. SIMPLE DRAWING FUNCTIONS (BEGINNER-FRIENDLY UI)
//  Only graphics are simplified here. Game rules stay unchanged.
// ============================================================

// Draw a few simple buildings behind the menu screens.
void drawNightSkyline() {
  DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, COL_BG);
  for (int i = 0; i < 10; i++) {
    int x = i * 105;
    int height = 80 + (i % 4) * 25;
    DrawRectangle(x, 0, 95, height, COL_PANEL);
  }
}

// Draw one simple building cell.
void drawBuilding(int px, int py) {
  DrawSquare(px + 3, py + 3, CELL_SIZE - 6, COL_BLDG);
  drawOutline(px + 3, py + 3, CELL_SIZE - 6, CELL_SIZE - 6, 1, COL_GRID);
}

// Draw one simple tree: green top and brown trunk.
void drawTree(int px, int py) {
  DrawRectangle(px + 15, py + 4, 6, 10, COL_ORANGE);
  DrawCircle((float)(px + 18), (float)(py + 21), 11.0f, COL_GREEN);
}

// Draw one simple orange roadblock.
void drawBox(int px, int py) {
  DrawSquare(px + 4, py + 4, CELL_SIZE - 8, COL_ORANGE);
  drawOutline(px + 4, py + 4, CELL_SIZE - 8, CELL_SIZE - 8, 2, COL_BG);
}

// Draw a simple human passenger.
void drawPassenger(int px, int py) {

  // 1. Head
  DrawCircle((float)(px + 18), (float)(py + 27), 3.5f, COL_BG);

  // 2. Body
  DrawRectangle(px + 15, py + 15, 6, 10, COL_BG);

  // 3. Arms
  DrawLine(px + 15, py + 22, px + 10, py + 18, 2, COL_BG);

  DrawLine(px + 21, py + 22, px + 26, py + 18, 2, COL_BG);

  // 4. Legs
  DrawLine(px + 17, py + 15, px + 13, py + 8, 2, COL_BG);

  DrawLine(px + 19, py + 15, px + 23, py + 8, 2, COL_BG);
}

// Draw the green destination as a simple green square with a D label.
void drawDropoffFlag(int px, int py) {
  DrawSquare(px + 3, py + 3, CELL_SIZE - 6, COL_GREEN);
  drawOutline(px + 3, py + 3, CELL_SIZE - 6, CELL_SIZE - 6, 1, COL_BG);
  drawSmallText(px + 13, py + 13, "D", COL_BG);
}

// Draw a car with a few simple shapes. Direction is shown by a white mark.
void drawVehicleShape(int x, int y, int dir, float bodyColor[], bool isPlayer) {
  DrawRectangle(x + 5, y + 4, CELL_SIZE - 10, CELL_SIZE - 8, bodyColor);
  drawOutline(x + 5, y + 4, CELL_SIZE - 10, CELL_SIZE - 8, 1, COL_BG);
  DrawRectangle(x + 10, y + 12, CELL_SIZE - 20, CELL_SIZE - 18, COL_PANEL);

  if (dir == DIR_UP) {
    DrawRectangle(x + 14, y + 27, 8, 3, COL_WHITE);
  } else if (dir == DIR_DOWN) {
    DrawRectangle(x + 14, y + 6, 8, 3, COL_WHITE);
  } else if (dir == DIR_LEFT) {
    DrawRectangle(x + 6, y + 14, 3, 8, COL_WHITE);
  } else {
    DrawRectangle(x + 27, y + 14, 3, 8, COL_WHITE);
  }

  if (isPlayer) {
    DrawCircle((float)(x + CELL_SIZE / 2), (float)(y + CELL_SIZE / 2), 3.5f,
               hasPassenger ? COL_GREEN : COL_WHITE);
  }
}

// Draw the 20x20 board using one road color and simple grid lines.
void drawBoard() {
  int boardW = BOARD_COLS * CELL_SIZE;
  int boardH = BOARD_ROWS * CELL_SIZE;

  DrawRectangle(BOARD_START_X, BOARD_START_Y, boardW, boardH, COL_ROAD_A);

  // Draw simple horizontal and vertical grid lines.
  for (int r = 0; r <= BOARD_ROWS; r++) {
    int y = BOARD_START_Y + r * CELL_SIZE;
    DrawLine(BOARD_START_X, y, BOARD_START_X + boardW, y, 1, COL_GRID);
  }
  for (int c = 0; c <= BOARD_COLS; c++) {
    int x = BOARD_START_X + c * CELL_SIZE;
    DrawLine(x, BOARD_START_Y, x, BOARD_START_Y + boardH, 1, COL_GRID);
  }

  // Draw each object according to the value stored in the board array.
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      int px = colToPixelX(c);
      int py = rowToPixelY(r);

      if (board[r][c] == CELL_BUILDING) {
        drawBuilding(px, py);
      } else if (board[r][c] == CELL_TREE) {
        drawTree(px, py);
      } else if (board[r][c] == CELL_BOX) {
        drawBox(px, py);
      } else if (board[r][c] == CELL_PASSENGER) {
        drawPassenger(px, py);
      } else if (board[r][c] == CELL_DROPOFF) {
        drawDropoffFlag(px, py);
      }
    }
  }

  // Simple border around the board.
  if (flashTicks > 0) {
    drawOutline(BOARD_START_X - 2, BOARD_START_Y - 2, boardW + 4, boardH + 4, 3,
                (flashKind == 1) ? COL_GREEN : COL_RED);
  } else {
    drawOutline(BOARD_START_X - 2, BOARD_START_Y - 2, boardW + 4, boardH + 4, 2,
                COL_GRID);
  }
}

// Simple information panel shown during gameplay.
void drawHUD() {
  // Header above the board.
  DrawRectangle(30, 765, 720, 55, COL_PANEL);
  DrawString(45, 785, "RUSH HOUR TAXI", COL_GOLD);
  drawMediumText(330, 785, "TIME: " + formatTime(timeRemaining),
                 (timeRemaining <= 30) ? COL_RED : COL_GREEN);
  drawMediumText(520, 785, "SCORE: " + Num2Str(score), COL_WHITE);

  // Right-side information panel.
  DrawRectangle(HUD_X, HUD_Y, HUD_W, HUD_H, COL_PANEL);
  drawOutline(HUD_X, HUD_Y, HUD_W, HUD_H, 1, COL_GRID);
  drawMediumText(HUD_X + 18, 780, "GAME INFO", COL_GOLD);

  drawSmallText(HUD_X + 14, 735, "Driver: " + playerName, COL_WHITE);
  drawSmallText(HUD_X + 14, 705,
                (taxiType == TAXI_RED) ? "Taxi: RED" : "Taxi: YELLOW",
                (taxiType == TAXI_RED) ? COL_RED : COL_GOLD);
  drawSmallText(HUD_X + 14, 665,
                "Score: " + Num2Str(score) + " / " + Num2Str(WIN_SCORE),
                COL_WHITE);
  drawSmallText(HUD_X + 14, 635, "Time: " + formatTime(timeRemaining),
                COL_GREEN);
  drawSmallText(HUD_X + 14, 595, "Delivered: " + Num2Str(deliveredCount),
                COL_WHITE);
  drawSmallText(HUD_X + 14, 565, "Moves: " + Num2Str(moveCount), COL_WHITE);
  drawSmallText(HUD_X + 14, 525,
                hasPassenger ? "Passenger: YES" : "Passenger: NO",
                hasPassenger ? COL_GREEN : COL_CYAN);
  drawSmallText(HUD_X + 14, 485, "Status:", COL_GOLD);
  drawSmallText(HUD_X + 14, 465, statusText, COL_WHITE);

  drawSmallText(HUD_X + 14, 405, "CONTROLS", COL_GOLD);
  drawSmallText(HUD_X + 14, 375, "WASD / Arrows: Move", COL_WHITE);
  drawSmallText(HUD_X + 14, 345, "SPACE: Pick / Drop", COL_WHITE);
  drawSmallText(HUD_X + 14, 315, "P: Pause / Resume", COL_WHITE);
  drawSmallText(HUD_X + 14, 285, "R: Restart", COL_WHITE);
  drawSmallText(HUD_X + 14, 255, "M: Main Menu", COL_WHITE);
  drawSmallText(HUD_X + 14, 205, "GOAL", COL_GOLD);
  drawSmallText(HUD_X + 14, 175, "Reach 100 points", COL_GREEN);
  drawSmallText(HUD_X + 14, 145, "before the timer ends", COL_WHITE);

  // Simple pause message over the board.
  if (gameState == STATE_PAUSED) {
    DrawRectangle(230, 300, 330, 180, COL_PANEL);
    drawOutline(230, 300, 330, 180, 2, COL_GOLD);
    DrawString(350, 430, "PAUSED", COL_GOLD);
    drawMediumText(275, 385, "P - Resume", COL_WHITE);
    drawMediumText(275, 350, "R - Restart", COL_WHITE);
    drawMediumText(275, 315, "M - Main Menu", COL_WHITE);
  }
}

// Simple main menu. Button positions match MouseClicked().
void drawMenu() {
  drawNightSkyline();

  DrawRectangle(130, 95, 760, 655, COL_PANEL);
  drawOutline(130, 95, 760, 655, 2, COL_GRID);
  DrawString(390, 690, "RUSH HOUR TAXI", COL_GOLD);
  drawMediumText(300, 650, "Pick up passengers and reach 100 points",
                 COL_WHITE);

  drawMediumText(180, 594, "PLAYER NAME (type on keyboard):", COL_WHITE);
  DrawRectangle(180, 530, 660, 50, COL_CARD);
  drawOutline(180, 530, 660, 50, 1, COL_GRID);
  DrawString(200, 548, playerName, COL_WHITE);

  drawMediumText(180, 475, "CHOOSE YOUR TAXI (F3: Random)", COL_WHITE);
  DrawRectangle(YELLOW_BTN_X, TAXI_BTN_Y, TAXI_BTN_W, TAXI_BTN_H,
                (taxiType == TAXI_YELLOW) ? COL_GOLD : COL_CARD);
  DrawString(YELLOW_BTN_X + 85, TAXI_BTN_Y + 70, "YELLOW TAXI",
             (taxiType == TAXI_YELLOW) ? COL_BG : COL_GOLD);
  drawSmallText(YELLOW_BTN_X + 75, TAXI_BTN_Y + 40, "-4 obstacle, -2 car", COL_WHITE);

  DrawRectangle(RED_BTN_X, TAXI_BTN_Y, TAXI_BTN_W, TAXI_BTN_H,
                (taxiType == TAXI_RED) ? COL_RED : COL_CARD);
  DrawString(RED_BTN_X + 100, TAXI_BTN_Y + 70, "RED TAXI",
             (taxiType == TAXI_RED) ? COL_BG : COL_RED);
  drawSmallText(RED_BTN_X + 75, TAXI_BTN_Y + 40, "-2 obstacle, -3 car",
                COL_WHITE);

  DrawRectangle(START_BTN_X, START_BTN_Y, START_BTN_W, START_BTN_H, COL_GREEN);
  DrawString(START_BTN_X + 235, START_BTN_Y + 20, "START GAME (ENTER)", COL_BG);

  DrawRectangle(SCORES_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, COL_CARD);
  drawMediumText(SCORES_BTN_X + 22, SUB_BTN_Y + 18, "Scores (F1)", COL_WHITE);
  DrawRectangle(RULES_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, COL_CARD);
  drawMediumText(RULES_BTN_X + 48, SUB_BTN_Y + 18, "Rules (F2)", COL_WHITE);
  DrawRectangle(EXIT_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, COL_CARD);
  drawMediumText(EXIT_BTN_X + 55, SUB_BTN_Y + 18, "Exit (ESC)", COL_WHITE);
}

// Simple leaderboard list.
void drawLeaderboard() {
  drawNightSkyline();
  DrawRectangle(160, 130, 700, 585, COL_PANEL);
  drawOutline(160, 130, 700, 585, 1, COL_GRID);
  DrawString(390, 680, "LEADERBOARD", COL_GOLD);

  if (hsCount == 0) {
    drawMediumText(300, 420, "No saved scores yet.", COL_WHITE);
  } else {
    drawMediumText(240, 610, "RANK", COL_GOLD);
    drawMediumText(390, 610, "PLAYER", COL_GOLD);
    drawMediumText(680, 610, "SCORE", COL_GOLD);
    for (int i = 0; i < hsCount; i++) {
      int rowY = 550 - i * 65;
      drawMediumText(250, rowY, Num2Str(i + 1), COL_WHITE);
      drawMediumText(390, rowY, hsName[i], COL_WHITE);
      drawMediumText(680, rowY, Num2Str(hsScore[i]), COL_GREEN);
    }
  }

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_CARD);
  drawMediumText(BACK_BTN_X + 55, BACK_BTN_Y + 18, "BACK TO MENU (M)",
                 COL_WHITE);
}

// Simple instructions screen.
void drawInstructions() {
  drawNightSkyline();
  DrawRectangle(90, 125, 840, 600, COL_PANEL);
  drawOutline(90, 125, 840, 600, 1, COL_GRID);
  DrawString(360, 680, "HOW TO PLAY", COL_GOLD);

  drawMediumText(150, 610, "1. Use W, A, S, D or Arrow Keys to drive.",
                 COL_WHITE);
  drawMediumText(150, 560, "2. Move next to a passenger and press SPACE.",
                 COL_WHITE);
  drawMediumText(150, 510, "3. Find the GREEN destination and press SPACE.",
                 COL_WHITE);
  drawMediumText(150, 460, "4. Deliver passengers to earn points.", COL_WHITE);
  drawMediumText(150, 410, "5. Avoid buildings, trees, boxes and other cars.",
                 COL_WHITE);
  drawMediumText(150, 360, "P = Pause    R = Restart    M = Main Menu",
                 COL_CYAN);
  drawMediumText(150, 300, "Reach 100 points before 3 minutes end.", COL_GREEN);

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_CARD);
  drawMediumText(BACK_BTN_X + 55, BACK_BTN_Y + 18, "BACK TO MENU (M)",
                 COL_WHITE);
}

// Simple win / lose screen.
void drawGameOver() {
  drawNightSkyline();
  DrawRectangle(160, 160, 700, 545, COL_PANEL);
  drawOutline(160, 160, 700, 545, 2,
              (gameState == STATE_WIN) ? COL_GREEN : COL_RED);

  if (gameState == STATE_WIN) {
    DrawString(390, 630, "YOU WON!", COL_GREEN);
  } else {
    DrawString(390, 630, "TIME UP - YOU LOST", COL_RED);
  }

  drawMediumText(300, 550, "Player: " + playerName, COL_WHITE);
  drawMediumText(300, 500, "Final score: " + Num2Str(score), COL_WHITE);
  drawMediumText(300, 450, "Deliveries: " + Num2Str(deliveredCount), COL_WHITE);
  drawMediumText(300, 400, "Score saved in highscores.txt", COL_MUTED);

  DrawRectangle(RESTART_BTN_X, END_BTN_Y, END_BTN_W, END_BTN_H, COL_GREEN);
  drawMediumText(RESTART_BTN_X + 70, END_BTN_Y + 18, "RESTART (R)", COL_BG);
  DrawRectangle(HOME_BTN_X, END_BTN_Y, END_BTN_W, END_BTN_H, COL_CARD);
  drawMediumText(HOME_BTN_X + 65, END_BTN_Y + 18, "HOME MENU (M)", COL_WHITE);
}

// ============================================================
//  11. FREEGLUT CALLBACKS
// ============================================================

// Set 2D coordinate system: (0,0) bottom-left to (width, height) top-right.
// z range [-2, 2] keeps DrawString() text fully visible.
void SetCanvasSize(int width, int height) {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, width, 0, height, -2, 2);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

// Main display callback: draws whichever screen is currently active.
void GameDisplay() {
  glClearColor(COL_BG[0], COL_BG[1], COL_BG[2], 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  if (gameState == STATE_MENU) {
    drawMenu();
  } else if (gameState == STATE_LEADERBOARD) {
    drawLeaderboard();
  } else if (gameState == STATE_INSTRUCTIONS) {
    drawInstructions();
  } else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
    drawBoard();

    // Draw AI traffic cars.
    for (int i = 0; i < MAX_AI_CARS; i++) {
      if (aiActive[i]) {
        drawVehicleShape(colToPixelX(aiCol[i]), rowToPixelY(aiRow[i]), aiDir[i],
                         colors[aiColor[i]], false);
      }
    }

    // Draw player taxi on top.
    drawVehicleShape(colToPixelX(playerCol), rowToPixelY(playerRow), playerDir,
                     (taxiType == TAXI_RED) ? COL_RED : COL_GOLD, true);

    // Draw floating score / pickup popup if active.
    if (popupTicks > 0) {
      drawSmallText(popupX + 1, popupY - 1, popupText, COL_BG);
      if (popupKind == 1) {
        drawSmallText(popupX, popupY, popupText, COL_CYAN);
      } else if (popupKind == 2) {
        drawSmallText(popupX, popupY, popupText, COL_RED);
      } else {
        drawSmallText(popupX, popupY, popupText, COL_GREEN);
      }
    }

    drawHUD();
  } else {
    drawGameOver();
  }

  glutSwapBuffers();
}

// Arrow keys and F1/F2 special keys.
void NonPrintableKeys(int key, int x, int y) {
  if (gameState == STATE_MENU) {
    if (key == GLUT_KEY_LEFT) {
      taxiType = TAXI_YELLOW;
    } else if (key == GLUT_KEY_RIGHT) {
      taxiType = TAXI_RED;
    } else if (key == GLUT_KEY_F1) {
      loadHighScores();
      gameState = STATE_LEADERBOARD;
    } else if (key == GLUT_KEY_F2) {
      gameState = STATE_INSTRUCTIONS;
    } else if (key == GLUT_KEY_F3) {
      taxiType = randomInt(0, 1);
    }
  } else if (gameState == STATE_PLAYING) {
    if (key == GLUT_KEY_UP)
      movePlayer(DIR_UP);
    else if (key == GLUT_KEY_DOWN)
      movePlayer(DIR_DOWN);
    else if (key == GLUT_KEY_LEFT)
      movePlayer(DIR_LEFT);
    else if (key == GLUT_KEY_RIGHT)
      movePlayer(DIR_RIGHT);
  }
  glutPostRedisplay();
}

// Regular keyboard keys (typing name, WASD, SPACE, P, R, M, ESC).
void PrintableKeys(unsigned char key, int x, int y) {
  if (gameState == STATE_MENU) {
    if (key == 13 || key == '\n') {
      playerName = cleanName(playerName);
      startGame();
    } else if (key == KEY_ESC) {
      exit(0);
    } else if (key == '\t') {
      taxiType = (taxiType == TAXI_YELLOW) ? TAXI_RED : TAXI_YELLOW;
    } else if (key == 8 || key == 127) { // Backspace
      nameEdited = true;
      if (!playerName.empty()) {
        playerName.pop_back();
      }
    } else {
      bool isLetter = (key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z');
      bool isDigit = (key >= '0' && key <= '9');
      if (isLetter || isDigit || key == '_' || key == ' ') {
        if (!nameEdited) {
          playerName = "";
          nameEdited = true;
        }
        if ((int)playerName.size() < 12) {
          playerName += (char)key;
        }
      }
    }
  } else if (gameState == STATE_LEADERBOARD ||
             gameState == STATE_INSTRUCTIONS) {
    if (key == KEY_ESC || key == 'm' || key == 'M' || key == 'b' ||
        key == 'B') {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_PLAYING || gameState == STATE_PAUSED) {
    if (key == 'p' || key == 'P') {
      gameState = (gameState == STATE_PLAYING) ? STATE_PAUSED : STATE_PLAYING;
    } else if (key == 'r' || key == 'R') {
      startGame();
    } else if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    } else if (gameState == STATE_PLAYING) {
      if (key == 'w' || key == 'W')
        movePlayer(DIR_UP);
      else if (key == 's' || key == 'S')
        movePlayer(DIR_DOWN);
      else if (key == 'a' || key == 'A')
        movePlayer(DIR_LEFT);
      else if (key == 'd' || key == 'D')
        movePlayer(DIR_RIGHT);
      else if (key == ' ')
        handleSpaceAction();
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    if (key == 'r' || key == 'R') {
      startGame();
    } else if (key == 'l' || key == 'L') {
      loadHighScores();
      gameState = STATE_LEADERBOARD;
    } else if (key == 'm' || key == 'M' || key == KEY_ESC) {
      gameState = STATE_MENU;
    }
  }
  glutPostRedisplay();
}

// Called automatically every 50 ms.
void Timer(int unused) {
  animTick++;
  updateTimer();

  if (gameState == STATE_PLAYING) {
    if (collisionCooldown > 0)
      collisionCooldown--;
    if (redMoveCooldown > 0)
      redMoveCooldown--;
    if (flashTicks > 0)
      flashTicks--;
    if (popupTicks > 0) {
      popupTicks--;
      popupY += 1; // Float upward gently
    }
    updateAiCars();
  }

  glutTimerFunc(TIMER_MS, Timer, 0);
  glutPostRedisplay();
}

// Handle left mouse clicks on menu and screen buttons.
void MouseClicked(int button, int state, int x, int y) {
  if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
    return;
  }

  // Flip Y because mouse y=0 is at top, while OpenGL y=0 is at bottom.
  int glX = x;
  int glY = WINDOW_HEIGHT - y;

  if (gameState == STATE_MENU) {
    if (glX >= YELLOW_BTN_X && glX <= YELLOW_BTN_X + TAXI_BTN_W &&
        glY >= TAXI_BTN_Y && glY <= TAXI_BTN_Y + TAXI_BTN_H) {
      taxiType = TAXI_YELLOW;
    } else if (glX >= RED_BTN_X && glX <= RED_BTN_X + TAXI_BTN_W &&
               glY >= TAXI_BTN_Y && glY <= TAXI_BTN_Y + TAXI_BTN_H) {
      taxiType = TAXI_RED;
    } else if (glX >= START_BTN_X && glX <= START_BTN_X + START_BTN_W &&
               glY >= START_BTN_Y && glY <= START_BTN_Y + START_BTN_H) {
      playerName = cleanName(playerName);
      startGame();
    } else if (glX >= SCORES_BTN_X && glX <= SCORES_BTN_X + SUB_BTN_W &&
               glY >= SUB_BTN_Y && glY <= SUB_BTN_Y + SUB_BTN_H) {
      loadHighScores();
      gameState = STATE_LEADERBOARD;
    } else if (glX >= RULES_BTN_X && glX <= RULES_BTN_X + SUB_BTN_W &&
               glY >= SUB_BTN_Y && glY <= SUB_BTN_Y + SUB_BTN_H) {
      gameState = STATE_INSTRUCTIONS;
    } else if (glX >= EXIT_BTN_X && glX <= EXIT_BTN_X + SUB_BTN_W &&
               glY >= SUB_BTN_Y && glY <= SUB_BTN_Y + SUB_BTN_H) {
      exit(0);
    }
  } else if (gameState == STATE_LEADERBOARD ||
             gameState == STATE_INSTRUCTIONS) {
    if (glX >= BACK_BTN_X && glX <= BACK_BTN_X + BACK_BTN_W &&
        glY >= BACK_BTN_Y && glY <= BACK_BTN_Y + BACK_BTN_H) {
      gameState = STATE_MENU;
    }
  } else if (gameState == STATE_WIN || gameState == STATE_LOSE) {
    if (glX >= RESTART_BTN_X && glX <= RESTART_BTN_X + END_BTN_W &&
        glY >= END_BTN_Y && glY <= END_BTN_Y + END_BTN_H) {
      startGame();
    } else if (glX >= HOME_BTN_X && glX <= HOME_BTN_X + END_BTN_W &&
               glY >= END_BTN_Y && glY <= END_BTN_Y + END_BTN_H) {
      gameState = STATE_MENU;
    }
  }
  glutPostRedisplay();
}

// ============================================================
//  12. MAIN FUNCTION (Program starts here)
// ============================================================

int main(int argc, char *argv[]) {
  InitRandomizer();
  allocateMemory();
  atexit(freeMemory);
  initializeBoard();

  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
  glutInitWindowPosition(50, 50);
  glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
  glutCreateWindow("Rush Hour Taxi - Dark Night City");
  SetCanvasSize(WINDOW_WIDTH, WINDOW_HEIGHT);

  glutDisplayFunc(GameDisplay);
  glutSpecialFunc(NonPrintableKeys);
  glutKeyboardFunc(PrintableKeys);
  glutMouseFunc(MouseClicked);
  glutTimerFunc(TIMER_MS, Timer, 0);

  glutMainLoop();
  return 0;
}
