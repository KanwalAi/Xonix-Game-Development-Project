#include "globals.hpp"
#include <fstream>
#include <iomanip>
#include <SFML/Audio.hpp>

int ts = 18;
int x = 0, y = 0, dx = 0, dy = 0;
int grid[M][N] = {0};
sf::SoundBuffer gameoverBuffer;
sf::Sound gameoverSound;
sf::SoundBuffer playerdieBuffer;
sf::Sound playerdieSound;
sf::SoundBuffer playerBuffer;
sf::Sound playerSound;
sf::SoundBuffer powerupBuffer;
sf::Sound powerupSound;

sf::RenderWindow window(sf::VideoMode(720, 450), "Xonix");

sf::Texture t1;
sf::Texture t2;
sf::Texture t3;
int topScores[MAX_ENTRIES];
float topTimes[MAX_ENTRIES];

void loadScoresFromFile(const char *filename)
{
    std::ifstream file(filename);
    for (int i = 0; i < MAX_ENTRIES; ++i)
    {
        topScores[i] = 0;
        topTimes[i] = 0;
    }

    if (!file.is_open())
        return;

    for (int i = 0; i < MAX_ENTRIES && file >> topScores[i] >> topTimes[i]; ++i)
        ;
    file.close(); // moved outside loop
}

void saveScoresToFile(const char *filename)
{
    std::ofstream file(filename);
    for (int i = 0; i < MAX_ENTRIES; ++i)
    {
        file << topScores[i] << " " << std::fixed << std::setprecision(2) << topTimes[i] << "\n";
    }
    file.close();
}

bool insertNewScore(int score, float timeTaken)
{
    for (int i = 0; i < MAX_ENTRIES; ++i)
    {
        if (score > topScores[i])
        {
            for (int j = MAX_ENTRIES - 1; j > i; --j)
            {
                topScores[j] = topScores[j - 1];
                topTimes[j] = topTimes[j - 1];
            }
            topScores[i] = score;
            topTimes[i] = timeTaken;
            return true;
        }
    }
    return false;
}