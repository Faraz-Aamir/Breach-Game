#include <SFML/Graphics.hpp>
#include <cmath>
#include <fstream>
#include <iostream>

using namespace std;

const int ROWS = 20;
const int COLS = 25;
const int TILE = 32;
const int PANEL_W = 224;
const int WIN_W = 1024;
const int WIN_H = 640;
const int MAX_GUARDS = 8;
const int MAX_WORDS = 50;
const int WORD_LEN = 13;
const int NAME_LEN = 16;
const int MAX_SCORES = 5;
const int INPUT_LEN = 21;
const int VISION_RANGE = 6;
// Forward declarations for functions defined later in this single source file.
bool loadGameLevel(int level, char map[][COLS + 1], int *playerRow, int *playerCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], char *error);
void openTerminalPuzzle(char map[][COLS + 1], int playerRow, int playerCol, bool solved[], unsigned long long *seed, char words[][WORD_LEN], int wordCount, int *type, char *answer, char *prompt, char *cipher, int *hash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *state);
void handlePuzzleKey(sf::Keyboard::Key key, int *type, unsigned long long *seed, char words[][WORD_LEN], int wordCount, char *answer, char *prompt, char *cipher, int *hash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *alarm, int *score, int *state, char map[][COLS + 1], int pr, int pc, bool solved[], int *opened, int level, int seconds, char *status);
bool updateBruteForce(int *bruteValue, bool *bruteActive, int targetHash, char map[][COLS + 1], int pr, int pc, bool solved[], int *score, int *opened, char *status, int *state, int level, int seconds);
void handleMenuKey(sf::Keyboard::Key key, int *selected, int *state);
void finishLevel(int level, int *score, int seconds, int *bonus, int *state);
void startMission(sf::Clock *programClock, unsigned long long *seed, const char *name, char map[][COLS + 1], int *level, int *pr, int *pc, int *startRow, int *startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], int *score, int *lives, int *alarm, int *chips, float *levelTime, int *seconds, int *opened, int *bonus, bool *completed, char *status, char *error, int *state);
void processEvents(sf::RenderWindow *window, sf::Clock *programClock, unsigned long long *seed, int *state, int *selected, char *name, char words[][WORD_LEN], int wordCount, char names[][NAME_LEN], int scores[], int *scoreCount, char map[][COLS + 1], int *level, int *pr, int *pc, int *startRow, int *startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], int *score, int *lives, int *alarm, int *chips, float *levelTime, int *seconds, bool *completed, char *error, char *status, int *puzzleType, char *answer, char *prompt, char *cipher, int *targetHash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *opened, int *bonus);
void updateGameFrame(char map[][COLS + 1], int *state, int *pr, int *pc, int startRow, int startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int guardCount, float dt, float *moveTimer, float *decayTimer, float *levelTime, float *caughtTimer, int level, int *seconds, int *alarm, int *lives, int *score, int *chips, int *chipTotal, int *bonus, int *doors, int *opened, bool solved[], bool *completed, bool *spotted, int *catchGuard, char *status, int *puzzleType, int targetHash, int *bruteValue, bool *bruteActive);
void drawCurrentScreen(sf::RenderWindow *w, sf::Font *font, int state, int selected, const char *name, char names[][NAME_LEN], int scores[], int scoreCount, char map[][COLS + 1], int pr, int pc, int gr[], int gc[], int gs[], int fr[], int fc[], int guardCount, int level, int score, int lives, int alarm, int seconds, int doors, int opened, int chips, int chipTotal, const char *status, bool solved[], int puzzleType, const char *prompt, const char *cipher, char logs[][48], const char *input, int trial, const char *feedback, int bruteValue, int bruteHash, bool bruteActive, int bonus, const char *error, bool newHighScore, bool cursorOn);
void drawEndScreen(sf::RenderWindow *w, sf::Font *font, const char *title, const char *reason, const char *score, bool newHighScore);
void generatePuzzle(int type, unsigned long long *seed, char words[][WORD_LEN], int wordCount, char *answer, char *prompt, char *cipher, int *targetHash, int *pinValue, char logs[][48], char *attackerIP);
void drawPuzzle(sf::RenderWindow *w, sf::Font *font, int type, const char *prompt, const char *cipher, char logs[][48], const char *input, int trial, const char *feedback, int bruteValue, int bruteHash, bool bruteActive, bool cursorOn);
bool puzzleCorrect(const char *input, const char *answer);
void movePlayer(char map[][COLS + 1], int *row, int *col, int dr, int dc, int *score, int *chips, bool *completed, char *status);
void updateGuards(char map[][COLS + 1], int playerRow, int playerCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int guardCount, float dt, int level, int seconds, int *alarm, float *decayTime, bool *spotted);
void resetCaught(int *playerRow, int *playerCol, int startRow, int startCol, int gRow[], int gCol[], int gDir[], int gState[], float gMoveTime[], float gLostTime[], int gStartRow[], int gStartCol[], int guardCount, int *lives, int *score, char *status);
int caughtByGuard(int playerRow, int playerCol, int gRow[], int gCol[], int guardCount);
void appendTyped(char *input, int capacity, unsigned int unicode);
void recordScore(char names[][NAME_LEN], int scores[], int *count, const char *name, int score);
void drawHighScores(sf::RenderWindow *w, sf::Font *font, char names[][NAME_LEN], int scores[], int count);
void drawNameEntry(sf::RenderWindow *w, sf::Font *font, const char *name);
void drawLevelComplete(sf::RenderWindow *w, sf::Font *font, int level, int seconds, int chips, int totalChips, int bonus, int score);
void explainLevelFile(const char *fileName, char *error);
void solveTerminal(char map[][COLS + 1], int terminalRow, int terminalCol, bool solved[], int *score, int *openDoors, char *status);
unsigned long long nextRandom(unsigned long long *seed);
int randomRange(unsigned long long *seed, int min, int max);
int textLength(const char *text);
void copyText(char *out, const char *in, int capacity);
bool sameText(const char *a, const char *b);
void intToText(int value, char *out);
void makeLabel(char *out, const char *label, int value);
bool loadFont(sf::Font *font);
bool loadLevel(const char *fileName, char map[][COLS + 1]);
bool validateLevel(char map[][COLS + 1], char *errorMessage);
int loadWords(const char *fileName, char words[][WORD_LEN]);
int loadHighScores(const char *fileName, char names[][NAME_LEN], int scores[]);
void insertHighScore(char names[][NAME_LEN], int scores[], int *count, const char *newName, int newScore);
void saveHighScores(const char *fileName, char names[][NAME_LEN], int scores[], int count);
void writeMissionLog(const char *fileName, int level, int seconds, const char *message);
bool findTile(char map[][COLS + 1], char target, int *row, int *col);
int initGuards(char map[][COLS + 1], int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[]);
bool isBlockedForGuard(char tile);
bool canSeePlayer(char map[][COLS + 1], int guardRow, int guardCol, int faceRow, int faceCol, int playerRow, int playerCol);
bool bfsNextStep(char map[][COLS + 1], int startRow, int startCol, int targetRow, int targetCol, int *nextRow, int *nextCol);
void wordToHex(const char *word, char *hexOut);
void caesarShift(const char *input, int shift, char *output);
int simpleHash(const char *text);
void generateLogPuzzle(char logs[][48], char *attackerIP, unsigned long long *seed);
void drawRect(sf::RenderWindow *w, float x, float y, float width, float height, sf::Color color);
void drawText(sf::RenderWindow *w, sf::Font *font, const char *text, float x, float y, int size, sf::Color color);
void drawMenu(sf::RenderWindow *w, sf::Font *font, int selected);
void drawMessageScreen(sf::RenderWindow *w, sf::Font *font, const char *title, const char *line1, const char *line2);
void drawGame(sf::RenderWindow *w, sf::Font *font, char map[][COLS + 1], int pr, int pc, int gr[], int gc[], int gs[], int fr[], int fc[], int guardCount, int level, const char *name, int score, int lives, int alarm, int seconds, int doorCount, int openDoors, int chips, int totalChips, const char *status, bool solved[]);
int main();
void runBreach();

void runBreach();
void drawRect(sf::RenderWindow *w, float x, float y, float width, float height, sf::Color color);
void drawText(sf::RenderWindow *w, sf::Font *font, const char *text, float x, float y, int size, sf::Color color);
void drawMenu(sf::RenderWindow *w, sf::Font *font, int selected);
void drawMessageScreen(sf::RenderWindow *w, sf::Font *font, const char *title, const char *line1, const char *line2);
void drawGame(sf::RenderWindow *w, sf::Font *font, char map[][COLS + 1], int pr, int pc, int gr[], int gc[], int gs[], int fr[], int fc[], int guardCount, int level, const char *name, int score, int lives, int alarm, int seconds, int doorCount, int openDoors, int chips, int totalChips, const char *status, bool solved[]);
void drawHighScores(sf::RenderWindow *w, sf::Font *font, char names[][NAME_LEN], int scores[], int count);
void drawNameEntry(sf::RenderWindow *w, sf::Font *font, const char *name);

// Loads the selected map and initializes player, guard, door, chip, and terminal data.
bool loadGameLevel(int level, char map[][COLS + 1], int *playerRow, int *playerCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], char *error) {
   char fileName[32] = "levels/level";
   int pos = textLength(fileName);
   fileName[pos++] = (char)('0' + level);
   fileName[pos++] = '.';
   fileName[pos++] = 't';
   fileName[pos++] = 'x';
   fileName[pos++] = 't';
   fileName[pos] = '\0';
   if (!loadLevel(fileName, map)) {
      explainLevelFile(fileName, error);
      return false;
   }
   if (!validateLevel(map, error)) {
      return false;
   }
   *doors = 0;
   *chipTotal = 0;
   for (int i = 0; i < 4; i++) {
      solved[i] = false;
   }
   for (int r = 0; r < ROWS; r++) {
      for (int c = 0; c < COLS; c++) {
         if (map[r][c] >= '1' && map[r][c] <= '4') {
            (*doors)++;
         }
         if (map[r][c] == 'X') {
            (*chipTotal)++;
         }
      }
   }
   if (!findTile(map, 'P', playerRow, playerCol)) {
      copyText(error, "Player start P is missing", 80);
      return false;
   }
   map[*playerRow][*playerCol] = '.';
   *guardCount = initGuards(map, gRow, gCol, gStartRow, gStartCol, gAxis, gDir);
   int needDoors = level == 1 ? 1 : (level == 2 ? 2 : 3), needGuards = level == 1 ? 2 : (level == 2 ? 3 : 4);
   if (*doors < needDoors || *guardCount < needGuards || *chipTotal < 3) {
      copyText(error, "Level does not meet its minimum object counts", 80);
      return false;
   }
   for (int g = 0; g < *guardCount; g++) {
      gFaceRow[g] = gAxis[g] == 1 ? 1 : 0;
      gFaceCol[g] = gAxis[g] == 0 ? 1 : 0;
      gState[g] = 0;
      gMoveTime[g] = 0;
      gLostTime[g] = 0;
   }
   return true;
}

