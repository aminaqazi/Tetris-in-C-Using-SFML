// Group 4
// Talal Qaisar Chaudhary (2503630)
// Amina Qazi (2503632)
#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

const char title[] = "Tetris - Group 4";

// Dimensions & Visuals
const int M = 20, N = 10, CELL_SIZE = 18;
const int OFFSET_X = 28, OFFSET_Y = 31;
const int NEXT_OFFSET_X = 230, NEXT_OFFSET_Y = 80;

// States 
enum { STATE_MENU, STATE_NAME_INPUT, STATE_PLAYING, STATE_GAME_OVER, STATE_PAUSED, STATE_LEADERBOARD, STATE_HELP };

struct PlayerEntry { string name; int score = 0; };

// Globals 
int gameGrid[M][N] = { 0 };
int point_1[4][2], point_2[4][2], shadow_point[4][2], next_point[4][2];
int colorNum = 1, nextColorNum = 1;

int score = 0, linesCleared = 0, level = 1, shrinkStep = 0;
string playerName = "";
bool gameOver = false;
float fallingSpeed = 0.3, totalGameTime = 0;
vector<PlayerEntry> leaderboard;

#endif