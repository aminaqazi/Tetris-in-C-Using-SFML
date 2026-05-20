// Group 4
// Talal Qaisar Chaudhary (2503630)
// Amina Qazi (2503632)

#include <SFML/Graphics.hpp>
#include <time.h>
#include <string> 
#include <algorithm> 
#include "utils.h"
#include "pieces.h"
#include "functionality.h"

using namespace sf;
using namespace std;

// We define it here so functionality.h can see it 
bool beginnerMode = true;

int main() {
    srand(time(0));

    RenderWindow window(VideoMode(320, 480), title);
    VideoMode desktop = VideoMode::getDesktopMode();
    window.setPosition(Vector2i(desktop.width / 2 - window.getSize().x / 2, desktop.height / 2 - window.getSize().y / 2));

    Texture obj1, obj2, obj3;
    obj1.loadFromFile("img/tiles.png");
    obj2.loadFromFile("img/background.png");
    obj3.loadFromFile("img/frame.png");
    Sprite sprite(obj1), background(obj2), frame(obj3);

    Sprite shadowSprite(obj1);
    shadowSprite.setColor(Color(255, 255, 255, 100));

    Font font;
    if (!font.loadFromFile("arial.ttf")) { /* error handling */ }

    // TEXT SETUP
    Text titleText("TETRIS", font, 45);
    titleText.setStyle(Text::Bold); titleText.setFillColor(Color::Cyan);
    titleText.setOutlineColor(Color::Blue); titleText.setOutlineThickness(2);
    titleText.setPosition(75, 50);

    // Main Menu
    Text menuText("1. Start New Game\n\n2. See High Scores\n\n3. Help\n\n4. Exit", font, 20);
    menuText.setFillColor(Color::White); menuText.setPosition(65, 200);

    // DIFFICULTY MENU TEXT ---
    Text diffTitle("SELECT MODE", font, 30);
    diffTitle.setFillColor(Color::Yellow); diffTitle.setPosition(60, 100); diffTitle.setStyle(Text::Bold);

    Text diffText("1. BEGINNER\n   (4 Blocks, Slow)\n\n2. ADVANCED\n   (All Blocks, Fast)", font, 20);
    diffText.setFillColor(Color::White); diffText.setPosition(50, 180);

    Text lbTitle("TOP 10 SCORES", font, 25);
    lbTitle.setFillColor(Color::Yellow); lbTitle.setPosition(70, 80); lbTitle.setStyle(Text::Bold);

    Text helpTitle("HOW TO PLAY", font, 25);
    helpTitle.setFillColor(Color::Yellow); helpTitle.setPosition(75, 80); helpTitle.setStyle(Text::Bold);
    Text helpBody("Left/Right: Move Block\nUp: Rotate Block\nDown: Fast Drop\nP: Pause Game\n\nObjective:\nFill lines to score points.\nDon't reach the top!\n\nPress [ESC] to Back", font, 18);
    helpBody.setPosition(40, 150);

    Text namePrompt("Enter Your Name:", font, 22);
    namePrompt.setPosition(70, 150); namePrompt.setStyle(Text::Bold);
    Text nameInput("", font, 22);
    nameInput.setFillColor(Color::Yellow); nameInput.setPosition(70, 190);

    // Stats Labels
    Text nextLabel("NEXT", font, 15);
    nextLabel.setFillColor(Color::Cyan); nextLabel.setPosition(235, 50);

    Text linesLabel("LINES", font, 15);
    linesLabel.setFillColor(Color::Cyan); linesLabel.setPosition(235, 180);
    Text linesValue("", font, 20); linesValue.setFillColor(Color::White); linesValue.setPosition(235, 200);

    Text levelLabel("LEVEL", font, 15);
    levelLabel.setFillColor(Color::Cyan); levelLabel.setPosition(235, 240);
    Text levelValue("", font, 20); levelValue.setFillColor(Color::White); levelValue.setPosition(235, 260);

    // MODE LABEL
    Text modeLabel("MODE", font, 15);
    modeLabel.setFillColor(Color::Cyan);
    modeLabel.setPosition(235, 300);

    Text modeValue("BEGINNER", font, 14);
    modeValue.setFillColor(Color::White);
    modeValue.setPosition(235, 320);

    Text scoreLabel("SCORE", font, 15);
    scoreLabel.setFillColor(Color::Cyan); scoreLabel.setPosition(20, 420);
    Text scoreValue("", font, 20); scoreValue.setFillColor(Color::White); scoreValue.setPosition(20, 440);
    Text nameLabel("PLAYER", font, 15);
    nameLabel.setFillColor(Color::Cyan); nameLabel.setPosition(180, 420);
    Text nameValue("", font, 20); nameValue.setFillColor(Color::White); nameValue.setPosition(180, 440);

    //  PAUSE TITLE
    Text pauseTitle("PAUSED", font, 35);
    pauseTitle.setFillColor(Color::Yellow); pauseTitle.setPosition(90, 100);

    // PAUSE MENU TEXT
    Text pauseMenu("1. Start a new game\n2. See high scores\n3. Help\n4. Exit\n5. Continue", font, 20);
    pauseMenu.setPosition(60, 180);

    Text overTitle("GAME OVER", font, 35);
    overTitle.setStyle(Text::Bold); overTitle.setFillColor(Color::Red);
    overTitle.setOutlineColor(Color::White); overTitle.setOutlineThickness(1);
    overTitle.setPosition(50, 130);

    int delta_x = 0; float timer = 0, delay = 0.3; bool rotate = 0;

    // STATE VARIABLE
    const int STATE_DIFF_SELECT = 10;
    int gameState = STATE_MENU;
    int previousState = STATE_MENU;

    Clock clock;
    loadLeaderboard();
    resetGame();

    while (window.isOpen()) {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;

        if (gameState == STATE_PLAYING) totalGameTime += time;

        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) window.close();

            if (gameState == STATE_NAME_INPUT && e.type == Event::TextEntered) {
                if (e.text.unicode == 8) { if (!playerName.empty()) playerName.pop_back(); }
                else if (e.text.unicode == 13) {
                    if (!playerName.empty()) {
                        gameState = STATE_DIFF_SELECT; // Go to Mode Select
                    }
                }
                else if (e.text.unicode < 128) { if (playerName.length() < 10) playerName += static_cast<char>(e.text.unicode); }
            }

            if (e.type == Event::KeyPressed) {

                // MAIN MENU LOGIC 
                if (gameState == STATE_MENU) {
                    if (e.key.code == Keyboard::Num1) {
                        resetGame();
                        playerName = "";
                        gameState = STATE_NAME_INPUT;
                        Event garbage; while (window.pollEvent(garbage));
                    }
                    if (e.key.code == Keyboard::Num2) {
                        previousState = STATE_MENU;
                        gameState = STATE_LEADERBOARD;
                    }
                    if (e.key.code == Keyboard::Num3) {
                        previousState = STATE_MENU;
                        gameState = STATE_HELP;
                    }
                    if (e.key.code == Keyboard::Num4 || e.key.code == Keyboard::Escape) window.close();
                }

                // DIFFICULTY SELECTION 
                else if (gameState == STATE_DIFF_SELECT) {
                    if (e.key.code == Keyboard::Num1) {
                        beginnerMode = true;
                        delay = 0.3;
                        modeValue.setString("BEGINNER");
                        gameState = STATE_PLAYING;
                    }
                    else if (e.key.code == Keyboard::Num2) {
                        beginnerMode = false;
                        delay = 0.1;
                        modeValue.setString("ADVANCED");
                        gameState = STATE_PLAYING;
                    }
                }

                // LEADERBOARD / HELP LOGIC 
                else if (gameState == STATE_LEADERBOARD || gameState == STATE_HELP) {
                    if (e.key.code == Keyboard::Escape) {
                        gameState = previousState;
                    }
                }

                // GAMEPLAY LOGIC 
                else if (gameState == STATE_PLAYING) {
                    if (e.key.code == Keyboard::Up) rotate = true;
                    if (e.key.code == Keyboard::Left) delta_x = -1;
                    if (e.key.code == Keyboard::Right) delta_x = 1;
                    if (e.key.code == Keyboard::P) gameState = STATE_PAUSED;
                }

                // PAUSE MENU LOGIC
                else if (gameState == STATE_PAUSED) {
                    if (e.key.code == Keyboard::Num1) { // New Game
                        resetGame();
                        playerName = "";
                        gameState = STATE_NAME_INPUT;
                        Event garbage; while (window.pollEvent(garbage));
                    }
                    if (e.key.code == Keyboard::Num2) { // GO to leaderboard
                        previousState = STATE_PAUSED;
                        gameState = STATE_LEADERBOARD;
                    }
                    if (e.key.code == Keyboard::Num3) { //Go to help section
                        previousState = STATE_PAUSED;
                        gameState = STATE_HELP;
                    }
                    if (e.key.code == Keyboard::Num4) window.close();  //Game exit
                    if (e.key.code == Keyboard::Num5) gameState = STATE_PLAYING; //Continue to game

                    if (e.key.code == Keyboard::Escape) gameState = STATE_PLAYING;
                }
                else if (gameState == STATE_GAME_OVER) {
                    if (e.key.code == Keyboard::R) { resetGame(); gameState = STATE_PLAYING; }
                    if (e.key.code == Keyboard::M) { gameState = STATE_MENU; playerName = ""; }
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Down)) delay = 0.05;
        else delay = (beginnerMode ? 0.3 : 0.1);

        if (gameState == STATE_PLAYING) {
            fallingPiece(timer, delay);
            if (delta_x != 0) { move(delta_x); delta_x = 0; }
            if (rotate) { rotateShape(); rotate = false; }
            updateShadow();
            if (gameOver) gameState = STATE_GAME_OVER;
        }

        window.clear(Color::Black);
        window.draw(background);

        if (gameState == STATE_PLAYING || gameState == STATE_GAME_OVER || gameState == STATE_PAUSED) {
            for (int i = 0; i < M; i++) {
                for (int j = 0; j < N; j++) {
                    if (gameGrid[i][j] == 0) continue;
                    int colorIndex = (gameGrid[i][j] == 8) ? 7 : gameGrid[i][j];
                    sprite.setTextureRect(IntRect(colorIndex * CELL_SIZE, 0, CELL_SIZE, CELL_SIZE));
                    sprite.setPosition(j * CELL_SIZE, i * CELL_SIZE);
                    sprite.move(OFFSET_X, OFFSET_Y);
                    window.draw(sprite);
                }
            }

            if (gameState == STATE_PLAYING) {
                for (int i = 0; i < 4; i++) {
                    shadowSprite.setTextureRect(IntRect(colorNum * CELL_SIZE, 0, CELL_SIZE, CELL_SIZE));
                    shadowSprite.setPosition(shadow_point[i][0] * CELL_SIZE, shadow_point[i][1] * CELL_SIZE);
                    shadowSprite.move(OFFSET_X, OFFSET_Y);
                    window.draw(shadowSprite);
                }
            }

            for (int i = 0; i < 4; i++) {
                sprite.setTextureRect(IntRect(colorNum * CELL_SIZE, 0, CELL_SIZE, CELL_SIZE));
                sprite.setPosition(point_1[i][0] * CELL_SIZE, point_1[i][1] * CELL_SIZE);
                sprite.move(OFFSET_X, OFFSET_Y);
                window.draw(sprite);
            }

            // STATS BACKGROUND
            RectangleShape statsBg(Vector2f(85, 310));
            statsBg.setPosition(225, 45);
            statsBg.setFillColor(Color(0, 0, 0, 180));
            statsBg.setOutlineThickness(1);
            statsBg.setOutlineColor(Color(100, 100, 100));
            window.draw(statsBg);

            window.draw(nextLabel);
            for (int i = 0; i < 4; i++) {
                sprite.setTextureRect(IntRect(nextColorNum * CELL_SIZE, 0, CELL_SIZE, CELL_SIZE));
                sprite.setPosition((next_point[i][0] - 3) * CELL_SIZE, next_point[i][1] * CELL_SIZE);
                sprite.move(NEXT_OFFSET_X, NEXT_OFFSET_Y);
                window.draw(sprite);
            }

            linesValue.setString(to_string(linesCleared));
            levelValue.setString(to_string(level));
            window.draw(linesLabel); window.draw(linesValue);
            window.draw(levelLabel); window.draw(levelValue);

            // Draw Mode Info
            window.draw(modeLabel); window.draw(modeValue);

            RectangleShape dashboard(Vector2f(320, 80)); dashboard.setPosition(0, 400);
            dashboard.setFillColor(Color(0, 0, 0, 200)); dashboard.setOutlineThickness(2);
            dashboard.setOutlineColor(Color(50, 50, 50)); window.draw(dashboard);

            scoreValue.setString(to_string(score));
            nameValue.setString(playerName);
            window.draw(scoreLabel); window.draw(scoreValue);
            window.draw(nameLabel); window.draw(nameValue);
        }

        window.draw(frame);

        if (gameState == STATE_MENU) {
            RectangleShape overlay(Vector2f(320, 480)); overlay.setFillColor(Color(0, 0, 0, 240));
            window.draw(overlay); window.draw(titleText); window.draw(menuText);
        }
        else if (gameState == STATE_NAME_INPUT) {
            RectangleShape overlay(Vector2f(320, 480)); overlay.setFillColor(Color(0, 0, 0, 240));
            window.draw(overlay); window.draw(namePrompt); nameInput.setString(playerName + "_"); window.draw(nameInput);
        }
        else if (gameState == STATE_DIFF_SELECT) {
            RectangleShape overlay(Vector2f(320, 480)); overlay.setFillColor(Color(0, 0, 0, 240));
            window.draw(overlay); window.draw(diffTitle); window.draw(diffText);
        }
        else if (gameState == STATE_LEADERBOARD) {
            RectangleShape overlay(Vector2f(320, 480)); overlay.setFillColor(Color(0, 0, 0, 245));
            window.draw(overlay); window.draw(lbTitle);
            Text listText("", font, 18); listText.setFillColor(Color::White);
            int yPos = 130;
            if (leaderboard.empty()) {
                listText.setString("No Records Yet!"); listText.setPosition(90, yPos); window.draw(listText);
            }
            else {
                for (size_t i = 0; i < leaderboard.size(); i++) {
                    string line = to_string(i + 1) + ". " + leaderboard[i].name + " - " + to_string(leaderboard[i].score);
                    listText.setString(line); listText.setPosition(60, yPos); window.draw(listText); yPos += 25;
                }
            }
            Text backText("Press [ESC] to Back", font, 15);
            backText.setFillColor(Color::Cyan); backText.setPosition(85, 400); window.draw(backText);
        }
        else if (gameState == STATE_HELP) {
            RectangleShape overlay(Vector2f(320, 480)); overlay.setFillColor(Color(0, 0, 0, 245));
            window.draw(overlay); window.draw(helpTitle); window.draw(helpBody);
        }
        else if (gameState == STATE_PAUSED) {
            RectangleShape overlay(Vector2f(320, 480)); overlay.setFillColor(Color(0, 0, 0, 220));
            window.draw(overlay); window.draw(pauseTitle); window.draw(pauseMenu);
        }
        else if (gameState == STATE_GAME_OVER) {
            RectangleShape overlay(Vector2f(280, 250)); overlay.setPosition(20, 115);
            overlay.setFillColor(Color(0, 0, 0, 250)); overlay.setOutlineColor(Color::Red); overlay.setOutlineThickness(3);
            window.draw(overlay); window.draw(overTitle);
            Text finalScoreText("", font, 18); finalScoreText.setFillColor(Color::White); finalScoreText.setPosition(60, 190);
            string content = "Player: " + playerName + "\nScore: " + to_string(score) + "\nLevel: " + to_string(level);
            finalScoreText.setString(content); window.draw(finalScoreText);
            Text restartText("[R] Restart    [M] Menu", font, 16);
            restartText.setFillColor(Color::Yellow); restartText.setPosition(65, 320); window.draw(restartText);
        }

        window.display();
    }
    return 0;
}