// Loads a puzzle at the player's current terminal and prepares its typed-answer state.
void openTerminalPuzzle(char map[][COLS + 1], int playerRow, int playerCol, bool solved[], unsigned long long *seed, char words[][WORD_LEN], int wordCount, int *type, char *answer, char *prompt, char *cipher, int *hash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *state) {
   char t = map[playerRow][playerCol];
   if (t < 'a' || t > 'd' || solved[t - 'a']) {
      return;
   }
   *type = randomRange(seed, 1, 4);
   generatePuzzle(*type, seed, words, wordCount, answer, prompt, cipher, hash, pin, logs, attackerIP);
   input[0] = '\0';
   feedback[0] = '\0';
   *trial = 0;
   *bruteActive = false;
   *bruteValue = 0;
   *state = 5;
}

// Handles a keyboard command while a security puzzle is open.
void handlePuzzleKey(sf::Keyboard::Key key, int *type, unsigned long long *seed, char words[][WORD_LEN], int wordCount, char *answer, char *prompt, char *cipher, int *hash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *alarm, int *score, int *state, char map[][COLS + 1], int pr, int pc, bool solved[], int *opened, int level, int seconds, char *status) {
   if (key == sf::Keyboard::Escape) {
      *state = 4;
      return;
   }
   if (key == sf::Keyboard::Left && *type == 2) {
      (*trial)--;
      if (*trial < 0) {
         *trial = 25;
      }
      return;
   }
   if (key == sf::Keyboard::Right && *type == 2) {
      (*trial)++;
      if (*trial > 25) {
         *trial = 0;
      }
      return;
   }
   if (key == sf::Keyboard::F1 && *type == 3) {
      *bruteActive = true;
      *bruteValue = 0;
      return;
   }
   if (key == sf::Keyboard::F5) {
      (*type)++;
      if (*type > 4) {
         *type = 1;
      }
      generatePuzzle(*type, seed, words, wordCount, answer, prompt, cipher, hash, pin, logs, attackerIP);
      input[0] = '\0';
      feedback[0] = '\0';
      *bruteActive = false;
      *trial = 0;
      return;
   }
   if (key != sf::Keyboard::Enter) {
      return;
   }
   if (puzzleCorrect(input, answer)) {
      int before = *score;
      solveTerminal(map, pr, pc, solved, score, opened, status);
      char msg[96] = "TERMINAL ";
      int n = textLength(msg);
      msg[n++] = map[pr][pc];
      copyText(msg + n, " SOLVED (", 96 - n);
      n = textLength(msg);
      const char *label =
         *type == 1 ? "Hex Decode" : (*type == 2 ? "Caesar Cipher" : (*type == 3 ? "PIN Hash Crack" : "Log Analysis"));
      copyText(msg + n, label, 96 - n);
      n = textLength(msg);
      msg[n++] = ')';
      msg[n] = '\0';
      writeMissionLog("mission_log.txt", level, seconds, msg);
      *state = 4;
      (void)before;
   } else {
      *alarm += *type == 3 ? 5 : 10;
      if (*alarm > 100) {
         *alarm = 100;
      }
      copyText(feedback, "ACCESS DENIED", 64);
      if (*type == 3) {
         char num[16];
         intToText(simpleHash(input), num);
         int n = textLength(feedback);
         copyText(feedback + n, "  Guess hash: ", 64 - n);
         n = textLength(feedback);
         copyText(feedback + n, num, 64 - n);
      }
      char msg[64] = "WRONG ANSWER at terminal ";
      int n = textLength(msg);
      msg[n++] = map[pr][pc];
      msg[n] = '\0';
      writeMissionLog("mission_log.txt", level, seconds, msg);
      input[0] = '\0';
      if (*alarm >= 100) {
         *state = 8;
      }
   }
}

// Tries twenty consecutive PIN candidates per frame while the brute-force tool runs.
bool updateBruteForce(int *bruteValue, bool *bruteActive, int targetHash, char map[][COLS + 1], int pr, int pc, bool solved[], int *score, int *opened, char *status, int *state, int level, int seconds) {
   if (!*bruteActive) {
      return false;
   }
   for (int i = 0; i < 20; i++) {
      char pin[4] = {
         (char)('0' + *bruteValue / 100), (char)('0' + (*bruteValue / 10) % 10), (char)('0' + *bruteValue % 10), '\0'};
      if (simpleHash(pin) == targetHash) {
         *bruteActive = false;
         *score -= 50;
         if (*score < 0) {
            *score = 0;
         }
         solveTerminal(map, pr, pc, solved, score, opened, status);
         writeMissionLog("mission_log.txt", level, seconds, "BRUTE FORCE USED");
         writeMissionLog("mission_log.txt", level, seconds, "TERMINAL SOLVED USING BRUTE FORCE");
         *state = 4;
         return true;
      }
      (*bruteValue)++;
      if (*bruteValue > 999) {
         *bruteActive = false;
         break;
      }
   }
   return false;
}

// Processes one key in the main menu and updates selected menu item or screen.
void handleMenuKey(sf::Keyboard::Key key, int *selected, int *state) {
   if (key == sf::Keyboard::Up) {
      (*selected)--;
      if (*selected < 0) {
         *selected = 3;
      }
   } else if (key == sf::Keyboard::Down) {
      (*selected)++;
      if (*selected > 3) {
         *selected = 0;
      }
   } else if (key == sf::Keyboard::Enter) {
      if (*selected == 0) {
         *state = 1;
      } else if (*selected == 1) {
         *state = 2;
      } else if (*selected == 2) {
         *state = 3;
      } else {
         *state = 12;
      }
   }
}

// Applies the effects of a level completion and records its log entry.
void finishLevel(int level, int *score, int seconds, int *bonus, int *state) {
   *bonus = seconds < 300 ? 300 - seconds : 0;
   *score += 500 + *bonus;
   char msg[64] = "LEVEL ";
   int p = textLength(msg);
   intToText(level, msg + p);
   p = textLength(msg);
   copyText(msg + p, " COMPLETE score=", 64 - p);
   p = textLength(msg);
   intToText(*score, msg + p);
   writeMissionLog("mission_log.txt", level, seconds, msg);
   *state = level == 3 ? 9 : 7;
}

// Starts a new mission, seeds random puzzles, loads level one, and writes the log header.
void startMission(sf::Clock *programClock, unsigned long long *seed, const char *name, char map[][COLS + 1], int *level, int *pr, int *pc, int *startRow, int *startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], int *score, int *lives, int *alarm, int *chips, float *levelTime, int *seconds, int *opened, int *bonus, bool *completed, char *status, char *error, int *state) {
   *seed = (unsigned long long)programClock->getElapsedTime().asMicroseconds();
   *level = 1;
   *score = 0;
   *lives = 3;
   *alarm = 0;
   *chips = 0;
   *levelTime = 0;
   *seconds = 0;
   *opened = 0;
   *bonus = 0;
   *completed = false;
   copyText(status, "Mission started", 64);
   if (!loadGameLevel(*level, map, pr, pc, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, doors, chipTotal, solved, error)) {
      *state = 10;
      return;
   }
   *startRow = *pr;
   *startCol = *pc;
   char msg[64] = "===== NEW MISSION: ";
   int n = textLength(msg);
   copyText(msg + n, name, 64 - n);
   n = textLength(msg);
   copyText(msg + n, " =====", 64 - n);
   writeMissionLog("mission_log.txt", *level, 0, msg);
   writeMissionLog("mission_log.txt", *level, 0, "LEVEL 1 START");
   *state = 4;
}

// Reads all window events and routes text or key input to the active screen.
// Adds typed characters to the name or puzzle input.
void processTextEntry(const sf::Event &event, int *state, char *name, char *input) {
   if (*state == 1) {
      unsigned int u = event.text.unicode;
      if (u == 8) {
         int n = textLength(name);
         if (n > 0) {
            name[n - 1] = '\0';
         }
      } else if ((u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z') || (u >= '0' && u <= '9')) {
         appendTyped(name, NAME_LEN, u);
      }
   } else if (*state == 5) {
      if (event.text.unicode == 8) {
         int n = textLength(input);
         if (n > 0) {
            input[n - 1] = '\0';
         }
      } else {
         appendTyped(input, INPUT_LEN, event.text.unicode);
      }
   }
}

// Handles mouse actions on the main menu and ending screens.
void processMouseClick(sf::RenderWindow *window, const sf::Event &event, int *state, int *selected, char *name, int wordCount) {
   if (event.mouseButton.button != sf::Mouse::Left) {
      return;
   }
   if (*state == 8 || *state == 9) {
      *state = 0;
      return;
   }
   if (*state != 0) {
      return;
   }
   int x = event.mouseButton.x, y = event.mouseButton.y;
   for (int i = 0; i < 4; i++) {
      if (x >= 355 && x < 669 && y >= 246 + i * 58 && y < 294 + i * 58) {
         *selected = i;
         if (i == 0) {
            if (wordCount < 0) {
               *state = 10;
            } else {
               name[0] = '\0';
               *state = 1;
            }
         } else if (i == 1) {
            *state = 2;
         } else if (i == 2) {
            *state = 3;
         } else {
            window->close();
         }
         break;
      }
   }
}

// Loads the next level after the player confirms the level-complete screen.
void continueAfterLevel(sf::Keyboard::Key key, char map[][COLS + 1], int *level, int *alarm, int *chips, int *opened, float *levelTime, int *startRow, int *startCol, int *pr, int *pc, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], char *error, int *state) {
   if (key != sf::Keyboard::Enter) {
      return;
   }
   (*level)++;
   *alarm = 0;
   *chips = 0;
   *opened = 0;
   *levelTime = 0;
   if (loadGameLevel(*level, map, pr, pc, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, doors, chipTotal, solved, error)) {
      *startRow = *pr;
      *startCol = *pc;
      char msg[32] = "LEVEL ";
      int p = textLength(msg);
      intToText(*level, msg + p);
      p = textLength(msg);
      copyText(msg + p, " START", 32 - p);
      writeMissionLog("mission_log.txt", *level, 0, msg);
      *state = 4;
   } else {
      *state = 10;
   }
}

