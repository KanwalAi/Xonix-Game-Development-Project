#include <SFML/Graphics.hpp>
#include <time.h>
#include <string>
#include "globals.hpp"
#include "one_player_mode.hpp"
#include "two_player_mode.hpp"
#include "one_player_continues_mode.hpp"
#include "two_player_continues_mode.hpp"
#include <iostream>
using namespace sf;
enum GameState
{
  MENU,
  difficult,
  medium,
  easy,
  continues,
  SELECT_MODE,
  SELECT_LEVEL,
  SELECT_LEVEL1,
  GAME_OVER,
  SCORE_BOARD,
  END_MENU,
  oneplayereasymode,
  twoplayereasymode,
  oneplayermediummode,
  twoplayermediummode,
  oneplayerdifficultmode,
  twoplayerdifficultmode,
  oneplayercontinuesmode,
  twoplayercontinuesmode

};
int main()
{
  srand(time(0));
  window.setFramerateLimit(60);
  Texture tMenu;
  t1.loadFromFile("images/tiles.png");
  t2.loadFromFile("images/gameover.png");
  t3.loadFromFile("images/enemy.png");
  tMenu.loadFromFile("images/start.png");
  Sprite sMenu(tMenu);
  sMenu.setPosition(0, 0);
  sMenu.setScale(
      static_cast<float>(window.getSize().x) / tMenu.getSize().x,
      static_cast<float>(window.getSize().y) / tMenu.getSize().y);

  // Load font
  Font font;
  if (!font.loadFromFile("fonts/fonts.ttf"))
  {
    return -1; // Handle error
  }
  Text title("XONIX GAME", font, 80);
  title.setPosition(180, 50);
  title.setFillColor(Color::White);

  Text playText("1.Play", font, 50);
  playText.setFillColor(Color::White);
  playText.setPosition(window.getSize().x / 2 - playText.getGlobalBounds().width / 2, window.getSize().y / 2 - 90);

  Text exitText("2.Exit", font, 50);
  exitText.setFillColor(Color::White);
  exitText.setPosition(window.getSize().x / 2 - exitText.getGlobalBounds().width / 2, window.getSize().y / 2);

  Text modeText("Mode", font, 70);
  modeText.setPosition(250, 50);
  modeText.setFillColor(sf::Color(128, 0, 128));
  // for mode selection
  Text singlePlayerOption("1. Single Player", font, 30);
  singlePlayerOption.setPosition(250, 180);

  Text twoPlayersOption("2. Two Players", font, 30);
  twoPlayersOption.setPosition(250, 220);

  Text backText("3. Back to Menu", font, 30);
  backText.setPosition(250, 260);

  // for level and difficulty selection
  Text levelText("LEVEL", font, 70);
  levelText.setPosition(260, 50);
  levelText.setFillColor(sf::Color(128, 0, 128));

  Text easylevel("1. Easy", font, 30);
  easylevel.setPosition(260, 180);

  Text mediumlevel("2. Medium", font, 30);
  mediumlevel.setPosition(260, 220);

  Text difficultlevel("3. Hard", font, 30);
  difficultlevel.setPosition(260, 260);

  Text continueslevel("4. Continues", font, 30);
  continueslevel.setPosition(260, 300);

  Text backToMode("5. Back to Mode", font, 30);
  backToMode.setPosition(260, 340);
  // score board shon before end menu
  Text scoreboard("Final Score", font, 70);
  scoreboard.setPosition(260, 50);
  scoreboard.setFillColor(sf::Color(128, 0, 128));

  GameState state = MENU;
  while (window.isOpen())
  {
    Event e;
    while (window.pollEvent(e))
    {
      if (e.type == Event::Closed)
        window.close();

      if (state == MENU)
      {
        if (e.type == Event::KeyPressed)
        {
          if (e.key.code == Keyboard::Num1)
          {
            state = SELECT_MODE; // Exit the game
          }
          else if (e.key.code == Keyboard::Num2)
          {
            window.close(); // Exit the game
          }
        }
      }
      else if (state == SELECT_MODE)
      {
        // Handle input for modes
        if (e.type == Event::KeyPressed)
        {
          if (e.key.code == Keyboard::Num1)
          {
            // playerCount=1;
            // reset game setup
            state = SELECT_LEVEL;
          }
          else if (e.key.code == Keyboard::Num2)
          {
            // playerCount=2;
            //  (2-player logic later)
            state = SELECT_LEVEL1;
          }
          else if (e.key.code == Keyboard::Num3)
          {
            state = MENU;
          }
        }
      }

      else if (state == SELECT_LEVEL)
      {

        // Handle input for modes
        if (e.type == Event::KeyPressed)
        {
          if (e.key.code == Keyboard::Num1)
          {
            state = oneplayereasymode;
          }
          else if (e.key.code == Keyboard::Num2)
          {
            state = oneplayermediummode;
          }
          else if (e.key.code == Keyboard::Num3)
          {
            state = oneplayerdifficultmode;
          }
          else if (e.key.code == Keyboard::Num4)
          {
            state = oneplayercontinuesmode;
          }
          else if (e.key.code == Keyboard::Num5)
          {
            state = SELECT_MODE;
          }
        }
      }
      else if (state == SELECT_LEVEL1)
      {

        // Handle input for modes
        if (e.type == Event::KeyPressed)
        {
          if (e.key.code == Keyboard::Num1)
          {
            state = twoplayereasymode;
          }
          else if (e.key.code == Keyboard::Num2)
          {
            state = twoplayermediummode;
          }
          else if (e.key.code == Keyboard::Num3)
          {
            state = twoplayerdifficultmode;
          }
          else if (e.key.code == Keyboard::Num4)
          {
            state = twoplayercontinuesmode;
          }
          else if (e.key.code == Keyboard::Num5)
          {
            state = SELECT_MODE;
          }
        }
      }
      else if (state == oneplayereasymode)
      {

        runOnePlayerMode(2);
      }

      else if (state == oneplayermediummode)
      {
        runOnePlayerMode(4);
      }
      else if (state == oneplayerdifficultmode)
      {
        runOnePlayerMode(6);
      }
      else if (state == oneplayercontinuesmode)
      {
        runOnePlayerContinuesMode();
      }
      else if (state == twoplayereasymode)
      {
        runTwoPlayerMode(2);
      }
      else if (state == twoplayermediummode)
      {
        runTwoPlayerMode(4);
      }
      else if (state == twoplayerdifficultmode)
      {
        runTwoPlayerMode(6);
      }
      else if (state == twoplayercontinuesmode)
      {
        runTwoPlayerContinuesMode();
      }
        }

    if (state == MENU)
    {
      window.clear();
      window.draw(sMenu);
      window.draw(title);
      window.draw(playText);
      window.draw(exitText);
      window.display();
    }
    else if (state == SELECT_MODE)
    {

      window.clear(sf::Color(25, 25, 112));
      window.draw(modeText);
      window.draw(singlePlayerOption);
      window.draw(twoPlayersOption);
      window.draw(backText);
      window.display();
    }
    else if (state == SELECT_LEVEL)
    {

      window.clear(sf::Color(25, 25, 112));
      window.draw(levelText);
      window.draw(easylevel);
      window.draw(mediumlevel);
      window.draw(difficultlevel);
      window.draw(continueslevel);
      window.draw(backToMode);
      window.display();
    }
    else if (state == SELECT_LEVEL1)
    {

      window.clear(sf::Color(25, 25, 112));
      window.draw(levelText);
      window.draw(easylevel);
      window.draw(mediumlevel);
      window.draw(difficultlevel);
      window.draw(continueslevel);
      window.draw(backToMode);
      window.display();
    }
  }

  return 0;
}
