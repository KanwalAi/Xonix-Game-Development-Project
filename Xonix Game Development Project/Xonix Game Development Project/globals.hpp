#ifndef GLOBALS_HPP
#define GLOBALS_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

const int M = 25;
const int N = 40;
extern sf::SoundBuffer gameoverBuffer;
extern sf::Sound gameoverSound;
extern sf::SoundBuffer playerdieBuffer;
extern sf::Sound playerdieSound;
extern sf::SoundBuffer playerBuffer;
extern sf::Sound playerSound;
extern sf::SoundBuffer powerupBuffer;
extern sf::Sound powerupSound;

extern int ts;           // Declare ts
extern int x, y, dx, dy; // Declare all needed vars
extern int grid[M][N];   // Declare grid
extern sf::RenderWindow window;
extern sf::Texture t1;
extern sf::Texture t2;
extern sf::Texture t3;
const int MAX_ENTRIES = 5;
extern int topScores[MAX_ENTRIES];
extern float topTimes[MAX_ENTRIES];

void loadScoresFromFile(const char *filename);
void saveScoresToFile(const char *filename);
bool insertNewScore(int score, float timeTaken);
#endif