// Handles keyboard input for the active game screen.
void handleKeyEvent(sf::Keyboard::Key key, sf::RenderWindow *window, sf::Clock *programClock, unsigned long long *seed, int *state, int *selected, char *name, char words[][WORD_LEN], int wordCount, char names[][NAME_LEN], int scores[], int *scoreCount, char map[][COLS + 1], int *level, int *pr, int *pc, int *startRow, int *startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], int *score, int *lives, int *alarm, int *chips, float *levelTime, int *seconds, bool *completed, char *error, char *status, int *puzzleType, char *answer, char *prompt, char *cipher, int *targetHash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *opened, int *bonus) {
   switch (*state) {
   case 0:
      if (key == sf::Keyboard::Enter && *selected == 0) {
         if (wordCount < 0) {
            *state = 10;
         } else {
            name[0] = '\0';
            handleMenuKey(key, selected, state);
         }
      } else {
         handleMenuKey(key, selected, state);
      }
      break;
   case 1:
      if (key == sf::Keyboard::Escape) {
         *state = 0;
         name[0] = '\0';
      } else if (key == sf::Keyboard::Enter && textLength(name) > 0) {
         startMission(programClock, seed, name, map, level, pr, pc, startRow, startCol, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, doors, chipTotal, solved, score, lives, alarm, chips, levelTime, seconds, opened, bonus, completed, status, error, state);
      }
      break;
   case 2:
   case 3:
      if (key == sf::Keyboard::Escape) {
         *state = 0;
      }
      break;
   case 4:
      if (key == sf::Keyboard::P) {
         *state = 6;
      } else if (key == sf::Keyboard::E) {
         openTerminalPuzzle(map, *pr, *pc, solved, seed, words, wordCount, puzzleType, answer, prompt, cipher, targetHash, pin, logs, attackerIP, input, feedback, trial, bruteActive, bruteValue, state);
      }
      break;
   case 5:
      handlePuzzleKey(key, puzzleType, seed, words, wordCount, answer, prompt, cipher, targetHash, pin, logs, attackerIP, input, feedback, trial, bruteActive, bruteValue, alarm, score, state, map, *pr, *pc, solved, opened, *level, (int)*levelTime, status);
      break;
   case 6:
      if (key == sf::Keyboard::P) {
         *state = 4;
      } else if (key == sf::Keyboard::Escape) {
         *state = 0;
      }
      break;
   case 7:
      continueAfterLevel(key, map, level, alarm, chips, opened, levelTime, startRow, startCol, pr, pc, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, doors, chipTotal, solved, error, state);
      break;
   case 8:
   case 9:
      if (key == sf::Keyboard::Enter || key == sf::Keyboard::Escape) {
         *state = 0;
      }
      break;
   case 10:
      if (key == sf::Keyboard::Enter) {
         *state = 0;
      }
      break;
   case 12:
      window->close();
      break;
   default:
      break;
   }
}

// Reads window events and sends mouse, text, and key input to helpers.
void processEvents(sf::RenderWindow *window, sf::Clock *programClock, unsigned long long *seed, int *state, int *selected, char *name, char words[][WORD_LEN], int wordCount, char names[][NAME_LEN], int scores[], int *scoreCount, char map[][COLS + 1], int *level, int *pr, int *pc, int *startRow, int *startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int *guardCount, int *doors, int *chipTotal, bool solved[], int *score, int *lives, int *alarm, int *chips, float *levelTime, int *seconds, bool *completed, char *error, char *status, int *puzzleType, char *answer, char *prompt, char *cipher, int *targetHash, int *pin, char logs[][48], char *attackerIP, char *input, char *feedback, int *trial, bool *bruteActive, int *bruteValue, int *opened, int *bonus) {
   sf::Event event;
   while (window->pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
         window->close();
         continue;
      }
      if (event.type == sf::Event::MouseButtonPressed) {
         processMouseClick(window, event, state, selected, name, wordCount);
         continue;
      }
      if (event.type == sf::Event::TextEntered) {
         processTextEntry(event, state, name, input);
         continue;
      }
      if (event.type != sf::Event::KeyPressed) {
         continue;
      }
      handleKeyEvent(event.key.code, window, programClock, seed, state, selected, name, words, wordCount, names, scores, scoreCount, map, level, pr, pc, startRow, startCol, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, doors, chipTotal, solved, score, lives, alarm, chips, levelTime, seconds, completed, error, status, puzzleType, answer, prompt, cipher, targetHash, pin, logs, attackerIP, input, feedback, trial, bruteActive, bruteValue, opened, bonus);
   }
}

// Advances gameplay timers, input repeat, guard AI, catches, and mission outcomes.
void updateGameFrame(char map[][COLS + 1], int *state, int *pr, int *pc, int startRow, int startCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int guardCount, float dt, float *moveTimer, float *decayTimer, float *levelTime, float *caughtTimer, int level, int *seconds, int *alarm, int *lives, int *score, int *chips, int *chipTotal, int *bonus, int *doors, int *opened, bool solved[], bool *completed, bool *spotted, int *catchGuard, char *status, int *puzzleType, int targetHash, int *bruteValue, bool *bruteActive) {
   switch (*state) {
   case 11:
      *caughtTimer += dt;
      if (*caughtTimer >= 2.0f) {
         if (*lives <= 0) {
            *state = 8;
         } else {
            *state = 4;
         }
         *caughtTimer = 0;
      }
      return;
   case 5:
      updateBruteForce(bruteValue, bruteActive, targetHash, map, *pr, *pc, solved, score, opened, status, state, level, *seconds);
      return;
   case 4:
      break;
   default:
      return;
   }
   *levelTime += dt;
   *seconds = (int)*levelTime;
   *moveTimer += dt;
   if (*moveTimer >= 0.15f) {
      int dr = 0, dc = 0;
      if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
         dr = -1;
      } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
         dr = 1;
      } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
         dc = -1;
      } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
         dc = 1;
      }
      if (dr != 0 || dc != 0) {
         movePlayer(map, pr, pc, dr, dc, score, chips, completed, status);
         *moveTimer = 0;
         int playerCatch = caughtByGuard(*pr, *pc, gRow, gCol, guardCount);
         if (playerCatch >= 0) {
            resetCaught(pr, pc, startRow, startCol, gRow, gCol, gDir, gState, gMoveTime, gLostTime, gStartRow, gStartCol, guardCount, lives, score, status);
            char msg[48] = "CAUGHT by guard ";
            int n = textLength(msg);
            intToText(playerCatch + 1, msg + n);
            writeMissionLog("mission_log.txt", level, *seconds, msg);
            *state = 11;
            *caughtTimer = 0;
            *completed = false;
            return;
         }
      }
   }
   updateGuards(map, *pr, *pc, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, dt, level, *seconds, alarm, decayTimer, spotted);
   *catchGuard = caughtByGuard(*pr, *pc, gRow, gCol, guardCount);
   if (*catchGuard >= 0) {
      int g = *catchGuard;
      resetCaught(pr, pc, startRow, startCol, gRow, gCol, gDir, gState, gMoveTime, gLostTime, gStartRow, gStartCol, guardCount, lives, score, status);
      char msg[48] = "CAUGHT by guard ";
      int n = textLength(msg);
      intToText(g + 1, msg + n);
      writeMissionLog("mission_log.txt", level, *seconds, msg);
      *state = 11;
      *caughtTimer = 0;
      *completed = false;
   }
   if (*completed && *state == 4) {
      finishLevel(level, score, *seconds, bonus, state);
      *completed = false;
   }
   if (*alarm >= 100) {
      *state = 8;
   } else if (*lives <= 0 && *state != 11) {
      *state = 8;
   }
   (void)doors;
}

// Draws the instructions and tile legend.
void drawInstructionsScreen(sf::RenderWindow *w, sf::Font *font) {

   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, "INSTRUCTIONS", 310, 48, 36, sf::Color(80, 215, 235));
   drawText(w, font, "Goal: solve terminal puzzles, open numbered doors, reach E.", 120, 105, 18, sf::Color::White);
   drawText(w, font, "Arrows: move    E: use terminal    P: pause", 120, 145, 18, sf::Color(255, 210, 85));
   drawRect(w, 120, 210, 34, 34, sf::Color(65, 76, 92));
   drawText(w, font, "#", 130, 212, 20, sf::Color::White);
   drawText(w, font, "Wall", 112, 251, 14, sf::Color::White);
   drawRect(w, 230, 210, 34, 34, sf::Color(30, 39, 52));
   drawText(w, font, "Floor", 220, 251, 14, sf::Color::White);
   drawRect(w, 340, 210, 34, 34, sf::Color(220, 125, 42));
   drawText(w, font, "1", 350, 213, 20, sf::Color::White);
   drawText(w, font, "Door", 333, 251, 14, sf::Color::White);
   drawRect(w, 450, 210, 34, 34, sf::Color(190, 65, 70));
   drawText(w, font, "a", 460, 213, 20, sf::Color::White);
   drawText(w, font, "Terminal", 440, 251, 14, sf::Color::White);
   drawRect(w, 560, 210, 34, 34, sf::Color(55, 165, 200));
   drawText(w, font, "E", 570, 213, 20, sf::Color::White);
   drawText(w, font, "Server", 553, 251, 14, sf::Color::White);
   sf::CircleShape chipSample(11, 4);
   chipSample.setPosition(675, 216);
   chipSample.setFillColor(sf::Color(255, 215, 55));
   w->draw(chipSample);
   drawText(w, font, "Chip X", 660, 251, 14, sf::Color::White);
   sf::CircleShape guardSample(11);
   guardSample.setPosition(790, 216);
   guardSample.setFillColor(sf::Color::White);
   w->draw(guardSample);
   drawText(w, font, "Guard H/V", 770, 251, 14, sf::Color::White);
   drawText(w, font, "Avoid guard vision. A chase raises the alarm; a catch costs a life.", 120, 330, 17, sf::Color::White);
   drawText(w, font, "Puzzle: type answer, Enter submits, F5 changes puzzle, Esc closes.", 120, 370, 17, sf::Color::White);
   drawText(w, font, "Esc: return to menu", 120, 520, 17, sf::Color(190, 200, 215));
   w->display();
}

