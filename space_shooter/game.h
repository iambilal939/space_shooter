#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Game
{
private:
    sf::RenderWindow window;

    // Textures must stay alive while sprites use them
    sf::Texture playerTexture;
    sf::Texture enemyTexture;

    sf::Sprite player;

    std::vector<sf::RectangleShape> bullets;
    std::vector<sf::Sprite> enemies;

    sf::Clock clock;
    sf::Clock enemyClock;

    float playerSpeed = 300.0f;
    float bulletSpeed = 500.0f;
    float enemySpeed = 120.0f;

    int score = 0;
    bool gameOver = false;

    void processEvents();
    void update(float deltaTime);
    void draw();

    void shoot();
    void spawnEnemy();

public:
    Game();
    void run();
};