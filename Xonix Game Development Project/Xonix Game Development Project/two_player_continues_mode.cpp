#include <SFML/Graphics.hpp>
#include <time.h>
#include "two_player_continues_mode.hpp"
#include "globals.hpp"
#include <cmath>
#include <iostream>
#include "main.hpp"
#include <fstream>
#include <iomanip>
#include <SFML/Audio.hpp>

using namespace sf;
struct Enemy
{
    int x, y, dx, dy;
    int patternID;
    float angle;          // for circular and sinusoidal movement
    int centerX, centerY; // center for circular path
    bool zigDirection;    // for zigzag pattern

    int initialDx, initialDy;
    Enemy()
    {
        x = y = 300;
        dx = 4 - rand() % 8;
        dy = 4 - rand() % 8;
        patternID = 2; // fallback to bounce
        angle = 0.0f;
        centerX = x;
        centerY = y;
        zigDirection = true;
        initialDx = dx;
        initialDy = dy;
    }

    void resetSpeed()
    {
        dx = initialDx;
        dy = initialDy;
    }

    void move()
    {
        if (patternID == 0) // circular
        {
            moveCircular();
        }
        else if (patternID == 1) // zigzag
        {
            moveCircular();
        }
        else // fallback to bounce
        {
            moveBounce();
        }
    }

private:
    void moveBounce()
    {
        x += dx;
        if (grid[y / ts][x / ts] == 1)
        {
            dx = -dx;
            x += dx;
        }
        y += dy;
        if (grid[y / ts][x / ts] == 1)
        {
            dy = -dy;
            y += dy;
        }
    }

    void moveCircular()
    {
        angle += 0.05f; // adjust speed of rotation
        x = centerX + 40 * cos(angle);
        y = centerY + 40 * sin(angle);
    }
    void moveZigZag()
    {
        if (zigDirection)
            x += 2;
        else
            x -= 2;

        y += 2;

        // Switch direction every 30 pixels horizontally
        if (x % 60 == 0)
            zigDirection = !zigDirection;
    }
};

void dropCP1(int y, int x)
{
    if (y < 0 || y >= M || x < 0 || x >= N)
        return;
    if (grid[y][x] != 0)
        return;

    grid[y][x] = -1;

    dropCP1(y - 1, x);
    dropCP1(y + 1, x);
    dropCP1(y, x - 1);
    dropCP1(y, x + 1);
}

void dropCP2(int y, int x)
{
    if (y < 0 || y >= M || x < 0 || x >= N)
        return;
    if (grid[y][x] != 0)
        return;

    grid[y][x] = -1;

    dropCP2(y - 1, x);
    dropCP2(y + 1, x);
    dropCP2(y, x - 1);
    dropCP2(y, x + 1);
}