// Draws the active state, including overlays and game end statistics.
void drawCurrentScreen(sf::RenderWindow *w, sf::Font *font, int state, int selected, const char *name, char names[][NAME_LEN], int scores[], int scoreCount, char map[][COLS + 1], int pr, int pc, int gr[], int gc[], int gs[], int fr[], int fc[], int guardCount, int level, int score, int lives, int alarm, int seconds, int doors, int opened, int chips, int chipTotal, const char *status, bool solved[], int puzzleType, const char *prompt, const char *cipher, char logs[][48], const char *input, int trial, const char *feedback, int bruteValue, int bruteHash, bool bruteActive, int bonus, const char *error, bool newHighScore, bool cursorOn) {
   char line[96], num[16];
   intToText(score, num);
   copyText(line, "Final score: ", 96);
   int p = textLength(line);
   copyText(line + p, num, 96 - p);
   switch (state) {
   case 0:
      drawMenu(w, font, selected);
      break;
   case 1:
      drawNameEntry(w, font, name);
      break;
   case 2:
      drawInstructionsScreen(w, font);
      break;
   case 3:
      drawHighScores(w, font, names, scores, scoreCount);
      break;
   case 4:
   case 5:
   case 6:
   case 11:
      drawGame(w, font, map, pr, pc, gr, gc, gs, fr, fc, guardCount, level, name, score, lives, alarm, seconds, doors, opened, chips, chipTotal, status, solved);
      if (state == 5) {
         drawRect(w, 0, 0, WIN_W, WIN_H, sf::Color(0, 0, 0, 130));
         drawPuzzle(w, font, puzzleType, prompt, cipher, logs, input, trial, feedback, bruteValue, bruteHash, bruteActive, cursorOn);
      } else if (state == 6) {
         drawRect(w, 0, 0, WIN_W, WIN_H, sf::Color(0, 0, 0, 150));
         drawRect(w, 245, 220, 500, 150, sf::Color(12, 15, 25, 230));
         drawText(w, font, "PAUSED", 410, 250, 36, sf::Color(255, 210, 85));
         drawText(w, font, "P: resume  Esc: menu", 350, 310, 18, sf::Color::White);
         w->display();
      } else if (state == 11) {
         drawRect(w, 280, 235, 250, 110, sf::Color(45, 12, 20, 230));
         drawText(w, font, "CAUGHT!", 335, 262, 34, sf::Color(255, 95, 95));
         w->display();
      } else {
         w->display();
      }
      break;
   case 7:
      drawLevelComplete(w, font, level, seconds, chips, chipTotal, bonus, score);
      break;
   case 8:
      drawEndScreen(w, font, "GAME OVER", alarm >= 100 ? "Mission failed: alarm reached 100." : "Mission failed: no lives remain.", line, newHighScore);
      break;
   case 9:
      drawEndScreen(w, font, "VICTORY", "You reached the server room on all three levels.", line, newHighScore);
      break;
   case 10:
      drawMessageScreen(w, font, "FILE OR LEVEL ERROR", error, "Enter: return to menu");
      break;
   case 12:
      w->close();
      break;
   }
}

// Draws a game ending and marks a qualifying new high score.
void drawEndScreen(sf::RenderWindow *w, sf::Font *font, const char *title, const char *reason, const char *score, bool newHighScore) {
   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, title, 300, 130, 42, sf::Color(80, 215, 235));
   drawText(w, font, reason, 230, 245, 20, sf::Color::White);
   drawText(w, font, score, 230, 300, 22, sf::Color(255, 210, 85));
   if (newHighScore) {
      drawText(w, font, "NEW HIGH SCORE!", 335, 370, 24, sf::Color(90, 225, 145));
   }
   drawText(w, font, "Enter or click: return to menu", 270, 510, 18, sf::Color(190, 200, 215));
   w->display();
}

// Generates the selected security puzzle and stores its answer and display content.
void generatePuzzle(int type, unsigned long long *seed, char words[][WORD_LEN], int wordCount, char *answer, char *prompt, char *cipher, int *targetHash, int *pinValue, char logs[][48], char *attackerIP) {
   answer[0] = '\0';
   prompt[0] = '\0';
   cipher[0] = '\0';
   *targetHash = 0;
   *pinValue = 0;
   if (type == 1) {
      const char *word = words[randomRange(seed, 0, wordCount - 1)];
      copyText(answer, word, INPUT_LEN);
      wordToHex(word, prompt);
   } else if (type == 2) {
      const char *word = words[randomRange(seed, 0, wordCount - 1)];
      copyText(answer, word, INPUT_LEN);
      int shift = randomRange(seed, 1, 25);
      caesarShift(word, shift, cipher);
      copyText(prompt, cipher, 128);
   } else if (type == 3) {
      *pinValue = randomRange(seed, 0, 999);
      char pinText[4] = {
         (char)('0' + *pinValue / 100), (char)('0' + (*pinValue / 10) % 10), (char)('0' + *pinValue % 10), '\0'};
      copyText(answer, pinText, INPUT_LEN);
      *targetHash = simpleHash(pinText);
      char number[16], first[2] = {(char)('0' + *pinValue / 100), '\0'}, last[2] = {(char)('0' + *pinValue % 10), '\0'};
      intToText(*targetHash, number);
      copyText(prompt, "Hash: ", 64);
      int n = textLength(prompt);
      copyText(prompt + n, number, 64 - n);
      n = textLength(prompt);
      copyText(prompt + n, "  First/last: ", 64 - n);
      n = textLength(prompt);
      copyText(prompt + n, first, 64 - n);
      n = textLength(prompt);
      prompt[n++] = '/';
      prompt[n] = '\0';
      copyText(prompt + n, last, 64 - n);
   } else {
      generateLogPuzzle(logs, attackerIP, seed);
      copyText(answer, attackerIP, INPUT_LEN);
      copyText(prompt, "Find the IP that failed three times.", 128);
   }
}

// Draws puzzle clues, log lines, typed response, and the Caesar decoder trial.
void drawPuzzle(sf::RenderWindow *w, sf::Font *font, int type, const char *prompt, const char *cipher, char logs[][48], const char *input, int trial, const char *feedback, int bruteValue, int bruteHash, bool bruteActive, bool cursorOn) {
   drawRect(w, 64, 54, 672, 532, sf::Color(17, 23, 36, 245));
   drawRect(w, 64, 54, 672, 532, sf::Color(35, 110, 140));
   const char *title =
      type == 1 ? "HEX DECODE" : (type == 2 ? "CAESAR CIPHER" : (type == 3 ? "PIN HASH CRACK" : "LOG ANALYSIS"));
   drawText(w, font, title, 100, 75, 28, sf::Color(85, 220, 235));
   if (type == 1) {
      drawText(w, font, "Decode these ASCII hexadecimal bytes:", 100, 135, 18, sf::Color::White);
      drawText(w, font, prompt, 100, 177, 21, sf::Color(255, 210, 85));
   }
   if (type == 2) {
      drawText(w, font, "Ciphertext:", 100, 132, 17, sf::Color::White);
      drawText(w, font, cipher, 250, 132, 20, sf::Color(255, 210, 85));
      drawText(w, font, "Trial shift (Left/Right):", 100, 177, 17, sf::Color::White);
      char shift[16];
      intToText(trial, shift);
      drawText(w, font, shift, 350, 177, 18, sf::Color(255, 210, 85));
      char decoded[WORD_LEN];
      caesarShift(cipher, -trial, decoded);
      drawText(w, font, decoded, 100, 211, 21, sf::Color(110, 230, 145));
   }
   if (type == 3) {
      drawText(w, font, "Three digit PIN. Hint: first and last digits are shown.", 100, 135, 17, sf::Color::White);
      drawText(w, font, prompt, 100, 175, 21, sf::Color(255, 210, 85));
      if (bruteActive) {
         char line[64], n[16],
            guess[4] = {(char)('0' + bruteValue / 100),
                        (char)('0' + (bruteValue / 10) % 10),
                        (char)('0' + bruteValue % 10),
                        '\0'};
         intToText(bruteValue, n);
         copyText(line, "Trying: ", 64);
         int p = textLength(line);
         copyText(line + p, n, 64 - p);
         drawText(w, font, line, 100, 215, 18, sf::Color::White);
         makeLabel(line, "Hash: ", simpleHash(guess));
         drawText(w, font, line, 260, 215, 18, sf::Color(255, 210, 85));
      } else {
         drawText(w, font, "F1: run brute-force helper (-50 points)", 100, 215, 16, sf::Color(170, 185, 205));
      }
   }
   if (type == 4) {
      drawText(w, font, "Identify the IP with exactly three failed logins:", 100, 128, 17, sf::Color::White);
      for (int i = 0; i < 8; i++) {
         drawText(w, font, logs[i], 100, 158 + i * 27, 14, sf::Color(205, 220, 235));
      }
   }
   drawRect(w, 100, 418, 600, 42, sf::Color(42, 52, 69));
   drawText(w, font, input, 112, 426, 20, sf::Color::White);
   if (cursorOn) {
      drawText(w, font, "_", 112 + textLength(input) * 12, 426, 20, sf::Color::White);
   }
   drawText(w, font, feedback, 100, 474, 18, sf::Color(255, 105, 105));
   drawText(w, font, "Type answer Enter: submit Esc: close F5: next puzzle", 100, 535, 15, sf::Color(190, 200, 215));
   w->display();
}

// Returns whether a submitted puzzle answer exactly matches its generated answer.
bool puzzleCorrect(const char *input, const char *answer) {
   return sameText(input, answer);
}

// Moves the player one tile and updates chip and goal results through pointers.
void movePlayer(char map[][COLS + 1], int *row, int *col, int dr, int dc, int *score, int *chips, bool *completed, char *status) {
   int nr = *row + dr, nc = *col + dc;
   if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) {
      return;
   }
   char tile = map[nr][nc];
   if (tile == '#' || tile == 'C' || (tile >= '1' && tile <= '4')) {
      return;
   }
   *row = nr;
   *col = nc;
   if (tile == 'X') {
      map[nr][nc] = '.';
      *score += 50;
      (*chips)++;
      copyText(status, "Data chip collected (+50)", 64);
   }
   if (tile == 'E') {
      *completed = true;
   }
}

// Records a guard spotting the player and raises the alarm.
void markGuardSpotted(int g, int level, int seconds, int *alarm, bool *spotted, int gState[], float gLostTime[]) {
   gState[g] = 1;
   gLostTime[g] = 0;
   *alarm += 20;
   *spotted = true;
   char msg[48] = "SPOTTED by guard ";
   int p = textLength(msg);
   intToText(g + 1, msg + p);
   writeMissionLog("mission_log.txt", level, seconds, msg);
}

