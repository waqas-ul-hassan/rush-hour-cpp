// ============================================================
//  game.cpp  -  Rush Hour Taxi (Easy Beginner C++ Edition)
//  Department of Computing - Programming Fundamentals Project
//
//  HOW TO BUILD AND RUN:
//    make clean
//    make
//    ./game
//
//  SIMPLE CONCEPTS USED (No Pointers, No Structs, No Classes):
//    - Constants & global variables (int, bool, string)
//    - 1D arrays (passengers, AI cars, leaderboard)
//    - 2D array: board[20][20] for the city map
//    - if / else, for / while loops, and simple functions
//    - Basic file I/O (<fstream>) for highscores.txt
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
const int GAME_TIME_LIMIT = 180;      // 3 minutes (in seconds)
const int WIN_SCORE = 100;            // Score needed to win
const int TIMER_MS = 50;              // Timer tick every 50 ms (20 ticks = 1 sec)
const int INITIAL_AI_CARS = 4;        // Cars at the start of the game
const int MAX_AI_CARS = 10;           // Max AI cars on the road
const int AI_MOVE_INTERVAL = 6;       // AI moves every 6 ticks (0.3 sec)
const int OVERTAKE_COOLDOWN = 60;     // 3 sec cooldown before next overtake bonus
const int COLLISION_COOLDOWN = 6;     // Prevents double penalty while holding a key

// Rewards & penalties.
const int DROP_REWARD = 10;           // Drop off passenger at Green Flag
const int OVERTAKE_BONUS = 1;         // Pass right next to an AI car
const int YELLOW_OBS_PENALTY = 4;     // Yellow taxi hits building/tree/box
const int RED_OBS_PENALTY = 2;        // Red taxi hits building/tree/box
const int YELLOW_CAR_PENALTY = 3;     // Yellow taxi hits AI car
const int RED_CAR_PENALTY = 2;        // Red taxi hits AI car
const int PERSON_PENALTY = 5;         // Driving into a waiting passenger

// Passengers & leaderboard settings.
const int MAX_PASSENGERS = 4;
const int MIN_DROPOFF_DIST = 6;       // Green flag spawns at least 6 cells away
const int MAX_HIGH_SCORES = 5;
const string HIGHSCORE_FILE = "highscores.txt";

// ============================================================
//  2. DARK NIGHT CITY COLOR PALETTE (Red, Green, Blue: 0.0..1.0)
// ============================================================

float COL_BG[3] = {0.05f, 0.07f, 0.11f};        // Deep midnight background
float COL_PANEL[3] = {0.09f, 0.12f, 0.18f};     // Dark slate HUD & cards
float COL_CARD[3] = {0.13f, 0.17f, 0.25f};      // Lighter card / button fill
float COL_ROAD_A[3] = {0.14f, 0.16f, 0.21f};    // Charcoal asphalt tile A
float COL_ROAD_B[3] = {0.16f, 0.18f, 0.24f};    // Charcoal asphalt tile B
float COL_GRID[3] = {0.22f, 0.27f, 0.36f};      // Subtle road grid lines
float COL_LANE[3] = {0.38f, 0.46f, 0.58f};      // Dashed avenue stripes
float COL_BLDG[3] = {0.19f, 0.25f, 0.37f};      // Night skyscraper roof
float COL_SHADOW[3] = {0.03f, 0.04f, 0.07f};    // Soft dark drop shadow
float COL_WHITE[3] = {0.95f, 0.97f, 1.00f};     // Clean bright white text
float COL_MUTED[3] = {0.58f, 0.66f, 0.77f};     // Soft silver label text
float COL_GOLD[3] = {1.00f, 0.78f, 0.12f};      // Taxi gold / lit windows
float COL_CYAN[3] = {0.16f, 0.84f, 0.92f};      // Electric cyan accent
float COL_GREEN[3] = {0.12f, 0.84f, 0.52f};     // Emerald green flag / trees
float COL_DARK_GREEN[3] = {0.06f, 0.46f, 0.28f}; // Tree outer ring shadow
float COL_RED[3] = {0.95f, 0.28f, 0.34f};       // Coral red taxi / penalties
float COL_ORANGE[3] = {0.96f, 0.53f, 0.18f};    // Amber roadblock crates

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

// 2D city grid: stores CELL_EMPTY, CELL_BUILDING, CELL_TREE, etc.
int board[BOARD_ROWS][BOARD_COLS];

// Player taxi position, direction, score & profile.
int playerRow = 19;
int playerCol = 0;
int playerDir = DIR_UP;
int taxiType = TAXI_YELLOW;
string playerName = "Driver";
bool nameEdited = false;
int score = 0;
bool hasPassenger = false;
int deliveredCount = 0;
int moveCount = 0;

// Waiting passengers (4 simple parallel arrays).
int passRow[MAX_PASSENGERS];
int passCol[MAX_PASSENGERS];
bool passActive[MAX_PASSENGERS];

// Current Green Flag drop-off cell (-1 means none active).
int dropoffRow = -1;
int dropoffCol = -1;

// AI traffic cars (simple parallel arrays).
int aiRow[MAX_AI_CARS];
int aiCol[MAX_AI_CARS];
int aiDir[MAX_AI_CARS];
int aiColor[MAX_AI_CARS];
int aiOvertakeCooldown[MAX_AI_CARS];
bool aiActive[MAX_AI_CARS];
int aiTickCounter = 0;