bool P1CAlive = true;
bool P2CAlive = true;
enum Gamestate
{
    gametrue,
    score_board,
    end_menu,
    gameover

};
void runTwoPlayerContinuesMode()
{
    Gamestate state;
    bool isHighScore1 = false;
    bool isHighScore2 = false;
    Texture tMenu;
    bool patternChanged = false;
    static int powerUps1 = 0;
    bool powerUpUsed1 = false;
    bool player2Frozen = false;
    Clock freezeClock1;
    bool enemiesFrozen = false;
    static int nextPowerUpScore1 = 50;
    static int powerUps2 = 0;
    bool powerUpUsed2 = false;
    bool player1Frozen = false;
    Clock freezeClock2;
    static int nextPowerUpScore2 = 50;
    int enemyCount = 2;
    int score1 = 0, score2 = 0;
    Sprite sMenu(tMenu);
    sMenu.setPosition(0, 0);
    sMenu.setScale(
        static_cast<float>(window.getSize().x) / tMenu.getSize().x,
        static_cast<float>(window.getSize().y) / tMenu.getSize().y);
    if (!gameoverBuffer.loadFromFile("sounds/game-over.wav"))
    {
        return;
    }
    if (!powerupBuffer.loadFromFile("sounds/magic-spell.wav"))
    {
        return;
    }
    if (!playerdieBuffer.loadFromFile("sounds/negative_beeps.wav"))
    {
        return;
    }
    if (!playerBuffer.loadFromFile("sounds/Risita-nina.wav"))
    {
        return;
    }
    gameoverSound.setBuffer(gameoverBuffer);
    powerupSound.setBuffer(powerupBuffer);
    playerdieSound.setBuffer(playerdieBuffer);
    playerSound.setBuffer(playerBuffer);

    Font font;
    if (!font.loadFromFile("fonts/fonts.ttf"))
    {
        return; // Handle error
    }
    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);
    Enemy a[10];

    bool Game = true;
    int x = 0, y = 0, dx = 0, dy = 0, x1 = 39, y1 = 0, dx1 = 0, dy1 = 0;
    float timer = 0, delay = 0.07;

    Clock clock;
    Clock gametime1;
    Clock gametime2;
    Text Time1("Time:", font, 20);
    Time1.setFillColor(Color::White);
    Time1.setPosition(300, 20);
    Time1.setStyle(Text::Bold);
    Text Time2("Time:", font, 20);
    Time2.setFillColor(Color::White);
    Time2.setPosition(300, 20);
    Time2.setStyle(Text::Bold);
    Text Score1("Score of Player 1:", font, 20);
    Score1.setFillColor(Color::White);
    Score1.setPosition(30, 20);
    Score1.setStyle(Text::Bold);
    Text Score2("Score of Player 2:", font, 20);
    Score2.setFillColor(Color::White);
    Score2.setPosition(580, 20);
    Score2.setStyle(Text::Bold);
    Text powerText1;
    powerText1.setFont(font);
    powerText1.setCharacterSize(20);
    powerText1.setFillColor(Color::Yellow);
    powerText1.setPosition(20, 50);
    Text powerText2;
    powerText2.setFont(font);
    powerText2.setCharacterSize(20);
    powerText2.setFillColor(Color::Yellow);
    powerText2.setPosition(530, 50);
    // score board shon before end menu
    Text scoreboard("Final Score", font, 70);
    scoreboard.setPosition(200, 50);
    scoreboard.setFillColor(sf::Color(128, 0, 128));
    // end menu
    Text endMenu("END MENU", font, 70);
    endMenu.setPosition(200, 50);
    endMenu.setFillColor(sf::Color(128, 0, 128));
    Text restartText("1.Restart", font, 24);
    restartText.setFillColor(Color::White);
    restartText.setPosition(220, 180);

    Text endExitText("Esc to Exit", font, 24);
    endExitText.setFillColor(Color::White);
    endExitText.setPosition(220, 260);
    Text backToMode("2.Main Menu", font, 24);
    backToMode.setPosition(220, 220);

    // end menu

    Text fScore1("Score of Player:", font, 24);
    fScore1.setFillColor(Color::White); // RGB value of puple
    fScore1.setPosition(150, 180);
    Text fScore2("Score of Player:", font, 24);
    fScore2.setFillColor(Color::White); // RGB value of puple
    fScore2.setPosition(150, 220);

    Text fTime1("Game completed in (Seconds):", font, 24);
    fTime1.setFillColor(Color::White); // RGB value
    fTime1.setPosition(150, 260);
    Text fTime2("Game completed in (Seconds):", font, 24);
    fTime2.setFillColor(Color::White); // RGB value
    fTime2.setPosition(150, 300);
    Text highScoreText1;
    highScoreText1.setFont(font);
    highScoreText1.setCharacterSize(30);
    highScoreText1.setFillColor(Color::Yellow);
    highScoreText1.setString("Player 1:\nNew High Score!");
    highScoreText1.setPosition(100, 300);
    Text highScoreText2;
    highScoreText2.setFont(font);
    highScoreText2.setCharacterSize(30);
    highScoreText2.setFillColor(Color::Yellow);
    highScoreText2.setString("Player 2:\nNew High Score!");
    highScoreText2.setPosition(400, 300);
    // winner
    Text WinnerText1;
    WinnerText1.setFont(font);
    WinnerText1.setCharacterSize(30);
    WinnerText1.setFillColor(Color::Yellow);
    WinnerText1.setString("Player 2:\nNew High Score!");
    WinnerText1.setPosition(150, 340);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;
    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;
        int seconds1 = static_cast<int>(gametime1.getElapsedTime().asSeconds());
        Time1.setString("Time: " + std::to_string(seconds1));
        int seconds2 = static_cast<int>(gametime2.getElapsedTime().asSeconds());
        Time2.setString("Time: " + std::to_string(seconds2));

        Score1.setString("Score: " + std::to_string(score1));
        Score2.setString("Score: " + std::to_string(score2));

        powerText1.setString("Power-Ups 1: " + std::to_string(powerUps1));
        powerText2.setString("Power-Ups 2: " + std::to_string(powerUps2));

        ///////////////////////////////////

        static int increaseenemy = 0;
        if (increaseenemy + 20 == seconds1 || increaseenemy + 20 == seconds2)
        {
            enemyCount += 2;
            increaseenemy += 20;
        }

        /////////////////////////////////

        ////////////////////////////////////
        static int lastSpeedIncrease = 0;
        if (seconds1 - lastSpeedIncrease >= 20 || seconds2 - lastSpeedIncrease >= 20)
        {
            for (int i = 0; i < enemyCount; i++)
            {
                if (a[i].dx > 0)
                    a[i].dx += 1;
                if (a[i].dx < 0)
                    a[i].dx -= 1;
                if (a[i].dy > 0)
                    a[i].dy += 1;
                if (a[i].dy < 0)
                    a[i].dy -= 1;
            }
            if (P1CAlive)
                lastSpeedIncrease = seconds1;
            else
                lastSpeedIncrease = seconds2;
        }
        //////////////////////////////////////
        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();

            if (e.type == Event::KeyPressed)
                if (e.key.code == Keyboard::Escape)
                {
                    for (int i = 1; i < M - 1; i++)
                        for (int j = 1; j < N - 1; j++)
                            grid[i][j] = 0;

                    x = 0;
                    y = 0;
                    dx = 0;
                    dy = 0;
                    x1 = 39;
                    y1 = 0;
                    dx1 = 0;
                    dy1 = 0;
                    Game = true;
                    P1CAlive = true;
                    P2CAlive = true;
                    isHighScore1 = false;
                    isHighScore2 = false;
                    gametime1.restart();
                    gametime2.restart();
                    freezeClock1.restart();
                    freezeClock2.restart();
                    score1 = 0;
                    score2 = 0;
                    powerUps1 = 0;
                    powerUps2 = 0;
                    for (int i = 0; i < enemyCount; i++)
                    {
                        a[i].resetSpeed();
                    }
                }
            if (P1CAlive)
            {
                if (Keyboard::isKeyPressed(Keyboard::Num1) && powerUps1 > 0 && !enemiesFrozen)
                {
                    powerupSound.play();
                    powerUpUsed1 = true;
                    freezeClock1.restart();
                    enemiesFrozen = true;
                    player2Frozen = true;
                    powerUps1--;
                }
            }
            if (P2CAlive)
            {
                if (Keyboard::isKeyPressed(Keyboard::Num2) && powerUps2 > 0 && !enemiesFrozen)
                {
                    powerupSound.play();
                    powerUpUsed2 = true;
                    freezeClock2.restart();
                    enemiesFrozen = true;
                    player1Frozen = true;
                    powerUps2--;
                }
            }
            if (state == gameover)
            {
                // std::cout <<"gameover successfully displayed"<< "\n";

                if (e.type == Event::KeyPressed)
                {
                    if (e.key.code == Keyboard::Enter)
                    {
                        state = score_board;
                    }
                }
            }
            if (state == score_board)
            {
                // std::cout <<"score board successfully displayed"<< "\n";

                if (e.type == Event::KeyPressed)
                {
                    if (e.key.code == Keyboard::Num0)
                    {
                        state = end_menu;
                    }
                }
            }
            if (state == end_menu)
            {
                // std::cout <<"score board successfully displayed"<< "\n";

                if (e.type == Event::KeyPressed)
                {
                    if (e.key.code == Keyboard::Num1)
                    {
                        for (int i = 1; i < M - 1; i++)
                            for (int j = 1; j < N - 1; j++)
                                grid[i][j] = 0;

                        runTwoPlayerContinuesMode();
                    }
                    else if (e.key.code == Keyboard::Escape)
                    {
                        window.close();
                    }
                    else if (e.key.code == Keyboard::Num2)
                    {
                        for (int i = 1; i < M - 1; i++)
                            for (int j = 1; j < N - 1; j++)
                                grid[i][j] = 0;

                        x = 0;
                        y = 0;
                        dx = 0;
                        dy = 0;
                        x1 = 39;
                        y1 = 0;
                        dx1 = 0;
                        dy1 = 0;
                        Game = true;
                        P1CAlive = true;
                        P2CAlive = true;
                        powerUps1 = 0;
                        powerUps2 = 0;
                        for (int i = 0; i < enemyCount; i++)
                        {
                            a[i].resetSpeed();
                        }
                        main();
                    }
                }
            }
        }

        if (!Game)
            continue;

        // Movement controls
        if (P1CAlive)
        {
            if (Keyboard::isKeyPressed(Keyboard::Left))
            {
                dx = -1;
                dy = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Right))
            {
                dx = 1;
                dy = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::Up))
            {
                dx = 0;
                dy = -1;
            }
            if (Keyboard::isKeyPressed(Keyboard::Down))
            {
                dx = 0;
                dy = 1;
            }
        }

        if (P2CAlive)
        {
            if (Keyboard::isKeyPressed(Keyboard::A))
            {
                dx1 = -1;
                dy1 = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::D))
            {
                dx1 = 1;
                dy1 = 0;
            }
            if (Keyboard::isKeyPressed(Keyboard::W))
            {
                dx1 = 0;
                dy1 = -1;
            }
            if (Keyboard::isKeyPressed(Keyboard::S))
            {
                dx1 = 0;
                dy1 = 1;
            }
        }
        if (timer > delay)
        {
            if (P1CAlive && !player1Frozen)
            {
                x += dx;
                y += dy;
                x = std::clamp(x, 0, N - 1);
                y = std::clamp(y, 0, M - 1);
                if (grid[y][x] == 3 || grid[y][x] == 5)
                {
                    playerdieSound.play();
                    P1CAlive = false;
                }
                //////////////////////////////////////////////////
                static int counttile1 = 0;
                static int doublebonus1 = 0;
                static bool bonus1 = false;

                if (grid[y][x] == 0)
                {
                    playerSound.play();

                    grid[y][x] = 2;
                    counttile1++;

                    if (doublebonus1 < 3 && counttile1 >= 10)
                    {
                        score1 += 2;
                        bonus1 = true;
                    }
                    else if (doublebonus1 >= 3 && doublebonus1 < 5 && counttile1 >= 5)
                    {
                        score1 += 2;
                        bonus1 = true;
                    }
                    else if (doublebonus1 >= 5 && counttile1 >= 5)
                    {
                        score1 += 4;
                        bonus1 = true;
                    }
                    else
                    {
                        score1 += 1;
                    }

                    while (score1 >= nextPowerUpScore1)
                    {
                        powerUps1++;
                        if (score1 == 50)
                            nextPowerUpScore1 += 20;
                        else
                            nextPowerUpScore1 += 30;
                    }
                }

                if (grid[y][x] == 1)
                {
                    counttile1 = 0;
                    if (bonus1 == true)
                    {
                        doublebonus1++;
                    }

                    bonus1 = false;
                }
                ////////////////////////////////////////////////
            }

            if (P2CAlive && !player2Frozen)
            {
                x1 += dx1;
                y1 += dy1;
                x1 = std::clamp(x1, 0, N - 1);
                y1 = std::clamp(y1, 0, M - 1);
                if (grid[y1][x1] == 2 || grid[y1][x1] == 4)
                {
                    playerdieSound.play();
                    P2CAlive = false;
                }
                //////////////////////////////////////////////////
                static int counttile2 = 0;
                static int doublebonus2 = 0;
                static bool bonus2 = false;

                if (grid[y1][x1] == 0)
                {
                    playerSound.play();

                    grid[y1][x1] = 3;
                    counttile2++;

                    if (doublebonus2 < 3 && counttile2 >= 10)
                    {
                        score2 += 2;
                        bonus2 = true;
                    }
                    else if (doublebonus2 >= 3 && doublebonus2 < 5 && counttile2 >= 5)
                    {
                        score2 += 2;
                        bonus2 = true;
                    }
                    else if (doublebonus2 >= 5 && counttile2 >= 5)
                    {
                        score2 += 4;
                        bonus2 = true;
                    }
                    else
                    {
                        score2 += 1;
                    }

                    while (score2 >= nextPowerUpScore2)
                    {
                        powerUps2++;
                        if (score2 == 50)
                            nextPowerUpScore2 += 20;
                        else
                            nextPowerUpScore2 += 30;
                    }
                }

                if (grid[y1][x1] == 1)
                {
                    counttile2 = 0;
                    if (bonus2 == true)
                    {
                        doublebonus2++;
                    }

                    bonus2 = false;
                }
                ////////////////////////////////////////////////
            }

            timer = 0;
        }

        if (!enemiesFrozen)
            for (int i = 0; i < enemyCount; i++)
                a[i].move();
        //////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////

        if (!patternChanged && clock.getElapsedTime().asSeconds() >= 30)
        {
            for (int i = 0; i < enemyCount / 2; ++i)
            {
                a[i].patternID = 1; // e.g., switch to sinusoidal
            }
            patternChanged = true;
        }
        //////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////

        if (player2Frozen)
        {
            if (freezeClock1.getElapsedTime().asSeconds() >= 3)
            {
                enemiesFrozen = false; // Resume enemy movement
                player2Frozen = false;
            }
        }
        if (player1Frozen)
        {
            if (freezeClock2.getElapsedTime().asSeconds() >= 3)
            {
                enemiesFrozen = false; // Resume enemy movement
                player1Frozen = false;
            }
        }

        if (P1CAlive && (grid[y][x] == 1 || grid[y][x] == 4))
        {
            dx = dy = 0;

            // Mark all enemy-accessible areas as -1
            for (int i = 0; i < enemyCount; i++)
                dropCP1(a[i].y / ts, a[i].x / ts);

            // Fill enclosed areas and reset others
            for (int i = 0; i < M; i++)
            {
                for (int j = 0; j < N; j++)
                {
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    if (grid[i][j] == 2)
                        grid[i][j] = 4;
                }
            }
        }

        if (P2CAlive && grid[y1][x1] == 1 || grid[y1][x1] == 5)
        {
            dx1 = dy1 = 0;

            // Mark all enemy-accessible areas as -1
            for (int i = 0; i < enemyCount; i++)
                dropCP2(a[i].y / ts, a[i].x / ts);

            // Fill enclosed areas and reset others
            for (int i = 0; i < M; i++)
            {
                for (int j = 0; j < N; j++)
                {
                     if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    if (grid[i][j] == 3)
                        grid[i][j] = 5;
                }
            }
        }

        // Enemy collision kills
        for (int i = 0; i < enemyCount; i++)
        {
            int ex = a[i].x / ts;
            int ey = a[i].y / ts;
            for (int dy = -1; dy <= 1; dy++)
            {
                for (int dx = -1; dx <= 1; dx++)
                {
                    int ny = ey + dy;
                    int nx = ex + dx;
                    if (ny >= 0 && ny < M && nx >= 0 && nx < N)
                    {
                        if (grid[ny][nx] == 2 && P1CAlive)
                        {
                            playerdieSound.play();

                            P1CAlive = false;
                            dx = dy = 0;
                        }
                        if (grid[ny][nx] == 3 && P2CAlive)
                        {
                            playerdieSound.play();

                            P2CAlive = false;
                            dx1 = dy1 = 0;
                        }
                    }
                }
            }
        }

        // Only end game if both are dead
        Game = P1CAlive || P2CAlive;

        window.clear(sf::Color(25, 25, 112));

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0)
                    continue;
                if (grid[i][j] == 1)
                    sTile.setTextureRect(IntRect(0, 0, ts, ts)); // Boundary(SkyBlue)
                if (grid[i][j] == 2)
                    sTile.setTextureRect(IntRect(36, 0, ts, ts)); // P1 trail(Red)
                if (grid[i][j] == 3)
                    sTile.setTextureRect(IntRect(54, 0, ts, ts)); // P2 trail(Green)
                if (grid[i][j] == 4)
                    sTile.setTextureRect(IntRect(18, 0, ts, ts)); // P1 solid(purple)
                if (grid[i][j] == 5)
                    sTile.setTextureRect(IntRect(72, 0, ts, ts)); // P2 solid(Yellow)

                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }

        if (P1CAlive)
        {
            sTile.setTextureRect(IntRect(36, 0, ts, ts)); // P1(Red)
            sTile.setPosition(x * ts, y * ts);
            window.draw(sTile);
        }

        if (P2CAlive)
        {
            sTile.setTextureRect(IntRect(54, 0, ts, ts)); // P2(Green)
            sTile.setPosition(x1 * ts, y1 * ts);
            window.draw(sTile);
        }

        sEnemy.rotate(10);
        for (int i = 0; i < enemyCount; i++)
        {
            sEnemy.setPosition(a[i].x, a[i].y);
            window.draw(sEnemy);
        }
        if (P1CAlive & P2CAlive)
            window.draw(Time1);
        else if (!P2CAlive)
            window.draw(Time1);
        else if (!P1CAlive)
            window.draw(Time2);

        if (!Game)
        {
            fScore1.setString("Score of Player 1: " + std::to_string(score1));
            fScore2.setString("Score of Player 2: " + std::to_string(score2));
            fTime1.setString("Time of Player 1: " + std::to_string(seconds2));
            fTime2.setString("Time of Player 2: " + std::to_string(seconds2));

            if (score1 > score2)
            {
                int n = score1 - score2;
                WinnerText1.setString("Player 1 wins by points: " + std::to_string(n));
            }
            else
            {
                int n = score2 - score1;
                WinnerText1.setString("PLayer 2 wins by points: " + std::to_string(n));
            }
            state = gameover;
        }
        if (!Game)
        {
            loadScoresFromFile("scoreboard.txt");
            bool changed = insertNewScore(score1, seconds1);
            if (changed)
                saveScoresToFile("scoreboard.txt");
            isHighScore1 = changed;
            changed = insertNewScore(score2, seconds2);
            if (changed)
                saveScoresToFile("scoreboard.txt");
            isHighScore2 = changed;
        }
        if (!Game)
        {
            gameoverSound.play();
            window.draw(sGameover);

            if (isHighScore1)
            {
                window.draw(highScoreText1);
            }
            if (isHighScore2)
            {
                window.draw(highScoreText2);
            }
        }
        if (state == score_board)
        {
            window.clear(sf::Color(25, 25, 112));
            window.draw(sMenu);
            window.draw(scoreboard);
            window.draw(fScore1);
            window.draw(fScore2);
            window.draw(fTime1);
            window.draw(fTime2);
            window.display();
        }
        else if (state == end_menu)
        {
            window.clear(sf::Color(25, 25, 112));
            window.draw(sMenu);
            window.draw(endMenu);
            window.draw(restartText);
            window.draw(backToMode);
            window.draw(endExitText);
            window.display();
        }
        else
        {

            window.draw(Score1);
            window.draw(Score2);
            window.draw(powerText1);
            window.draw(powerText2);
            window.display();
        }
    }
}