// Updates one guard's vision, state changes, and movement.
void updateOneGuard(char map[][COLS + 1], int playerRow, int playerCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int g, float dt, int level, int seconds, int *alarm, bool *spotted, bool *chasing) {

   bool sees = canSeePlayer(map, gRow[g], gCol[g], gFaceRow[g], gFaceCol[g], playerRow, playerCol);
   if (sees && gState[g] != 1) {
      markGuardSpotted(g, level, seconds, alarm, spotted, gState, gLostTime);
   }
   if (gState[g] == 1) {
      *chasing = true;
      if (sees) {
         gLostTime[g] = 0;
      } else {
         gLostTime[g] += dt;
      }
      if (gLostTime[g] >= 5.0f) {
         gState[g] = 2;
         gLostTime[g] = 0;
      }
   }
   gMoveTime[g] += dt;
   float interval = 0.5f;
   switch (gState[g]) {
   case 0:
      interval = 0.5f;
      break;
   case 1:
      interval = 0.3f;
      break;
   case 2:
      interval = 0.4f;
      break;
   }
   if (gMoveTime[g] >= interval) {
      gMoveTime[g] -= interval;
      switch (gState[g]) {
      case 0: {
         int nr = gRow[g] + (gAxis[g] == 1 ? gDir[g] : 0), nc = gCol[g] + (gAxis[g] == 0 ? gDir[g] : 0);
         if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS || isBlockedForGuard(map[nr][nc])) {
            gDir[g] = -gDir[g];
         } else {
            gFaceRow[g] = gAxis[g] == 1 ? gDir[g] : 0;
            gFaceCol[g] = gAxis[g] == 0 ? gDir[g] : 0;
            gRow[g] = nr;
            gCol[g] = nc;
         }
         break;
      }
      case 1:
      case 2: {
         int tr = gState[g] == 1 ? playerRow : gStartRow[g], tc = gState[g] == 1 ? playerCol : gStartCol[g], nr, nc;
         if (bfsNextStep(map, gRow[g], gCol[g], tr, tc, &nr, &nc)) {
            gFaceRow[g] = nr - gRow[g];
            gFaceCol[g] = nc - gCol[g];
            gRow[g] = nr;
            gCol[g] = nc;
         }
         if (gState[g] == 2 && gRow[g] == gStartRow[g] && gCol[g] == gStartCol[g]) {
            gState[g] = 0;
            gDir[g] = 1;
         }
         break;
      }
      }
   }
   if (gState[g] == 1) {
      *chasing = true;
   }
}

// Updates every guard and decays alarm when no guard is chasing.
void updateGuards(char map[][COLS + 1], int playerRow, int playerCol, int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[], int gFaceRow[], int gFaceCol[], int gState[], float gMoveTime[], float gLostTime[], int guardCount, float dt, int level, int seconds, int *alarm, float *decayTime, bool *spotted) {
   bool chasing = false;
   *spotted = false;
   for (int g = 0; g < guardCount; g++) {
      updateOneGuard(map, playerRow, playerCol, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, g, dt, level, seconds, alarm, spotted, &chasing);
   }
   if (chasing) {
      *decayTime = 0;
   } else {
      *decayTime += dt;
      if (*decayTime >= 1.0f) {
         *alarm -= 2;
         if (*alarm < 0) {
            *alarm = 0;
         }
         *decayTime -= 1.0f;
      }
   }
   if (*alarm > 100) {
      *alarm = 100;
   }
}

// Resets the player and all guards after a catch and applies the penalty.
void resetCaught(int *playerRow, int *playerCol, int startRow, int startCol, int gRow[], int gCol[], int gDir[], int gState[], float gMoveTime[], float gLostTime[], int gStartRow[], int gStartCol[], int guardCount, int *lives, int *score, char *status) {
   *playerRow = startRow;
   *playerCol = startCol;
   (*lives)--;
   *score -= 100;
   if (*score < 0) {
      *score = 0;
   }
   copyText(status, "CAUGHT!", 64);
   for (int g = 0; g < guardCount; g++) {
      gRow[g] = gStartRow[g];
      gCol[g] = gStartCol[g];
      gDir[g] = 1;
      gState[g] = 0;
      gMoveTime[g] = 0;
      gLostTime[g] = 0;
   }
}

// Returns whether the current player's tile is occupied by a guard.
int caughtByGuard(int playerRow, int playerCol, int gRow[], int gCol[], int guardCount) {
   for (int g = 0; g < guardCount; g++) {
      if (playerRow == gRow[g] && playerCol == gCol[g]) {
         return g;
      }
   }
   return -1;
}

// Converts an allowed typed character to uppercase and appends it if space remains.
void appendTyped(char *input, int capacity, unsigned int unicode) {
   char ch = (char)unicode;
   if (ch >= 'a' && ch <= 'z') {
      ch = (char)(ch - 'a' + 'A');
   }
   if ((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '.') {
      int n = textLength(input);
      if (n < capacity - 1) {
         input[n] = ch;
         input[n + 1] = '\0';
      }
   }
}

// Updates the highest score table and writes it back to disk.
void recordScore(char names[][NAME_LEN], int scores[], int *count, const char *name, int score) {
   insertHighScore(names, scores, count, name, score);
   saveHighScores("scores.txt", names, scores, *count);
}

// Displays the high-score list with names and points.
void drawHighScores(sf::RenderWindow *w, sf::Font *font, char names[][NAME_LEN], int scores[], int count) {
   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, "HIGH SCORES", 330, 95, 38, sf::Color(80, 215, 235));
   for (int i = 0; i < count; i++) {
      char line[64], scoreText[16];
      intToText(scores[i], scoreText);
      copyText(line, names[i], 64);
      int p = textLength(line);
      line[p++] = ' ';
      line[p++] = ' ';
      copyText(line + p, scoreText, 64 - p);
      drawText(w, font, line, 300, 190 + i * 48, 23, sf::Color::White);
   }
   drawText(w, font, "Esc: back", 440, 550, 18, sf::Color(255, 205, 85));
   w->display();
}

// Draws the name entry screen and current player name.
void drawNameEntry(sf::RenderWindow *w, sf::Font *font, const char *name) {
   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, "OPERATOR NAME", 300, 175, 38, sf::Color(80, 215, 235));
   drawRect(w, 265, 270, 494, 54, sf::Color(40, 50, 67));
   drawText(w, font, name, 282, 280, 25, sf::Color::White);
   drawText(w, font, "1-15 letters or digits. Enter: continue", 240, 370, 18, sf::Color(255, 205, 85));
   w->display();
}

// Explains whether a level file is missing, malformed, short, or has extra rows.
void explainLevelFile(const char *fileName, char *error) {
   ifstream in(fileName);
   if (!in.is_open()) {
      copyText(error, "Missing level file", 80);
      return;
   }
   char row[COLS + 2];
   int number = 0;
   while (in.getline(row, COLS + 2)) {
      number++;
      int length = textLength(row);
      if (length != COLS) {
         copyText(error, "Row ", 80);
         int p = textLength(error);
         intToText(number, error + p);
         p = textLength(error);
         copyText(error + p, " has ", 80 - p);
         p = textLength(error);
         intToText(length, error + p);
         p = textLength(error);
         copyText(error + p, " characters", 80 - p);
         return;
      }
      if (number == ROWS) {
         break;
      }
   }
   if (number < ROWS) {
      copyText(error, "Level file has fewer than 20 rows", 80);
      return;
   }
   if (in.getline(row, COLS + 2)) {
      copyText(error, "Level file has more than 20 rows", 80);
      return;
   }
   copyText(error, "Could not read level file", 80);
}

// Draws level results, including level time, chips, bonus, and cumulative score.
void drawLevelComplete(sf::RenderWindow *w, sf::Font *font, int level, int seconds, int chips, int totalChips, int bonus, int score) {
   char line[80], n[16];
   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, "LEVEL COMPLETE", 300, 105, 38, sf::Color(80, 215, 235));
   makeLabel(line, "Level: ", level);
   drawText(w, font, line, 300, 190, 21, sf::Color::White);
   copyText(line, "Time: ", 80);
   int p = textLength(line);
   if (seconds / 60 < 10) {
      line[p++] = '0';
   }
   intToText(seconds / 60, line + p);
   p = textLength(line);
   line[p++] = ':';
   if (seconds % 60 < 10) {
      line[p++] = '0';
   }
   intToText(seconds % 60, line + p);
   drawText(w, font, line, 300, 235, 21, sf::Color::White);
   makeLabel(line, "Chips: ", chips);
   p = textLength(line);
   line[p++] = '/';
   intToText(totalChips, line + p);
   drawText(w, font, line, 300, 280, 21, sf::Color::White);
   makeLabel(line, "Time bonus: ", bonus);
   drawText(w, font, line, 300, 325, 21, sf::Color::White);
   intToText(score, n);
   copyText(line, "Total score: ", 80);
   p = textLength(line);
   copyText(line + p, n, 80 - p);
   drawText(w, font, line, 300, 370, 21, sf::Color(255, 210, 85));
   drawText(w, font, "Enter: continue", 300, 500, 18, sf::Color(190, 200, 215));
   w->display();
}

// Opens the specified terminal's matching door and awards its puzzle points.
void solveTerminal(char map[][COLS + 1], int terminalRow, int terminalCol, bool solved[], int *score, int *openDoors, char *status) {
   int index = map[terminalRow][terminalCol] - 'a';
   if (index < 0 || index > 3 || solved[index]) {
      return;
   }
   solved[index] = true;
   char door = (char)('1' + index);
   for (int r = 0; r < ROWS; r++) {
      for (int c = 0; c < COLS; c++) {
         if (map[r][c] == door) {
            map[r][c] = '.';
         }
      }
   }
   *score += 100;
   (*openDoors)++;
   char line[48] = "Door ";
   int p = textLength(line);
   line[p++] = (char)('1' + index);
   line[p++] = ' ';
   line[p++] = 'o';
   line[p++] = 'p';
   line[p++] = 'e';
   line[p++] = 'n';
   line[p++] = 'e';
   line[p++] = 'd';
   line[p++] = '!';
   line[p] = '\0';
   copyText(status, line, 64);
}

// Returns the next value in the required deterministic pseudo-random sequence.
unsigned long long nextRandom(unsigned long long *seed) {
   *seed = (*seed * 1103515245ULL + 12345ULL) % 2147483648ULL;
   return *seed;
}

// Returns a pseudo-random integer from min through max, inclusive.
int randomRange(unsigned long long *seed, int min, int max) {
   return min + (int)((nextRandom(seed) / 65536ULL) % (unsigned long long)(max - min + 1));
}

// Counts a zero-terminated string by walking its characters with a pointer.
int textLength(const char *text) {
   int n = 0;
   const char *p = text;
   while (*p != '\0') {
      n++;
      p++;
   }
   return n;
}

