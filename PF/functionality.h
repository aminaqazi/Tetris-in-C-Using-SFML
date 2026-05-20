// Group 4
// Talal Qaisar Chaudhary (2503630)
// Amina Qazi (2503632)
#ifndef FUNCTIONALITY_H
#define FUNCTIONALITY_H

#include "utils.h"
#include "pieces.h"
#include <fstream>
#include <algorithm> 

// Access the mode variable from main.cpp 
extern bool beginnerMode;

// Leaderboard Logic
bool comparePlayers(const PlayerEntry& a, const PlayerEntry& b) {
    return a.score > b.score;
}

void loadLeaderboard() {
    leaderboard.clear();
    ifstream file("highscores.txt");
    if (file.is_open()) {
        string n; int s;
        while (file >> n >> s) leaderboard.push_back({ n, s });
        file.close();
    }
}

void updateLeaderboard() {
    leaderboard.push_back({ playerName, score });
    sort(leaderboard.begin(), leaderboard.end(), comparePlayers);

    if (leaderboard.size() > 10) leaderboard.resize(10);

    ofstream file("highscores.txt");
    if (file.is_open()) {
        for (size_t i = 0; i < leaderboard.size(); i++)
            file << leaderboard[i].name << " " << leaderboard[i].score << "\n";
        file.close();
    }
}

// Game Logic 

// Generate Random Shape
void generatePiece(int target[4][2], int& colorRef) {
    colorRef = 1 + rand() % 7; // Random colors

    // DIFFICULTY LOGIC
    // If beginnerMode is true, we only use the first 4 blocks (0-3).
    // If beginnerMode is false (Advanced), we use all 7 blocks (0-6).
    int limit = (beginnerMode) ? 4 : 7;

    int n = rand() % limit;

    for (int i = 0; i < 4; i++) {
        // Map the block definition to the grid coordinates
        target[i][0] = (BLOCKS[n][i] % 2) + 3;
        target[i][1] = BLOCKS[n][i] / 2;
    }
}

// Helper for Shadow Calculation
bool checkShadow(int temp[4][2]) {
    for (int i = 0; i < 4; i++) {
        if (temp[i][0] < 0 || temp[i][0] >= N || temp[i][1] >= M) return 0;
        else if (gameGrid[temp[i][1]][temp[i][0]]) return 0;
    }
    return 1;
}

// Calculate Shadow Position
void updateShadow() {
    for (int i = 0; i < 4; i++) {
        shadow_point[i][0] = point_1[i][0];
        shadow_point[i][1] = point_1[i][1];
    }
    // Drop shadow until it hits something
    while (checkShadow(shadow_point)) {
        for (int i = 0; i < 4; i++) shadow_point[i][1]++;
    }
    // Move back up one step
    for (int i = 0; i < 4; i++) shadow_point[i][1]--;
}

bool check() {
    for (int i = 0; i < 4; i++) {
        if (point_1[i][0] < 0 || point_1[i][0] >= N || point_1[i][1] >= M) return 0;
        else if (gameGrid[point_1[i][1]][point_1[i][0]]) return 0;
    }
    return 1;
}

void move(int delta_x) {
    if (gameOver) return;
    for (int i = 0; i < 4; i++) {
        point_2[i][0] = point_1[i][0];
        point_1[i][0] += delta_x;
    }
    if (!check()) for (int i = 0; i < 4; i++) point_1[i][0] = point_2[i][0];
}

void rotateShape() {
    if (gameOver) return;
    int p_x = point_1[1][0]; int p_y = point_1[1][1];
    for (int i = 0; i < 4; i++) {
        point_2[i][0] = point_1[i][0]; point_2[i][1] = point_1[i][1];
        int x = point_1[i][1] - p_y; int y = point_1[i][0] - p_x;
        point_1[i][0] = p_x - x; point_1[i][1] = p_y + y;
    }
    if (!check()) {
        for (int i = 0; i < 4; i++) {
            point_1[i][0] = point_2[i][0]; point_1[i][1] = point_2[i][1];
        }
    }
}

// Shrink board logic if time > 5 mins
void checkTimeDifficulty() {
    // 5 minutes = 300 seconds
    if (totalGameTime > 300.0f * (shrinkStep + 1)) {
        int targetRow = M - 1 - shrinkStep; // Bottom available row
        if (targetRow > 0) {
            for (int j = 0; j < N; j++) gameGrid[targetRow][j] = 8; // 8 = Grey/Non-interactive
            shrinkStep++;
        }
    }
}

void checkLines() {
    int k = M - 1 - shrinkStep; // Don't clear the "shrink" rows
    int linesThisTurn = 0;

    for (int i = k; i > 0; i--) {
        int count = 0;
        for (int j = 0; j < N; j++) {
            if (gameGrid[i][j] > 0 && gameGrid[i][j] < 8) count++; // Don't count grey blocks
            gameGrid[k][j] = gameGrid[i][j];
        }
        if (count < N) k--;
        else {
            linesThisTurn++;
            linesCleared++;
        }
    }

    // SCORING
    if (linesThisTurn == 1) score += 10 * level;
    else if (linesThisTurn == 2) score += 30 * level;
    else if (linesThisTurn == 3) score += 60 * level;
    else if (linesThisTurn == 4) score += 100 * level;

    // Level up every 10 lines
    level = (linesCleared / 10) + 1;
}

void resetGame() {
    for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) gameGrid[i][j] = 0;
    score = 0;
    linesCleared = 0;
    level = 1;
    totalGameTime = 0;
    shrinkStep = 0;
    gameOver = false;

    // Generate first pieces using the beginnerMode logic
    generatePiece(point_1, colorNum);
    generatePiece(next_point, nextColorNum);
}

void fallingPiece(float& timer, float& delay) {
    if (gameOver) return;

    // SPEED LOGIC BASED ON MODE
    // Beginner Base: 0.3s | Advanced Base: 0.1s
    float baseSpeed = beginnerMode ? 0.3f : 0.1f;

    // Increase speed as level increases
    fallingSpeed = max(0.05f, baseSpeed - ((level - 1) * 0.03f));

    if (timer > delay) {
        for (int i = 0; i < 4; i++) {
            point_2[i][1] = point_1[i][1];
            point_1[i][1] += 1;
        }
        if (!check()) {
            for (int i = 0; i < 4; i++) point_1[i][1] = point_2[i][1];

            // Game Over check
            if (point_1[0][1] == 0) { // If stuck at top
                gameOver = true;
                updateLeaderboard();
                return;
            }

            for (int i = 0; i < 4; i++) gameGrid[point_1[i][1]][point_1[i][0]] = colorNum;

            checkLines();
            checkTimeDifficulty();

            for (int i = 0; i < 4; i++) {
                point_1[i][0] = next_point[i][0];
                point_1[i][1] = next_point[i][1];
            }
            colorNum = nextColorNum;
            generatePiece(next_point, nextColorNum);

            if (!check()) {
                gameOver = true;
                updateLeaderboard();
            }
        }
        timer = 0;
    }
}
#endif