// Timer & visual effect counters.
int timeRemaining = GAME_TIME_LIMIT;
int msCounter = 0;
int animTick = 0;
int collisionCooldown = 0;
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

// ============================================================
//  5. SIMPLE HELPER FUNCTIONS
// ============================================================

// Convert board column (0..19) to OpenGL pixel X.
int colToPixelX(int col) {
  return BOARD_START_X + col * CELL_SIZE;
}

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

// Update score, trigger popup message & brief map border flash.
void changeScore(int delta, string label, int kind) {
  score += delta;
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
        int tempScore = hsScore[i];
        hsScore[i] = hsScore[j];
        hsScore[j] = tempScore;

        string tempName = hsName[i];
        hsName[i] = hsName[j];
        hsName[j] = tempName;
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
// Rows 0, 3, 7, 10, 14, 15, 18, 19 and Cols 0, 4, 5, 9, 10, 14, 15, 19 are open.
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

  // Decorative park trees (8 cells) — placed on wide lanes so nothing is blocked.
  int treeR[8] = {0, 0, 3, 7, 10, 14, 15, 18};
  int treeC[8] = {4, 14, 9, 4, 14, 9, 4, 14};
  for (int i = 0; i < 8; i++) {
    board[treeR[i]][treeC[i]] = CELL_TREE;
  }

  // Roadblock hazard crates (8 cells) — all far from start cell (19, 0).
  int boxR[8] = {2, 5, 6, 9, 12, 13, 16, 19};
  int boxC[8] = {5, 10, 15, 5, 10, 15, 9, 10};
  for (int i = 0; i < 8; i++) {
    board[boxR[i]][boxC[i]] = CELL_BOX;
  }
}

// Count active waiting passengers.
int countPassengers() {
  int total = 0;
  for (int i = 0; i < MAX_PASSENGERS; i++) {
    if (passActive[i]) {
      total++;
    }
  }
  return total;
}