// Copies text with pointers and always writes a terminator within capacity.
void copyText(char *out, const char *in, int capacity) {
   int i = 0;
   if (capacity <= 0) {
      return;
   }
   while (*in != '\0' && i < capacity - 1) {
      *out++ = *in++;
      i++;
   }
   *out = '\0';
}

// Compares two zero-terminated strings without a string library.
bool sameText(const char *a, const char *b) {
   while (*a != '\0' && *a == *b) {
      a++;
      b++;
   }
   return *a == *b;
}

// Converts a nonnegative integer to decimal characters in out.
void intToText(int value, char *out) {
   char digits[12];
   int n = 0;
   int pos = 0;
   if (value < 0) {
      out[pos++] = '-';
      value = -value;
   }
   if (value == 0) {
      digits[n++] = '0';
   }
   while (value > 0) {
      digits[n++] = (char)('0' + value % 10);
      value /= 10;
   }
   while (n > 0) {
      out[pos++] = digits[--n];
   }
   out[pos] = '\0';
}

// Builds a label followed by a number in a caller-owned character array.
void makeLabel(char *out, const char *label, int value) {
   char *p = out;
   while (*label != '\0') {
      *p++ = *label++;
   }
   intToText(value, p);
}

// Loads the requested system font or the bundled project font.
bool loadFont(sf::Font *font) {
   if (font->loadFromFile("font.ttf")) {
      return true;
   }
   if (font->loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
      return true;
   }
   return false;
}

// Reads one 20-row map, rejecting missing, long, short, or extra rows.
bool loadLevel(const char *fileName, char map[][COLS + 1]) {
   ifstream in(fileName);
   if (!in.is_open()) {
      return false;
   }
   char row[COLS + 2];
   for (int r = 0; r < ROWS; r++) {
      if (!in.getline(row, COLS + 2)) {
         return false;
      }
      if (textLength(row) != COLS) {
         return false;
      }
      for (int c = 0; c < COLS; c++) {
         map[r][c] = row[c];
      }
      map[r][COLS] = '\0';
   }
   if (in.getline(row, COLS + 2)) {
      return false;
   }
   return true;
}

// Checks map dimensions' contents, borders, start/goal, pairs, and guards.
bool validateLevel(char map[][COLS + 1], char *errorMessage) {
   int starts = 0, goals = 0, guards = 0, doors[4] = {0, 0, 0, 0}, terms[4] = {0, 0, 0, 0};
   for (int r = 0; r < ROWS; r++) {
      for (int c = 0; c < COLS; c++) {
         char t = map[r][c];
         if (t != '#' && t != '.' && t != 'P' && t != 'E' && t != '1' && t != '2' && t != '3' && t != '4' && t != 'a' && t != 'b' && t != 'c' && t != 'd' && t != 'H' && t != 'V' && t != 'X' && t != 'C') {
            copyText(errorMessage, "Invalid tile character", 80);
            return false;
         }
         if ((r == 0 || r == ROWS - 1 || c == 0 || c == COLS - 1) && t != '#') {
            copyText(errorMessage, "Map border must be walls", 80);
            return false;
         }
         if (t == 'P') {
            starts++;
         }
         if (t == 'E') {
            goals++;
         }
         if (t == 'H' || t == 'V') {
            guards++;
         }
         if (t >= '1' && t <= '4') {
            doors[t - '1']++;
         }
         if (t >= 'a' && t <= 'd') {
            terms[t - 'a']++;
         }
      }
   }
   if (starts != 1 || goals != 1) {
      copyText(errorMessage, "Need exactly one P and one E", 80);
      return false;
   }
   int doorCount = 0;
   for (int i = 0; i < 4; i++) {
      if (doors[i] != terms[i]) {
         copyText(errorMessage, "Door and terminal pairs do not match", 80);
         return false;
      }
      if (doors[i] > 1 || terms[i] > 1) {
         copyText(errorMessage, "Door and terminal must be unique", 80);
         return false;
      }
      doorCount += doors[i];
   }
   if (doorCount < 1 || guards < 1 || guards > MAX_GUARDS) {
      copyText(errorMessage, "Invalid door or guard count", 80);
      return false;
   }
   errorMessage[0] = '\0';
   return true;
}

// Reads 10 to 50 uppercase puzzle words; returns -1 on a file or format error.
int loadWords(const char *fileName, char words[][WORD_LEN]) {
   ifstream in(fileName);
   int count = 0;
   if (!in.is_open() || !(in >> count) || count < 10 || count > MAX_WORDS) {
      return -1;
   }
   char ignored[WORD_LEN];
   in.getline(ignored, WORD_LEN);
   for (int i = 0; i < count; i++) {
      if (!in.getline(words[i], WORD_LEN)) {
         return -1;
      }
      int n = textLength(words[i]);
      if (n < 3 || n > 12) {
         return -1;
      }
      for (int j = 0; j < n; j++) {
         if (words[i][j] < 'A' || words[i][j] > 'Z') {
            return -1;
         }
      }
   }
   return count;
}

// Loads the existing high score rows, or returns zero for a missing file.
int loadHighScores(const char *fileName, char names[][NAME_LEN], int scores[]) {
   ifstream in(fileName);
   int count = 0;
   char row[64], safeName[NAME_LEN];
   if (!in.is_open()) {
      return 0;
   }
   while (count < MAX_SCORES && in.getline(row, 64)) {
      int p = 0, n = 0, value = 0;
      bool valid = true;
      while (row[p] != '\0' && row[p] != ' ') {
         char ch = row[p++];
         if (!((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) || n >= NAME_LEN - 1) {
            valid = false;
         }
         if (n < NAME_LEN - 1) {
            safeName[n++] = ch;
         }
      }
      safeName[n] = '\0';
      while (row[p] == ' ') {
         p++;
      }
      if (n == 0 || row[p] < '0' || row[p] > '9') {
         valid = false;
      }
      while (row[p] >= '0' && row[p] <= '9') {
         value = value * 10 + (row[p] - '0');
         p++;
      }
      while (row[p] == ' ') {
         p++;
      }
      if (row[p] != '\0') {
         valid = false;
      }
      if (valid) {
         insertHighScore(names, scores, &count, safeName, value);
      }
   }
   return count;
}

// Inserts a score in descending order and retains no more than five entries.
void insertHighScore(char names[][NAME_LEN], int scores[], int *count, const char *newName, int newScore) {
   int pos = 0;
   while (pos < *count && scores[pos] >= newScore) {
      pos++;
   }
   if (pos >= MAX_SCORES) {
      return;
   }
   int end = *count < MAX_SCORES ? *count : MAX_SCORES - 1;
   for (int i = end; i > pos; i--) {
      scores[i] = scores[i - 1];
      copyText(names[i], names[i - 1], NAME_LEN);
   }
   scores[pos] = newScore;
   copyText(names[pos], newName, NAME_LEN);
   if (*count < MAX_SCORES) {
      (*count)++;
   }
}

// Rewrites the top score table in descending order.
void saveHighScores(const char *fileName, char names[][NAME_LEN], int scores[], int count) {
   ofstream out(fileName);
   for (int i = 0; i < count; i++) {
      out << names[i] << ' ' << scores[i] << '\n';
   }
}

// Appends a timestamped mission event to the mission log.
void writeMissionLog(const char *fileName, int level, int seconds, const char *message) {
   ofstream out(fileName, ios::app);
   if (!out.is_open()) {
      return;
   }
   out << "[L" << level << ' ';
   if (seconds / 60 < 10) {
      out << '0';
   }
   out << seconds / 60 << ':';
   if (seconds % 60 < 10) {
      out << '0';
   }
   out << seconds % 60 << "] " << message << '\n';
}

// Finds the first requested tile and returns its coordinates through pointers.
bool findTile(char map[][COLS + 1], char target, int *row, int *col) {
   for (int r = 0; r < ROWS; r++) {
      for (int c = 0; c < COLS; c++) {
         if (map[r][c] == target) {
            *row = r;
            *col = c;
            return true;
         }
      }
   }
   return false;
}

// Extracts patrol guards into the required parallel arrays and clears map markers.
int initGuards(char map[][COLS + 1], int gRow[], int gCol[], int gStartRow[], int gStartCol[], int gAxis[], int gDir[]) {
   int count = 0;
   for (int r = 0; r < ROWS; r++) {
      for (int c = 0; c < COLS; c++) {
         if ((map[r][c] == 'H' || map[r][c] == 'V') && count < MAX_GUARDS) {
            gRow[count] = gStartRow[count] = r;
            gCol[count] = gStartCol[count] = c;
            gAxis[count] = map[r][c] == 'H' ? 0 : 1;
            gDir[count] = 1;
            map[r][c] = '.';
            count++;
         }
      }
   }
   return count;
}

// Reports whether a tile blocks guard movement.
bool isBlockedForGuard(char tile) {
   return tile == '#' || (tile >= '1' && tile <= '4') || (tile >= 'a' && tile <= 'd') || tile == 'E' || tile == 'C';
}

// Checks adjacent sight and a six-tile unobstructed ray in the facing direction.
bool canSeePlayer(char map[][COLS + 1], int guardRow, int guardCol, int faceRow, int faceCol, int playerRow, int playerCol) {
   int dr = playerRow - guardRow, dc = playerCol - guardCol;
   if ((dr == 0 && (dc == 1 || dc == -1)) || (dc == 0 && (dr == 1 || dr == -1))) {
      return true;
   }
   if (!((dr == 0 && faceCol != 0 && dc * faceCol > 0) || (dc == 0 && faceRow != 0 && dr * faceRow > 0))) {
      return false;
   }
   int distance = dr != 0 ? dr * (dr > 0 ? 1 : -1) : dc * (dc > 0 ? 1 : -1);
   if (distance > VISION_RANGE) {
      return false;
   }
   for (int step = 1; step < distance; step++) {
      int r = guardRow + faceRow * step, c = guardCol + faceCol * step;
      if (map[r][c] == '#' || (map[r][c] >= '1' && map[r][c] <= '4') || map[r][c] == 'C') {
         return false;
      }
   }
   return true;
}

// Uses breadth-first search and returns the first step of a shortest path.
bool bfsNextStep(char map[][COLS + 1], int startRow, int startCol, int targetRow, int targetCol, int *nextRow, int *nextCol) {
   if (startRow == targetRow && startCol == targetCol) {
      return false;
   }
   const int total = ROWS * COLS;
   int *queue = new int[total];
   bool *seen = new bool[total];
   int *parent = new int[total];
   for (int i = 0; i < total; i++) {
      seen[i] = false;
      parent[i] = -1;
   }
   int start = startRow * COLS + startCol, target = targetRow * COLS + targetCol;
   int head = 0, tail = 0;
   queue[tail++] = start;
   seen[start] = true;
   int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
   while (head < tail && !seen[target]) {
      int at = queue[head++], r = at / COLS, c = at % COLS;
      for (int d = 0; d < 4; d++) {
         int nr = r + dr[d], nc = c + dc[d];
         if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) {
            continue;
         }
         int ni = nr * COLS + nc;
         if (!seen[ni] && (ni == target || !isBlockedForGuard(map[nr][nc]))) {
            seen[ni] = true;
            parent[ni] = at;
            queue[tail++] = ni;
         }
      }
   }
   bool found = seen[target];
   if (found) {
      int step = target;
      while (parent[step] != start && parent[step] >= 0) {
         step = parent[step];
      }
      if (parent[step] == start) {
         *nextRow = step / COLS;
         *nextCol = step % COLS;
      } else {
         found = false;
      }
   }
   delete[] queue;
   delete[] seen;
   delete[] parent;
   return found;
}

