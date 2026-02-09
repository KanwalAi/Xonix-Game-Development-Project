#include <SFML/Graphics.hpp>
#include <time.h>
#include "one_player_continues_mode.hpp"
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

    bool zigDirection; // for zigzag pattern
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

void dropC(int y, int x)
{
    if (grid[y][x] == 0)
        grid[y][x] = -1;
    if (grid[y - 1][x] == 0)
        dropC(y - 1, x);
    if (grid[y + 1][x] == 0)
        dropC(y + 1, x);
    if (grid[y][x - 1] == 0)
        dropC(y, x - 1);
    if (grid[y][x + 1] == 0)
        dropC(y, x + 1);
}
int enemyCount = 2;
enum Gamestate
{
    gametrue,
    score_board,
    end_menu,
    gameover

};
void runOnePlayerContinuesMode()
{
    bool isHighScore = false;
    Gamestate state;
    bool patternChanged = false;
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

    Texture tMenu;
    t2.loadFromFile("images/gameover.png");
    Sprite sMenu(tMenu);
    sMenu.setPosition(0, 0);
    sMenu.setScale(
        static_cast<float>(window.getSize().x) / tMenu.getSize().x,
        static_cast<float>(window.getSize().y) / tMenu.getSize().y);

    Font font;
    if (!font.loadFromFile("fonts/fonts.ttf"))
    {
        return; // Handle error
    }
    int score = 0;
    static int powerUps = 0;
    bool powerUpUsed = false;
    Clock freezeClock;
    bool enemiesFrozen = false;
    static int nextPowerUpScore = 50;
    Sprite sTile(t1), sGameover(t2), sEnemy(t3);
    sGameover.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);
    Enemy a[10];
    Text Score("Score of Player:", font, 20);
    Score.setFillColor(Color::White);
    Score.setPosition(30, 20);
    Score.setStyle(Text::Bold);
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

    Text fScore("Score of Player:", font, 24);
    fScore.setFillColor(Color::White); // RGB value of puple
    fScore.setPosition(150, 180);

    Text fTime("Game completed in (Seconds):", font, 24);
    fTime.setFillColor(Color::White); // RGB value
    fTime.setPosition(150, 240);
    Text powerText;
    powerText.setFont(font);
    powerText.setCharacterSize(20);
    powerText.setFillColor(Color::Yellow);
    powerText.setPosition(550, 20);

    Text highScoreText;
    highScoreText.setFont(font);
    highScoreText.setCharacterSize(30);
    highScoreText.setFillColor(Color::Yellow);
    highScoreText.setString("New High Score!");
    highScoreText.setPosition(100, 400);

    bool Game = true;
    int x = 0, y = 0, dx = 0, dy = 0;
    float timer = 0, delay = 0.07;
    Clock clock;
    Clock gametime;
    Text Time("Time:", font, 20);
    Time.setFillColor(Color::White);
    Time.setPosition(300, 20);
    Time.setStyle(Text::Bold);
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
                grid[i][j] = 1;
    Event e;

    while (window.isOpen())
    {

        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer += time;
        int seconds = static_cast<int>(gametime.getElapsedTime().asSeconds());
        Time.setString("Time: " + std::to_string(seconds));
        Score.setString("Score: " + std::to_string(score));
        powerText.setString("Power-Ups: " + std::to_string(powerUps));

        ///////////////////////////////////

        static int increaseenemy = 0;
        if (increaseenemy + 20 == seconds)
        {
            enemyCount += 2;
            increaseenemy += 20;
        }

        /////////////////////////////////

        ////////////////////////////////////
        static int lastSpeedIncrease = 0;
        if (seconds - lastSpeedIncrease >= 20)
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
            lastSpeedIncrease = seconds;
        }
        //////////////////////////////////////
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

                    x = 10;
                    y = 0;
                    Game = true;
                    score = 0;
                    clock.restart();
                    freezeClock.restart();
                    powerUps = 0;
                    gametime.restart();
                    for (int i = 0; i < enemyCount; i++)
                    {
                        a[i].resetSpeed();
                    }
                }
            if (Keyboard::isKeyPressed(Keyboard::P) && powerUps > 0 && !enemiesFrozen)
            {
                powerupSound.play();
                powerUpUsed = true;
                freezeClock.restart();
                enemiesFrozen = true;
                powerUps--;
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

                        runOnePlayerContinuesMode();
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

                        x = 10;
                        y = 0;
                        Game = true;
                        score = 0;
                        clock.restart();
                        freezeClock.restart();
                        powerUps = 0;
                        gametime.restart();
                        for (int i = 0; i < enemyCount; i++)
                        {
                            a[i].resetSpeed();
                        }
                        main();
                    }
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            dx = -1;
            dy = 0;
        };
        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            dx = 1;
            dy = 0;
        };
        if (Keyboard::isKeyPressed(Keyboard::Up))
        {
            dx = 0;
            dy = -1;
        };
        if (Keyboard::isKeyPressed(Keyboard::Down))
        {
            dx = 0;
            dy = 1;
        };

        if (!Game)
            continue;

        if (timer > delay)
        {
            x += dx;
            y += dy;

            if (x < 0)
                x = 0;
            if (x > N - 1)
                x = N - 1;
            if (y < 0)
                y = 0;
            if (y > M - 1)
                y = M - 1;

            if (grid[y][x] == 2)
            {
                playerdieSound.play();
                Game = false;
            }
            //////////////////////////////////////////////////
            static int counttile = 0;
            static int doublebonus = 0;
            static bool bonus = false;

            if (grid[y][x] == 0)
            {
                playerSound.play();

                grid[y][x] = 2;
                counttile++;

                if (doublebonus < 3 && counttile >= 10)
                {
                    score += 2;
                    bonus = true;
                }
                else if (doublebonus >= 3 && doublebonus < 5 && counttile >= 5)
                {
                    score += 2;
                    bonus = true;
                }
                else if (doublebonus >= 5 && counttile >= 5)
                {
                    score += 4;
                    bonus = true;
                }
                else
                {
                    score += 1;
                }

                if (score >= nextPowerUpScore)
                {
                    if (score == 50)
                        nextPowerUpScore += 20;
                    else
                        nextPowerUpScore += 30;
                    powerUps++;
                }
            }

            if (grid[y][x] == 1)
            {
                counttile = 0;
                if (bonus == true)
                {
                    doublebonus++;
                }

                bonus = false;
            }
            ////////////////////////////////////////////////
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
            int indices[enemyCount];
            for (int i = 0; i < enemyCount; ++i)
                indices[i] = i;

            // Shuffle the indices array using Fisher-Yates
            for (int i = enemyCount - 1; i > 0; --i)
            {
                int j = rand() % (i + 1);
                std::swap(indices[i], indices[j]);
            }

            // Change pattern of random half
            for (int i = 0; i < enemyCount / 2; ++i)
            {
                a[indices[i]].patternID = 1; // switch to sinusoidal
            }

            patternChanged = true;
        }

        //////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////

        if (enemiesFrozen)
        {
            if (freezeClock.getElapsedTime().asSeconds() >= 3)
            {
                enemiesFrozen = false; // Resume enemy movement
            }
        }
        if (grid[y][x] == 1)
        {
            dx = dy = 0;

            for (int i = 0; i < enemyCount; i++)
                dropC(a[i].y / ts, a[i].x / ts);

            for (int i = 0; i < M; i++)
                for (int j = 0; j < N; j++)
                    if (grid[i][j] == -1)
                        grid[i][j] = 0;
                    else
                        grid[i][j] = 1;
        }

        for (int i = 0; i < enemyCount; i++)
            if (grid[a[i].y / ts][a[i].x / ts] == 2)
            {
                playerdieSound.play();
                Game = false;
            }
        window.clear(sf::Color(25, 25, 112));

        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++)
            {
                if (grid[i][j] == 0)
                    continue;
                if (grid[i][j] == 1)
                    sTile.setTextureRect(IntRect(0, 0, ts, ts));
                if (grid[i][j] == 2)
                    sTile.setTextureRect(IntRect(54, 0, ts, ts));
                sTile.setPosition(j * ts, i * ts);
                window.draw(sTile);
            }

        sTile.setTextureRect(IntRect(36, 0, ts, ts));
        sTile.setPosition(x * ts, y * ts);
        window.draw(sTile);

        sEnemy.rotate(10);
        for (int i = 0; i < enemyCount; i++)
        {
            sEnemy.setPosition(a[i].x, a[i].y);
            window.draw(sEnemy);
        }

        if (!Game)
        {
            fTime.setString("Time: " + std::to_string(seconds));
            fScore.setString("Score: " + std::to_string(score));
            state = gameover;
        }
        if (!Game)
        {
            loadScoresFromFile("scoreboard.txt");
            bool changed = insertNewScore(score, seconds);
            if (changed)
                saveScoresToFile("scoreboard.txt");
            isHighScore = changed;
        }

        if (state == gameover)
        {
            gameoverSound.play();
            window.clear(sf::Color(25, 25, 112));
            window.draw(sGameover);
            if (isHighScore)
            {
                window.draw(highScoreText);
            }
            window.display();
        }
        if (state == score_board)
        {
            window.clear(sf::Color(25, 25, 112));
            window.draw(sMenu);
            window.draw(scoreboard);
            window.draw(fScore);
            window.draw(fTime);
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

            window.draw(Time);
            window.draw(Score);
            window.draw(powerText);
            window.display();
        }
    }
}