// Count active AI cars on the map.
int countAiCars() {
  int total = 0;
  for (int i = 0; i < MAX_AI_CARS; i++) {
    if (aiActive[i]) {
      total++;
    }
  }
  return total;
}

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
    int distFromStart = abs(r - 19) + abs(c - 0);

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
  int carPalette[10] = {CYAN,       SKY_BLUE,  MEDIUM_PURPLE, HOT_PINK,
                        LIME_GREEN, SILVER,    TURQUOISE,     ORCHID,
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

  playerRow = 19;
  playerCol = 0;
  playerDir = DIR_UP;
  score = 0;
  hasPassenger = false;
  deliveredCount = 0;
  moveCount = 0;
  dropoffRow = -1;
  dropoffCol = -1;
  timeRemaining = GAME_TIME_LIMIT;
  msCounter = 0;
  collisionCooldown = 0;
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
  if (aiTickCounter < AI_MOVE_INTERVAL) {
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
    if (chosenDir == -1 &&
        isOpenForAi(aiRow[i] + dr[opposite[curD]],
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
      int penalty = (taxiType == TAXI_RED) ? RED_CAR_PENALTY : YELLOW_CAR_PENALTY;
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
      int penalty = (taxiType == TAXI_RED) ? RED_OBS_PENALTY : YELLOW_OBS_PENALTY;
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
//  9. DRAWING THE DARK NIGHT CITY & OBJECTS
// ============================================================

// Draw a decorative night skyline along the bottom of menu screens.
void drawNightSkyline() {
  int heights[13] = {110, 180, 95, 220, 140, 165, 85, 200, 130, 190, 105, 160, 120};
  for (int i = 0; i < 13; i++) {
    int x = i * 80;
    DrawRectangle(x, 0, 76, heights[i], COL_PANEL);
    // Warm lit skyscraper windows.
    for (int wy = 24; wy < heights[i] - 18; wy += 24) {
      if ((i + wy) % 3 != 0) {
        DrawSquare(x + 14, wy, 10, COL_GOLD);
      }
      if ((i + wy) % 2 == 0) {
        DrawSquare(x + 36, wy, 10, COL_CYAN);
      }
      DrawSquare(x + 56, wy, 10, COL_GRID);
    }
  }
}

// Draw a night city skyscraper cell with glowing windows.
void drawBuilding(int px, int py) {
  DrawSquare(px + 4, py + 1, CELL_SIZE - 5, COL_SHADOW);
  DrawSquare(px + 2, py + 2, CELL_SIZE - 4, COL_BLDG);
  drawOutline(px + 2, py + 2, CELL_SIZE - 4, CELL_SIZE - 4, 1, COL_GRID);

  // Alternate warm gold & cool dim windows so the city sparkles at night.
  bool litA = ((px / CELL_SIZE + py / CELL_SIZE) % 2 == 0);
  DrawSquare(px + 7, py + 20, 8, litA ? COL_GOLD : COL_GRID);
  DrawSquare(px + 21, py + 20, 8, litA ? COL_GRID : COL_CYAN);
  DrawSquare(px + 7, py + 7, 8, litA ? COL_CYAN : COL_GOLD);
  DrawSquare(px + 21, py + 7, 8, COL_GRID);
}

// Draw an emerald park tree with shadow and highlight.
void drawTree(int px, int py) {
  DrawCircle((float)(px + 19), (float)(py + 15), 11.0f, COL_SHADOW);
  DrawRectangle(px + 16, py + 4, 4, 10, colors[SADDLE_BROWN]);
  DrawCircle((float)(px + 18), (float)(py + 20), 11.0f, COL_DARK_GREEN);
  DrawCircle((float)(px + 18), (float)(py + 20), 8.5f, COL_GREEN);
  DrawCircle((float)(px + 15), (float)(py + 23), 3.0f, colors[LIGHT_GREEN]);
}

// Draw an amber hazard crate obstacle.
void drawBox(int px, int py) {
  DrawSquare(px + 6, py + 3, CELL_SIZE - 11, COL_SHADOW);
  DrawSquare(px + 5, py + 5, CELL_SIZE - 10, COL_ORANGE);
  drawOutline(px + 5, py + 5, CELL_SIZE - 10, CELL_SIZE - 10, 2, COL_BG);
  DrawLine(px + 8, py + 8, px + CELL_SIZE - 8, py + CELL_SIZE - 8, 2, COL_BG);
  DrawLine(px + 8, py + CELL_SIZE - 8, px + CELL_SIZE - 8, py + 8, 2, COL_BG);
}

// Draw a waiting passenger with a pulsing cyan beacon ring.
void drawPassenger(int px, int py) {
  int cx = px + CELL_SIZE / 2;
  int cy = py + CELL_SIZE / 2;
  float glowRadius = 12.5f + (float)((animTick / 4) % 4);

  DrawCircle((float)cx, (float)cy, glowRadius, COL_CYAN);
  DrawCircle((float)cx, (float)cy, 11.0f, COL_WHITE);

  // Simple person icon inside the badge.
  DrawCircle((float)cx, (float)(py + 24), 3.5f, COL_BG);
  DrawRectangle(cx - 3, py + 12, 6, 9, COL_CYAN);
  DrawLine(cx - 7, py + 18, cx + 7, py + 18, 2, COL_BG);
  DrawLine(cx - 2, py + 12, cx - 5, py + 6, 2, COL_BG);
  DrawLine(cx + 2, py + 12, cx + 5, py + 6, 2, COL_BG);
}

// Draw the pulsing emerald Green Flag destination square.
void drawDropoffFlag(int px, int py) {
  int pulse = (animTick / 4) % 2;
  DrawSquare(px + 2, py + 2, CELL_SIZE - 4, COL_DARK_GREEN);
  drawOutline(px + 1, py + 1, CELL_SIZE - 2, CELL_SIZE - 2,
              (pulse == 0) ? 3 : 2, (pulse == 0) ? COL_GREEN : COL_WHITE);

  DrawLine(px + 11, py + 6, px + 11, py + 30, 2, COL_WHITE);
  DrawTriangle(px + 12, py + 30, px + 29, py + 23, px + 12, py + 16, COL_GREEN);
  DrawCircle((float)(px + 11), (float)(py + 7), 2.5f, COL_GREEN);
}

// Helper to draw any car (player taxi or AI traffic) facing a direction.
void drawVehicleShape(int x, int y, int dir, float bodyColor[], bool isPlayer) {
  // Ground shadow.
  DrawSquare(x + 6, y + 2, CELL_SIZE - 8, COL_SHADOW);

  // 4 tires aligned to driving direction.
  if (dir == DIR_UP || dir == DIR_DOWN) {
    DrawRectangle(x + 2, y + 5, 4, 9, COL_BG);
    DrawRectangle(x + CELL_SIZE - 6, y + 5, 4, 9, COL_BG);
    DrawRectangle(x + 2, y + CELL_SIZE - 14, 4, 9, COL_BG);
    DrawRectangle(x + CELL_SIZE - 6, y + CELL_SIZE - 14, 4, 9, COL_BG);
  } else {
    DrawRectangle(x + 5, y + 2, 9, 4, COL_BG);
    DrawRectangle(x + CELL_SIZE - 14, y + 2, 9, 4, COL_BG);
    DrawRectangle(x + 5, y + CELL_SIZE - 6, 9, 4, COL_BG);
    DrawRectangle(x + CELL_SIZE - 14, y + CELL_SIZE - 6, 9, 4, COL_BG);
  }

  // Main car body & sleek dark roof.
  DrawSquare(x + 4, y + 4, CELL_SIZE - 8, bodyColor);
  drawOutline(x + 4, y + 4, CELL_SIZE - 8, CELL_SIZE - 8, 1, COL_BG);
  DrawSquare(x + 10, y + 10, CELL_SIZE - 20, COL_PANEL);

  // Windshield & glowing headlights oriented by direction.
  if (dir == DIR_UP) {
    DrawRectangle(x + 10, y + CELL_SIZE - 10, CELL_SIZE - 20, 3, COL_CYAN);
    DrawCircle((float)(x + 11), (float)(y + CELL_SIZE - 5), 2.8f, COL_WHITE);
    DrawCircle((float)(x + CELL_SIZE - 11), (float)(y + CELL_SIZE - 5), 2.8f, COL_WHITE);
    if (isPlayer) {
      DrawSquare(x + 9, y + 4, 4, COL_RED);
      DrawSquare(x + CELL_SIZE - 13, y + 4, 4, COL_RED);
    }
  } else if (dir == DIR_DOWN) {
    DrawRectangle(x + 10, y + 7, CELL_SIZE - 20, 3, COL_CYAN);
    DrawCircle((float)(x + 11), (float)(y + 5), 2.8f, COL_WHITE);
    DrawCircle((float)(x + CELL_SIZE - 11), (float)(y + 5), 2.8f, COL_WHITE);
    if (isPlayer) {
      DrawSquare(x + 9, y + CELL_SIZE - 8, 4, COL_RED);
      DrawSquare(x + CELL_SIZE - 13, y + CELL_SIZE - 8, 4, COL_RED);
    }
  } else if (dir == DIR_LEFT) {
    DrawRectangle(x + 7, y + 10, 3, CELL_SIZE - 20, COL_CYAN);
    DrawCircle((float)(x + 5), (float)(y + 11), 2.8f, COL_WHITE);
    DrawCircle((float)(x + 5), (float)(y + CELL_SIZE - 11), 2.8f, COL_WHITE);
    if (isPlayer) {
      DrawSquare(x + CELL_SIZE - 8, y + 9, 4, COL_RED);
      DrawSquare(x + CELL_SIZE - 8, y + CELL_SIZE - 13, 4, COL_RED);
    }
  } else {
    DrawRectangle(x + CELL_SIZE - 10, y + 10, 3, CELL_SIZE - 20, COL_CYAN);
    DrawCircle((float)(x + CELL_SIZE - 5), (float)(y + 11), 2.8f, COL_WHITE);
    DrawCircle((float)(x + CELL_SIZE - 5), (float)(y + CELL_SIZE - 11), 2.8f, COL_WHITE);
    if (isPlayer) {
      DrawSquare(x + 4, y + 9, 4, COL_RED);
      DrawSquare(x + 4, y + CELL_SIZE - 13, 4, COL_RED);
    }
  }

  // Player taxi roof beacon: emerald green when passenger is inside!
  if (isPlayer) {
    DrawCircle((float)(x + CELL_SIZE / 2), (float)(y + CELL_SIZE / 2), 4.2f,
               hasPassenger ? COL_GREEN : COL_WHITE);
  }
}

// Draw the entire 20x20 night city map.
void drawBoard() {
  int boardW = BOARD_COLS * CELL_SIZE;
  int boardH = BOARD_ROWS * CELL_SIZE;

  DrawRectangle(BOARD_START_X, BOARD_START_Y, boardW, boardH, COL_ROAD_A);

  // Subtle alternating asphalt tiles & dashed avenue stripes.
  for (int r = 0; r < BOARD_ROWS; r++) {
    for (int c = 0; c < BOARD_COLS; c++) {
      int px = colToPixelX(c);
      int py = rowToPixelY(r);
      if ((r + c) % 2 == 0) {
        DrawSquare(px + 1, py + 1, CELL_SIZE - 2, COL_ROAD_B);
      }
      if (board[r][c] == CELL_EMPTY) {
        if (r == 0 || r == 3 || r == 7 || r == 10 || r == 14 || r == 18) {
          DrawRectangle(px + 10, py + CELL_SIZE / 2 - 1, 16, 2, COL_LANE);
        } else if (c == 0 || c == 5 || c == 10 || c == 15 || c == 19) {
          DrawRectangle(px + CELL_SIZE / 2 - 1, py + 10, 2, 16, COL_LANE);
        }
      }
    }
  }

  // Subtle road grid lines.
  for (int r = 0; r <= BOARD_ROWS; r++) {
    int y = BOARD_START_Y + r * CELL_SIZE;
    DrawLine(BOARD_START_X, y, BOARD_START_X + boardW, y, 1, COL_GRID);
  }
  for (int c = 0; c <= BOARD_COLS; c++) {
    int x = BOARD_START_X + c * CELL_SIZE;
    DrawLine(x, BOARD_START_Y, x, BOARD_START_Y + boardH, 1, COL_GRID);
  }

  // Draw buildings, trees, crates, passengers, and Green Flag.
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

  // Outer frame (flashes green on reward or red on crash!).
  if (flashTicks > 0) {
    drawOutline(BOARD_START_X - 3, BOARD_START_Y - 3, boardW + 6, boardH + 6, 4,
                (flashKind == 1) ? COL_GREEN : COL_RED);
  } else {
    drawOutline(BOARD_START_X - 2, BOARD_START_Y - 2, boardW + 4, boardH + 4, 2,
                COL_CYAN);
  }
}

// ============================================================
//  10. SCREENS: HUD, MENU, LEADERBOARD, RULES, WIN / LOSE
// ============================================================

// Draw top bar, right-side HUD panel, popup text, and Pause box.
void drawHUD() {
  // Top title bar above the map.
  DrawRectangle(30, 765, 720, 55, COL_PANEL);
  drawOutline(30, 765, 720, 55, 2, COL_CYAN);
  DrawRectangle(30, 814, 720, 6, COL_GOLD);

  DrawString(48, 783, "RUSH HOUR TAXI", COL_GOLD);
  drawMediumText(330, 785, "TIME: " + formatTime(timeRemaining),
                 (timeRemaining <= 30) ? COL_RED : COL_GREEN);
  drawMediumText(520, 785,
                 "SCORE: " + Num2Str(score) + " / " + Num2Str(WIN_SCORE),
                 (score >= WIN_SCORE) ? COL_GREEN : COL_WHITE);

  // Right-side Dispatch HUD card.
  DrawRectangle(HUD_X, HUD_Y, HUD_W, HUD_H, COL_PANEL);
  drawOutline(HUD_X, HUD_Y, HUD_W, HUD_H, 2, COL_CYAN);
  DrawRectangle(HUD_X, HUD_Y + HUD_H - 6, HUD_W, 6, COL_GOLD);

  int lx = HUD_X + 14;
  drawMediumText(lx + 32, 786, "DISPATCH HUD", COL_GOLD);

  // Driver & taxi info box.
  DrawRectangle(lx - 2, 726, 196, 46, COL_CARD);
  drawOutline(lx - 2, 726, 196, 46, 1, COL_GRID);
  drawSmallText(lx + 8, 754, "Driver: " + playerName, COL_WHITE);
  drawSmallText(lx + 8, 735,
                (taxiType == TAXI_RED) ? "Taxi: Red (Armored)"
                                       : "Taxi: Yellow (Classic)",
                (taxiType == TAXI_RED) ? COL_RED : COL_GOLD);

  // Score progress bar toward WIN_SCORE (100).
  drawMediumText(lx, 696, "SCORE: " + Num2Str(score) + " / " + Num2Str(WIN_SCORE),
                 COL_WHITE);
  DrawRectangle(lx, 672, 192, 15, COL_CARD);
  int shownScore = score;
  if (shownScore < 0) shownScore = 0;
  if (shownScore > WIN_SCORE) shownScore = WIN_SCORE;
  int scoreBar = (shownScore * 192) / WIN_SCORE;
  if (scoreBar > 0) {
    DrawRectangle(lx, 672, scoreBar, 15,
                  (score >= WIN_SCORE) ? COL_GREEN : COL_GOLD);
  }
  drawOutline(lx, 672, 192, 15, 1, COL_GRID);

  // Time left progress bar.
  drawMediumText(lx, 638, "TIME: " + formatTime(timeRemaining),
                 (timeRemaining <= 30) ? COL_RED : COL_GREEN);
  DrawRectangle(lx, 614, 192, 15, COL_CARD);
  int timeBar = (timeRemaining * 192) / GAME_TIME_LIMIT;
  if (timeBar > 0) {
    DrawRectangle(lx, 614, timeBar, 15,
                  (timeRemaining <= 30) ? COL_RED
                  : (timeRemaining <= 60) ? COL_GOLD
                                          : COL_GREEN);
  }
  drawOutline(lx, 614, 192, 15, 1, COL_GRID);

  // Live counters.
  drawSmallText(lx, 582,
                "Delivered: " + Num2Str(deliveredCount) +
                    "   Cars: " + Num2Str(countAiCars()),
                COL_WHITE);
  drawSmallText(lx, 560,
                "Waiting: " + Num2Str(countPassengers()) +
                    "   Moves: " + Num2Str(moveCount),
                COL_MUTED);

  // Current trip hint card.
  DrawRectangle(lx - 2, 500, 196, 46, COL_CARD);
  drawOutline(lx - 2, 500, 196, 46, 2, hasPassenger ? COL_GREEN : COL_CYAN);
  if (hasPassenger) {
    drawSmallText(lx + 8, 528, "Passenger onboard!", COL_GREEN);
    drawSmallText(lx + 8, 509, "Go to GREEN flag [SPACE]", COL_WHITE);
  } else {
    drawSmallText(lx + 8, 528, "Find a passenger!", COL_CYAN);
    drawSmallText(lx + 8, 509, "Press SPACE nearby", COL_WHITE);
  }

  drawSmallText(lx, 472, "Status: " + statusText, COL_GOLD);
  DrawLine(lx, 456, lx + 192, 456, 1, COL_GRID);

  // Controls guide (aligned in two clean columns).
  drawSmallText(lx, 434, "CONTROLS", COL_CYAN);
  drawSmallText(lx, 408, "WASD / Arrows", COL_WHITE);
  drawSmallText(lx + 96, 408, ": Drive", COL_MUTED);
  drawSmallText(lx, 384, "SPACE", COL_WHITE);
  drawSmallText(lx + 96, 384, ": Pickup / Drop", COL_MUTED);
  drawSmallText(lx, 360, "P", COL_WHITE);
  drawSmallText(lx + 96, 360, ": Pause", COL_MUTED);
  drawSmallText(lx, 336, "R", COL_WHITE);
  drawSmallText(lx + 96, 336, ": Restart", COL_MUTED);
  drawSmallText(lx, 312, "M / ESC", COL_WHITE);
  drawSmallText(lx + 96, 312, ": Home Menu", COL_MUTED);

  DrawLine(lx, 294, lx + 192, 294, 1, COL_GRID);

  // Scoring rules (aligned in two clean columns).
  drawSmallText(lx, 270, "SCORING", COL_CYAN);
  drawSmallText(lx, 244, "Drop-off", COL_GREEN);
  drawSmallText(lx + 62, 244, ": +" + Num2Str(DROP_REWARD) + " pts", COL_GREEN);
  drawSmallText(lx, 220, "Overtake", COL_CYAN);
  drawSmallText(lx + 62, 220, ": +" + Num2Str(OVERTAKE_BONUS) + " pt", COL_CYAN);
  drawSmallText(lx, 196, "Obstacle", COL_RED);
  drawSmallText(lx + 62, 196,
                ": -" + Num2Str(YELLOW_OBS_PENALTY) + " (-" +
                    Num2Str(RED_OBS_PENALTY) + " Red)",
                COL_RED);
  drawSmallText(lx, 172, "AI Car", COL_RED);
  drawSmallText(lx + 62, 172,
                ": -" + Num2Str(YELLOW_CAR_PENALTY) + " (-" +
                    Num2Str(RED_CAR_PENALTY) + " Red)",
                COL_RED);
  drawSmallText(lx, 148, "Person", COL_RED);
  drawSmallText(lx + 62, 148, ": -" + Num2Str(PERSON_PENALTY) + " pts", COL_RED);

  // Pause overlay box.
  if (gameState == STATE_PAUSED) {
    DrawRectangle(215, 290, 350, 210, COL_SHADOW);
    DrawRectangle(210, 295, 350, 210, COL_PANEL);
    drawOutline(210, 295, 350, 210, 3, COL_GOLD);
    DrawString(328, 452, "PAUSED", COL_GOLD);
    drawMediumText(275, 405, "P  -  Resume Game", COL_WHITE);
    drawMediumText(275, 365, "R  -  Restart Shift", COL_WHITE);
    drawMediumText(275, 325, "M  -  Home Menu", COL_WHITE);
  }
}

// Draw the main Home Menu (Driver Name + Taxi choice + Buttons).
void drawMenu() {
  drawNightSkyline();

  DrawRectangle(136, 89, 760, 655, COL_SHADOW);
  DrawRectangle(130, 95, 760, 655, COL_PANEL);
  drawOutline(130, 95, 760, 655, 2, COL_CYAN);
  DrawRectangle(130, 742, 760, 8, COL_GOLD);

  DrawString(410, 692, "RUSH HOUR TAXI", COL_GOLD);
  drawMediumText(340, 652,
                 "Dark Night City  |  Goal: " + Num2Str(WIN_SCORE) +
                     " pts in " + formatTime(GAME_TIME_LIMIT),
                 COL_MUTED);
  DrawLine(180, 632, 840, 632, 1, COL_GRID);

  // Step 1: Driver Name input box.
  drawMediumText(180, 594, "1. Driver Name (type anytime):", COL_WHITE);
  DrawRectangle(180, 530, 660, 50, COL_CARD);
  drawOutline(180, 530, 660, 50, 2, COL_CYAN);
  DrawRectangle(180, 530, 6, 50, COL_GOLD);
  string cursor = ((animTick / 8) % 2 == 0) ? "|" : "";
  DrawString(202, 547, playerName + cursor, COL_WHITE);

  // Step 2: Taxi selection cards.
  drawMediumText(180, 484, "2. Choose Taxi (Left / Right / Click):", COL_WHITE);

  // Yellow Taxi card.
  bool yelSel = (taxiType == TAXI_YELLOW);
  DrawRectangle(YELLOW_BTN_X, TAXI_BTN_Y, TAXI_BTN_W, TAXI_BTN_H, COL_CARD);
  drawOutline(YELLOW_BTN_X, TAXI_BTN_Y, TAXI_BTN_W, TAXI_BTN_H,
              yelSel ? 3 : 1, yelSel ? COL_GOLD : COL_GRID);
  if (yelSel) {
    DrawRectangle(YELLOW_BTN_X, TAXI_BTN_Y, 6, TAXI_BTN_H, COL_GOLD);
    drawSmallText(YELLOW_BTN_X + 230, TAXI_BTN_Y + 98, "SELECTED", COL_GOLD);
  }
  drawMediumText(YELLOW_BTN_X + 18, TAXI_BTN_Y + 86, "YELLOW TAXI", COL_GOLD);
  drawSmallText(YELLOW_BTN_X + 18, TAXI_BTN_Y + 56, "Classic city cab", COL_WHITE);
  drawSmallText(YELLOW_BTN_X + 18, TAXI_BTN_Y + 34,
                "Obstacle: -" + Num2Str(YELLOW_OBS_PENALTY) +
                    "  |  AI Car: -" + Num2Str(YELLOW_CAR_PENALTY),
                COL_RED);

  // Red Taxi card.
  bool redSel = (taxiType == TAXI_RED);
  DrawRectangle(RED_BTN_X, TAXI_BTN_Y, TAXI_BTN_W, TAXI_BTN_H, COL_CARD);
  drawOutline(RED_BTN_X, TAXI_BTN_Y, TAXI_BTN_W, TAXI_BTN_H,
              redSel ? 3 : 1, redSel ? COL_RED : COL_GRID);
  if (redSel) {
    DrawRectangle(RED_BTN_X, TAXI_BTN_Y, 6, TAXI_BTN_H, COL_RED);
    drawSmallText(RED_BTN_X + 230, TAXI_BTN_Y + 98, "SELECTED", COL_RED);
  }
  drawMediumText(RED_BTN_X + 18, TAXI_BTN_Y + 86, "RED TAXI", COL_RED);
  drawSmallText(RED_BTN_X + 18, TAXI_BTN_Y + 56, "Armored (half obstacle hit)", COL_GREEN);
  drawSmallText(RED_BTN_X + 18, TAXI_BTN_Y + 34,
                "Obstacle: -" + Num2Str(RED_OBS_PENALTY) +
                    "  |  AI Car: -" + Num2Str(RED_CAR_PENALTY),
                COL_WHITE);

  // Big Start Shift button.
  DrawRectangle(START_BTN_X, START_BTN_Y, START_BTN_W, START_BTN_H, COL_GREEN);
  drawOutline(START_BTN_X, START_BTN_Y, START_BTN_W, START_BTN_H, 2, COL_WHITE);
  DrawString(392, START_BTN_Y + 20, "START SHIFT  (ENTER)", COL_BG);

  // Bottom 3 secondary buttons.
  DrawRectangle(SCORES_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, COL_CARD);
  drawOutline(SCORES_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, 1, COL_CYAN);
  drawMediumText(SCORES_BTN_X + 32, SUB_BTN_Y + 18, "Leaderboard (F1)", COL_WHITE);

  DrawRectangle(RULES_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, COL_CARD);
  drawOutline(RULES_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, 1, COL_CYAN);
  drawMediumText(RULES_BTN_X + 60, SUB_BTN_Y + 18, "Rules (F2)", COL_WHITE);

  DrawRectangle(EXIT_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, COL_CARD);
  drawOutline(EXIT_BTN_X, SUB_BTN_Y, SUB_BTN_W, SUB_BTN_H, 1, COL_RED);
  drawMediumText(EXIT_BTN_X + 60, SUB_BTN_Y + 18, "Exit (ESC)", COL_RED);
}

// Draw the Top 5 Leaderboard screen.
void drawLeaderboard() {
  drawNightSkyline();
  DrawRectangle(160, 130, 700, 585, COL_PANEL);
  drawOutline(160, 130, 700, 585, 2, COL_CYAN);
  DrawRectangle(160, 707, 700, 8, COL_GOLD);

  DrawString(422, 755, "LEADERBOARD", COL_GOLD);
  drawMediumText(250, 655, "Top 5 Drivers (Saved in " + HIGHSCORE_FILE + ")",
                 COL_MUTED);
  DrawLine(210, 635, 810, 635, 1, COL_GRID);

  if (hsCount == 0) {
    drawMediumText(340, 420, "No scores yet. Play a game first!", COL_MUTED);
  } else {
    drawMediumText(240, 595, "RANK", COL_CYAN);
    drawMediumText(350, 595, "DRIVER", COL_CYAN);
    drawMediumText(690, 595, "SCORE", COL_CYAN);

    for (int i = 0; i < hsCount; i++) {
      int rowY = 535 - i * 62;
      DrawRectangle(215, rowY - 14, 590, 44, COL_CARD);
      drawOutline(215, rowY - 14, 590, 44, 1, (i == 0) ? COL_GOLD : COL_GRID);
      drawMediumText(250, rowY, "#" + Num2Str(i + 1),
                     (i == 0) ? COL_GOLD : COL_WHITE);
      drawMediumText(350, rowY, hsName[i], COL_WHITE);
      drawMediumText(700, rowY, Num2Str(hsScore[i]),
                     (hsScore[i] >= WIN_SCORE) ? COL_GREEN : COL_RED);
    }
  }

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_CARD);
  drawOutline(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 2, COL_CYAN);
  drawMediumText(BACK_BTN_X + 52, BACK_BTN_Y + 18, "Back to Menu (M / ESC)",
                 COL_WHITE);
}

// Draw the Instructions & Rules screen.
void drawInstructions() {
  drawNightSkyline();
  DrawRectangle(90, 125, 840, 600, COL_PANEL);
  drawOutline(90, 125, 840, 600, 2, COL_CYAN);
  DrawRectangle(90, 717, 840, 8, COL_GOLD);

  DrawString(375, 760, "HOW TO PLAY & RULES", COL_GOLD);

  drawMediumText(130, 668, "Controls:", COL_CYAN);
  drawMediumText(150, 630, "WASD / Arrow Keys", COL_WHITE);
  drawMediumText(360, 630, ":  Drive your taxi", COL_MUTED);
  drawMediumText(150, 594, "SPACE", COL_WHITE);
  drawMediumText(360, 594, ":  Pick up / Drop off passenger", COL_MUTED);
  drawMediumText(150, 558, "P", COL_WHITE);
  drawMediumText(360, 558, ":  Pause / Resume", COL_MUTED);
  drawMediumText(150, 522, "R", COL_WHITE);
  drawMediumText(360, 522, ":  Restart game", COL_MUTED);
  drawMediumText(150, 486, "M / ESC", COL_WHITE);
  drawMediumText(360, 486, ":  Back to Home Menu", COL_MUTED);

  DrawLine(130, 460, 890, 460, 1, COL_GRID);

  drawMediumText(130, 424, "Scoring & Penalties:", COL_CYAN);
  drawMediumText(150, 386, "+" + Num2Str(DROP_REWARD) + " pts", COL_GREEN);
  drawMediumText(245, 386, ":  Drop off passenger at the GREEN flag", COL_GREEN);
  drawMediumText(150, 350, "+" + Num2Str(OVERTAKE_BONUS) + " pt", COL_CYAN);
  drawMediumText(245, 350, ":  Pass right next to an AI car (Overtake)", COL_CYAN);
  drawMediumText(150, 314, "-" + Num2Str(YELLOW_OBS_PENALTY) + " pts", COL_RED);
  drawMediumText(245, 314,
                 ":  Hit Building / Tree / Box (-" +
                     Num2Str(RED_OBS_PENALTY) + " for Red Taxi)",
                 COL_RED);
  drawMediumText(150, 278, "-" + Num2Str(YELLOW_CAR_PENALTY) + " pts", COL_RED);
  drawMediumText(245, 278,
                 ":  Hit AI Car (-" + Num2Str(RED_CAR_PENALTY) +
                     " for Red Taxi)",
                 COL_RED);
  drawMediumText(150, 242, "-" + Num2Str(PERSON_PENALTY) + " pts", COL_RED);
  drawMediumText(245, 242, ":  Drive into a waiting passenger", COL_RED);

  DrawLine(130, 216, 890, 216, 1, COL_GRID);

  drawMediumText(130, 178,
                 "Goal: Reach " + Num2Str(WIN_SCORE) + " points within " +
                     formatTime(GAME_TIME_LIMIT) + " to WIN!",
                 COL_GOLD);

  DrawRectangle(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, COL_CARD);
  drawOutline(BACK_BTN_X, BACK_BTN_Y, BACK_BTN_W, BACK_BTN_H, 2, COL_CYAN);
  drawMediumText(BACK_BTN_X + 52, BACK_BTN_Y + 18, "Back to Menu (M / ESC)",
                 COL_WHITE);
}

// Draw the Win / Time-Up summary screen.
void drawGameOver() {
  drawNightSkyline();
  DrawRectangle(160, 160, 700, 545, COL_PANEL);
  drawOutline(160, 160, 700, 545, 2,
              (gameState == STATE_WIN) ? COL_GREEN : COL_RED);
  DrawRectangle(160, 697, 700, 8,
                (gameState == STATE_WIN) ? COL_GREEN : COL_RED);

  if (gameState == STATE_WIN) {
    DrawString(410, 632, "YOU WON!", COL_GREEN);
    drawMediumText(290, 578, "Awesome! You reached " + Num2Str(WIN_SCORE) + "+ points!",
                   COL_WHITE);
  } else {
    DrawString(405, 632, "TIME UP!", COL_RED);
    drawMediumText(280, 578,
                   "Time finished before reaching " + Num2Str(WIN_SCORE) + " points.",
                   COL_WHITE);
  }

  DrawRectangle(250, 355, 520, 185, COL_CARD);
  drawOutline(250, 355, 520, 185, 1, COL_GRID);
  drawMediumText(290, 500, "Driver: " + playerName, COL_GOLD);
  drawMediumText(290, 460, "Final Score: " + Num2Str(score), COL_WHITE);
  drawMediumText(290, 420, "Deliveries: " + Num2Str(deliveredCount), COL_WHITE);
  drawSmallText(290, 380, "Score saved! Press L to view Leaderboard.", COL_MUTED);

  DrawRectangle(RESTART_BTN_X, END_BTN_Y, END_BTN_W, END_BTN_H, COL_GREEN);
  drawOutline(RESTART_BTN_X, END_BTN_Y, END_BTN_W, END_BTN_H, 2, COL_WHITE);
  drawMediumText(RESTART_BTN_X + 76, END_BTN_Y + 20, "Restart (R)", COL_BG);

  DrawRectangle(HOME_BTN_X, END_BTN_Y, END_BTN_W, END_BTN_H, COL_CARD);
  drawOutline(HOME_BTN_X, END_BTN_Y, END_BTN_W, END_BTN_H, 2, COL_CYAN);
  drawMediumText(HOME_BTN_X + 58, END_BTN_Y + 20, "Home Menu (M)", COL_WHITE);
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
        drawVehicleShape(colToPixelX(aiCol[i]), rowToPixelY(aiRow[i]),
                         aiDir[i], colors[aiColor[i]], false);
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
    }
  } else if (gameState == STATE_PLAYING) {
    if (key == GLUT_KEY_UP) movePlayer(DIR_UP);
    else if (key == GLUT_KEY_DOWN) movePlayer(DIR_DOWN);
    else if (key == GLUT_KEY_LEFT) movePlayer(DIR_LEFT);
    else if (key == GLUT_KEY_RIGHT) movePlayer(DIR_RIGHT);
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
    if (key == KEY_ESC || key == 'm' || key == 'M' || key == 'b' || key == 'B') {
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
      if (key == 'w' || key == 'W') movePlayer(DIR_UP);
      else if (key == 's' || key == 'S') movePlayer(DIR_DOWN);
      else if (key == 'a' || key == 'A') movePlayer(DIR_LEFT);
      else if (key == 'd' || key == 'D') movePlayer(DIR_RIGHT);
      else if (key == ' ') handleSpaceAction();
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
    if (collisionCooldown > 0) collisionCooldown--;
    if (flashTicks > 0) flashTicks--;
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