// Converts an uppercase word to space-separated uppercase hexadecimal bytes.
void wordToHex(const char *word, char *hexOut) {
   const char *digits = "0123456789ABCDEF";
   char *out = hexOut;
   while (*word != '\0') {
      unsigned char value = (unsigned char)*word++;
      *out++ = digits[value / 16];
      *out++ = digits[value % 16];
      if (*word != '\0') {
         *out++ = ' ';
      }
   }
   *out = '\0';
}

// Shifts uppercase letters by a signed Caesar offset, wrapping within A-Z.
void caesarShift(const char *input, int shift, char *output) {
   while (*input != '\0') {
      char ch = *input++;
      if (ch >= 'A' && ch <= 'Z') {
         int v = (ch - 'A' + shift) % 26;
         if (v < 0) {
            v += 26;
         }
         ch = (char)('A' + v);
      }
      *output++ = ch;
   }
   *output = '\0';
}

// Computes the required rolling hash for a zero-terminated string.
int simpleHash(const char *text) {
   int h = 7;
   for (const char *p = text; *p != '\0'; p++) {
      h = (h * 31 + *p) % 100003;
   }
   return h;
}

// Combines the time, login result, user, and IP into one log row.
void composeLoginLine(char *line, const char *time, const char *status, const char *user, const char *ip) {
   char *out = line;
   const char *parts[5] = {time, " LOGIN ", status, " user=", user};
   for (int k = 0; k < 5; k++) {
      while (*parts[k]) {
         *out++ = *parts[k]++;
      }
   }
   const char *ipLabel = " ip=";
   while (*ipLabel) {
      *out++ = *ipLabel++;
   }
   while (*ip) {
      *out++ = *ip++;
   }
   *out = '\0';
}

// Generates eight ordered login records with one attacker IP appearing three times.
void generateLogPuzzle(char logs[][48], char *attackerIP, unsigned long long *seed) {
   int x = randomRange(seed, 0, 9), y = randomRange(seed, 1, 254);
   char xs[4], ys[4];
   intToText(x, xs);
   intToText(y, ys);
   copyText(attackerIP, "10.0.", 16);
   int n = textLength(attackerIP);
   copyText(attackerIP + n, xs, 16 - n);
   n = textLength(attackerIP);
   attackerIP[n++] = '.';
   attackerIP[n] = '\0';
   copyText(attackerIP + n, ys, 16 - n);
   const char *users[5] = {"admin", "root", "guest", "alice", "bob"};
   int slots[3] = {1, 4, 7};
   char usedIPs[5][16];
   int usedCount = 0;
   for (int i = 0; i < 8; i++) {
      bool attack = i == slots[0] || i == slots[1] || i == slots[2];
      int xx = randomRange(seed, 0, 9), yy = randomRange(seed, 1, 254);
      char ip[16], a[4], b[4];
      intToText(xx, a);
      intToText(yy, b);
      copyText(ip, "10.0.", 16);
      int p = textLength(ip);
      copyText(ip + p, a, 16 - p);
      p = textLength(ip);
      ip[p++] = '.';
      ip[p] = '\0';
      copyText(ip + p, b, 16 - p);
      if (attack) {
         copyText(ip, attackerIP, 16);
      } else {
         bool duplicate = true;
         while (duplicate) {
            duplicate = sameText(ip, attackerIP);
            for (int j = 0; j < usedCount; j++) {
               if (sameText(ip, usedIPs[j])) {
                  duplicate = true;
               }
            }
            if (duplicate) {
               yy++;
               if (yy > 254) {
                  yy = 1;
                  xx = (xx + 1) % 10;
               }
               intToText(xx, a);
               intToText(yy, b);
               copyText(ip, "10.0.", 16);
               int p = textLength(ip);
               copyText(ip + p, a, 16 - p);
               p = textLength(ip);
               ip[p++] = '.';
               ip[p] = '\0';
               copyText(ip + p, b, 16 - p);
            }
         }
         copyText(usedIPs[usedCount++], ip, 16);
      }
      int mins = 10 + i, user = randomRange(seed, 0, 4);
      char time[6] = {'0', '9', ':', (char)('0' + mins / 10), (char)('0' + mins % 10), '\0'};
      const char *status = attack || randomRange(seed, 0, 1) == 0 ? "FAIL" : "OK";
      composeLoginLine(logs[i], time, status, users[user], ip);
   }
}

// Draws a filled rectangle at the requested screen position.
void drawRect(sf::RenderWindow *w, float x, float y, float width, float height, sf::Color color) {
   sf::RectangleShape shape(sf::Vector2f(width, height));
   shape.setPosition(x, y);
   shape.setFillColor(color);
   w->draw(shape);
}

// Draws a text line when a valid font has been loaded.
void drawText(sf::RenderWindow *w, sf::Font *font, const char *text, float x, float y, int size, sf::Color color) {
   if (!font) {
      return;
   }
   sf::Text label(text, *font, (unsigned int)size);
   label.setPosition(x, y);
   label.setFillColor(color);
   w->draw(label);
}

// Draws the current menu and highlights its selected entry.
void drawMenu(sf::RenderWindow *w, sf::Font *font, int selected) {
   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, "BREACH", 355, 105, 64, sf::Color(70, 210, 235));
   const char *items[4] = {"Start Game", "Instructions", "High Scores", "Exit"};
   for (int i = 0; i < 4; i++) {
      drawRect(w, 355, 246 + i * 58, 314, 48, i == selected ? sf::Color(45, 74, 96) : sf::Color(25, 34, 49));
      drawText(w, font, items[i], 410, 255 + i * 58, 26, i == selected ? sf::Color(255, 205, 85) : sf::Color::White);
   }
   drawText(w, font, "Use Up/Down + Enter or click", 355, 520, 18, sf::Color(190, 200, 215));
   drawText(w, font, "A stealth and security puzzle", 345, 570, 18, sf::Color(150, 170, 195));
   w->display();
}

// Draws a generic centered message screen with a title and two instruction lines.
void drawMessageScreen(sf::RenderWindow *w, sf::Font *font, const char *title, const char *line1, const char *line2) {
   w->clear(sf::Color(13, 18, 30));
   drawText(w, font, title, 160, 155, 42, sf::Color(70, 210, 235));
   drawText(w, font, line1, 160, 260, 22, sf::Color::White);
   drawText(w, font, line2, 160, 315, 20, sf::Color(190, 200, 215));
   drawText(w, font, "Enter: continue     Esc: back", 160, 515, 17, sf::Color(255, 205, 85));
   w->display();
}

// Draws every level tile, player, guards, vision rays, and the information panel.
// Draws every level tile and its object marker.
void drawMapTiles(sf::RenderWindow *w, sf::Font *font, char map[][COLS + 1], bool solved[]) {
   for (int r = 0; r < ROWS; r++) {
      for (int c = 0; c < COLS; c++) {
         float x = (float)(c * TILE), y = (float)(r * TILE);
         char t = map[r][c];
         sf::Color floor(30, 39, 52);
         if (t == '#' || t == 'C') {
            drawRect(w, x, y, TILE, TILE, sf::Color(65, 76, 92));
         } else {
            drawRect(w, x, y, TILE, TILE, floor);
         }
         if (t >= '1' && t <= '4') {
            drawRect(w, x + 3, y + 3, TILE - 6, TILE - 6, sf::Color(220, 125, 42));
            char d[2] = {t, '\0'};
            drawText(w, font, d, x + 10, y + 4, 21, sf::Color::White);
         }
         if (t >= 'a' && t <= 'd') {
            drawRect(w, x + 5, y + 5, TILE - 10, TILE - 10, solved[t - 'a'] ? sf::Color(45, 190, 110) : sf::Color(190, 65, 70));
            char d[2] = {t, '\0'};
            drawText(w, font, d, x + 10, y + 3, 20, sf::Color::White);
         }
         if (t == 'E') {
            drawRect(w, x + 5, y + 3, TILE - 10, TILE - 6, sf::Color(55, 165, 200));
            drawRect(w, x + 9, y + 9, TILE - 18, 3, sf::Color::White);
            drawRect(w, x + 9, y + 17, TILE - 18, 3, sf::Color::White);
         }
         if (t == 'X') {
            sf::CircleShape chip(8, 4);
            chip.setPosition(x + 8, y + 8);
            chip.setFillColor(sf::Color(255, 215, 55));
            w->draw(chip);
         }
         sf::RectangleShape edge(sf::Vector2f(TILE, TILE));
         edge.setPosition(x, y);
         edge.setFillColor(sf::Color::Transparent);
         edge.setOutlineThickness(1);
         edge.setOutlineColor(sf::Color(45, 55, 70));
         w->draw(edge);
      }
   }
}

// Draws each guard's visible line across the level.
void drawGuardVision(sf::RenderWindow *w, char map[][COLS + 1], int gr[], int gc[], int fr[], int fc[], int guardCount) {
   for (int g = 0; g < guardCount; g++) {
      if (fr[g] != 0 || fc[g] != 0) {
         for (int d = 1; d <= VISION_RANGE; d++) {
            int r = gr[g] + fr[g] * d, c = gc[g] + fc[g] * d;
            if (r < 0 || r >= ROWS || c < 0 || c >= COLS || map[r][c] == '#' || (map[r][c] >= '1' && map[r][c] <= '4') || map[r][c] == 'C') {
               break;
            }
            drawRect(w, c * TILE, r * TILE, TILE, TILE, sf::Color(230, 190, 45, 55));
         }
      }
   }
}

// Draws the guard sprites and their facing directions.
void drawGuardSprites(sf::RenderWindow *w, int gr[], int gc[], int gs[], int fr[], int fc[], int guardCount) {
   for (int g = 0; g < guardCount; g++) {
      float x = (float)(gc[g] * TILE), y = (float)(gr[g] * TILE);
      sf::CircleShape body(11);
      body.setPosition(x + 5, y + 5);
      body.setFillColor(gs[g] == 1 ? sf::Color::Red : (gs[g] == 2 ? sf::Color(175, 100, 225) : sf::Color::White));
      w->draw(body);
      sf::ConvexShape arrow(3);
      float cx = x + 16, cy = y + 16;
      if (fc[g] > 0) {
         arrow.setPoint(0, sf::Vector2f(cx + 10, cy));
         arrow.setPoint(1, sf::Vector2f(cx - 2, cy - 7));
         arrow.setPoint(2, sf::Vector2f(cx - 2, cy + 7));
      } else if (fc[g] < 0) {
         arrow.setPoint(0, sf::Vector2f(cx - 10, cy));
         arrow.setPoint(1, sf::Vector2f(cx + 2, cy - 7));
         arrow.setPoint(2, sf::Vector2f(cx + 2, cy + 7));
      } else if (fr[g] > 0) {
         arrow.setPoint(0, sf::Vector2f(cx, cy + 10));
         arrow.setPoint(1, sf::Vector2f(cx - 7, cy - 2));
         arrow.setPoint(2, sf::Vector2f(cx + 7, cy - 2));
      } else {
         arrow.setPoint(0, sf::Vector2f(cx, cy - 10));
         arrow.setPoint(1, sf::Vector2f(cx - 7, cy + 2));
         arrow.setPoint(2, sf::Vector2f(cx + 7, cy + 2));
      }
      arrow.setFillColor(sf::Color(30, 35, 45));
      w->draw(arrow);
   }
}

// Draws the player's statistics and control hints in the side panel.
void drawStatusPanel(sf::RenderWindow *w, sf::Font *font, const char *name, int level, int score, int lives, int alarm, int seconds, int doorCount, int openDoors, int chips, int totalChips, const char *status) {
   int px = COLS * TILE;
   drawRect(w, (float)px, 0, PANEL_W, WIN_H, sf::Color(22, 27, 39));
   char line[64];
   makeLabel(line, "LEVEL: ", level);
   drawText(w, font, line, px + 16, 18, 18, sf::Color(80, 215, 235));
   drawText(w, font, name, px + 16, 47, 17, sf::Color::White);
   makeLabel(line, "Score: ", score);
   drawText(w, font, line, px + 16, 92, 17, sf::Color::White);
   makeLabel(line, "Alarm: ", alarm);
   drawText(w, font, line, px + 16, 130, 17, sf::Color::White);
   drawRect(w, px + 16, 158, PANEL_W - 32, 16, sf::Color(55, 60, 72));
   sf::Color ac =
      alarm < 40 ? sf::Color(60, 200, 110) : (alarm < 70 ? sf::Color(235, 190, 50) : sf::Color(220, 65, 65));
   drawRect(w, px + 16, 158, (PANEL_W - 32) * alarm / 100.0f, 16, ac);
   drawText(w, font, "Lives:", px + 16, 193, 17, sf::Color(255, 125, 125));
   for (int i = 0; i < 3; i++) {
      sf::CircleShape life(7);
      life.setPosition((float)(px + 82 + i * 24), 200);
      life.setFillColor(i < lives ? sf::Color(235, 75, 95) : sf::Color(75, 80, 90));
      w->draw(life);
   }
   copyText(line, "Time: ", 64);
   int pos = textLength(line);
   if (seconds / 60 < 10) {
      line[pos++] = '0';
   }
   intToText(seconds / 60, line + pos);
   pos = textLength(line);
   line[pos++] = ':';
   int sec = seconds % 60;
   if (sec < 10) {
      line[pos++] = '0';
   }
   intToText(sec, line + pos);
   drawText(w, font, line, px + 16, 225, 17, sf::Color::White);
   makeLabel(line, "Doors: ", openDoors);
   pos = textLength(line);
   line[pos++] = '/';
   intToText(doorCount, line + pos);
   drawText(w, font, line, px + 16, 260, 17, sf::Color::White);
   makeLabel(line, "Chips: ", chips);
   pos = textLength(line);
   line[pos++] = '/';
   intToText(totalChips, line + pos);
   drawText(w, font, line, px + 16, 292, 17, sf::Color::White);
   drawText(w, font, "STATUS", px + 16, 350, 14, sf::Color(255, 205, 85));
   drawText(w, font, status, px + 16, 374, 14, sf::Color::White);
   drawText(w, font, "Arrows: move", px + 16, 548, 13, sf::Color(170, 180, 195));
   drawText(w, font, "E: use   P: pause", px + 16, 570, 13, sf::Color(170, 180, 195));
}

// Draws a level by calling its tile, guard, player, and status renderers.
void drawGame(sf::RenderWindow *w, sf::Font *font, char map[][COLS + 1], int pr, int pc, int gr[], int gc[], int gs[], int fr[], int fc[], int guardCount, int level, const char *name, int score, int lives, int alarm, int seconds, int doorCount, int openDoors, int chips, int totalChips, const char *status, bool solved[]) {
   w->clear(sf::Color(10, 14, 22));
   drawMapTiles(w, font, map, solved);
   drawGuardVision(w, map, gr, gc, fr, fc, guardCount);
   drawGuardSprites(w, gr, gc, gs, fr, fc, guardCount);
   sf::CircleShape player(11);
   player.setPosition(pc * TILE + 5, pr * TILE + 5);
   player.setFillColor(sf::Color(70, 145, 255));
   w->draw(player);
   drawStatusPanel(w, font, name, level, score, lives, alarm, seconds, doorCount, openDoors, chips, totalChips, status);
}

// The program entry point has exactly one function call, as required.
int main() {
   runBreach();
   return 0;
}

// Owns the application state, loads data, and runs the event and drawing loop.
void runBreach() {
   sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "Breach - Security Operations");
   window.setFramerateLimit(60);
   sf::Font font;
   bool hasFont = loadFont(&font);
   sf::Font *fontPtr = hasFont ? &font : nullptr;
   char words[MAX_WORDS][WORD_LEN];
   int wordCount = loadWords("data/words.txt", words);
   char names[MAX_SCORES][NAME_LEN];
   int scores[MAX_SCORES];
   int scoreCount = loadHighScores("scores.txt", names, scores);
   char map[ROWS][COLS + 1];
   int pr = 1, pc = 1, startRow = 1, startCol = 1;
   int gRow[MAX_GUARDS] = {0}, gCol[MAX_GUARDS] = {0}, gStartRow[MAX_GUARDS] = {0}, gStartCol[MAX_GUARDS] = {0};
   int gAxis[MAX_GUARDS] = {0}, gDir[MAX_GUARDS] = {0}, gFaceRow[MAX_GUARDS] = {0}, gFaceCol[MAX_GUARDS] = {0},
       gState[MAX_GUARDS] = {0};
   float gMoveTime[MAX_GUARDS] = {0}, gLostTime[MAX_GUARDS] = {0};
   int guardCount = 0;
   bool solved[4] = {false, false, false, false};
   int state = 0, selected = 0, level = 1, score = 0, lives = 3, alarm = 0, chips = 0, chipTotal = 0, doors = 0,
       opened = 0, seconds = 0, bonus = 0;
   float levelTime = 0, moveTimer = 0, decayTimer = 0, caughtTimer = 0;
   bool completed = false, spotted = false, scoreRecorded = false, newHighScore = false;
   int catchGuard = -1;
   char name[NAME_LEN] = "", error[80] = "", status[64] = "Mission ready";
   unsigned long long seed = 1;
   sf::Clock programClock, frameClock;
   int puzzleType = 1, targetHash = 0, pin = 0, trial = 0, bruteValue = 0;
   bool bruteActive = false;
   char answer[INPUT_LEN] = "", prompt[256] = "", cipher[WORD_LEN] = "", logs[8][48], attackerIP[16] = "",
        input[INPUT_LEN] = "", feedback[64] = "";
   if (wordCount < 0) {
      copyText(error, "Missing or invalid data/words.txt", 80);
      state = 10;
   }
   if (!hasFont && state != 10) {
      copyText(error, "font.ttf could not be loaded", 80);
      state = 10;
   }
   while (window.isOpen()) {
      float dt = frameClock.restart().asSeconds();
      processEvents(&window, &programClock, &seed, &state, &selected, name, words, wordCount, names, scores, &scoreCount, map, &level, &pr, &pc, &startRow, &startCol, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, &guardCount, &doors, &chipTotal, solved, &score, &lives, &alarm, &chips, &levelTime, &seconds, &completed, error, status, &puzzleType, answer, prompt, cipher, &targetHash, &pin, logs, attackerIP, input, feedback, &trial, &bruteActive, &bruteValue, &opened, &bonus);
      if (!window.isOpen()) {
         break;
      }
      updateGameFrame(map, &state, &pr, &pc, startRow, startCol, gRow, gCol, gStartRow, gStartCol, gAxis, gDir, gFaceRow, gFaceCol, gState, gMoveTime, gLostTime, guardCount, dt, &moveTimer, &decayTimer, &levelTime, &caughtTimer, level, &seconds, &alarm, &lives, &score, &chips, &chipTotal, &bonus, &doors, &opened, solved, &completed, &spotted, &catchGuard, status, &puzzleType, targetHash, &bruteValue, &bruteActive);
      if ((state == 8 || state == 9) && !scoreRecorded) {
         newHighScore = scoreCount < MAX_SCORES || score > scores[scoreCount - 1];
         recordScore(names, scores, &scoreCount, name, score);
         scoreRecorded = true;
         char msg[64];
         copyText(msg, state == 9 ? "VICTORY score=" : "GAME OVER score=", 64);
         int p = textLength(msg);
         intToText(score, msg + p);
         writeMissionLog("mission_log.txt", level, seconds, msg);
      }
      if (state == 0 && scoreRecorded) {
         scoreRecorded = false;
         newHighScore = false;
      }
      bool cursorOn = ((programClock.getElapsedTime().asMilliseconds() / 500) % 2) == 0;
      drawCurrentScreen(&window, fontPtr, state, selected, name, names, scores, scoreCount, map, pr, pc, gRow, gCol, gState, gFaceRow, gFaceCol, guardCount, level, score, lives, alarm, seconds, doors, opened, chips, chipTotal, status, solved, puzzleType, prompt, cipher, logs, input, trial, feedback, bruteValue, targetHash, bruteActive, bonus, error, newHighScore, cursorOn);
   }
}
