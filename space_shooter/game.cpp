#include "game.h"

#include <cstdlib>
#include <ctime>
#include <string>

Game::Game()
    : window(sf::VideoMode(800, 600), "Space Shooter")
{
    window.setFramerateLimit(60);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Load player texture
    if (!playerTexture.loadFromFile("assets/player.png"))
    {
        window.close();
        return;
    }

    // Load enemy texture
    if (!enemyTexture.loadFromFile("assets/enemy.png"))
    {
        window.close();
        return;
    }

    // Setup player sprite
    player.setTexture(playerTexture);

    player.setScale(
        50.0f / playerTexture.getSize().x,
        50.0f / playerTexture.getSize().y
    );

    player.setPosition(375, 520);
}

// Main game loop
void Game::run()
{
    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        processEvents();

        if (!gameOver)
        {
            update(deltaTime);
        }

        draw();
    }
}

// Handle keyboard and window events
void Game::processEvents()
{
    sf::Event event;

    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }

        if (!gameOver &&
            event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Space)
        {
            shoot();
        }
    }
}

// Update game objects
void Game::update(float deltaTime)
{
    // PLAYER MOVEMENT

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
        player.move(-playerSpeed * deltaTime, 0);
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
        player.move(playerSpeed * deltaTime, 0);
    }

    // Keep player inside window

    if (player.getPosition().x < 0)
    {
        player.setPosition(0, player.getPosition().y);
    }

    if (player.getPosition().x + player.getGlobalBounds().width > 800)
    {
        player.setPosition(
            800 - player.getGlobalBounds().width,
            player.getPosition().y
        );
    }

    // MOVE BULLETS

    for (auto& bullet : bullets)
    {
        bullet.move(0, -bulletSpeed * deltaTime);
    }

    // Remove bullets outside screen

    for (int i = static_cast<int>(bullets.size()) - 1; i >= 0; i--)
    {
        if (bullets[i].getPosition().y < 0)
        {
            bullets.erase(bullets.begin() + i);
        }
    }

    // SPAWN ENEMIES

    if (enemyClock.getElapsedTime().asSeconds() > 1.0f)
    {
        spawnEnemy();
        enemyClock.restart();
    }

    // MOVE ENEMIES

    for (auto& enemy : enemies)
    {
        enemy.move(0, enemySpeed * deltaTime);

        if (enemy.getPosition().y > 570)
        {
            gameOver = true;

            window.setTitle(
                "GAME OVER | Final Score: " + std::to_string(score)
            );

            break;
        }
    }

    if (gameOver)
        return;

    // BULLET AND ENEMY COLLISION

    for (int i = static_cast<int>(enemies.size()) - 1; i >= 0; i--)
    {
        for (int j = static_cast<int>(bullets.size()) - 1; j >= 0; j--)
        {
            if (enemies[i].getGlobalBounds().intersects(
                bullets[j].getGlobalBounds()))
            {
                // Remove enemy
                enemies.erase(enemies.begin() + i);

                // Remove bullet
                bullets.erase(bullets.begin() + j);

                // Increase score
                score++;

                window.setTitle(
                    "Space Shooter | Score: " + std::to_string(score)
                );

                break;
            }
        }
    }
}

// SHOOT BULLETS
void Game::shoot()
{
    sf::RectangleShape bullet;

    bullet.setSize(sf::Vector2f(6, 15));
    bullet.setFillColor(sf::Color::Yellow);

    bullet.setPosition(
        player.getPosition().x + player.getGlobalBounds().width / 2 - 3,
        player.getPosition().y
    );

    bullets.push_back(bullet);
}

// SPAWN ENEMIES
void Game::spawnEnemy()
{
    sf::Sprite enemy;

    enemy.setTexture(enemyTexture);

    enemy.setScale(
        40.0f / enemyTexture.getSize().x,
        40.0f / enemyTexture.getSize().y
    );

    int maxX = static_cast<int>(
        800 - enemy.getGlobalBounds().width
        );

    int x = std::rand() % (maxX + 1);

    enemy.setPosition(static_cast<float>(x), 0);

    enemies.push_back(enemy);
}

// DRAW EVERYTHING
void Game::draw()
{
    window.clear(sf::Color(10, 10, 30));

    // Draw player
    window.draw(player);

    // Draw bullets
    for (auto& bullet : bullets)
    {
        window.draw(bullet);
    }

    // Draw enemies
    for (auto& enemy : enemies)
    {
        window.draw(enemy);
    }

    window.display();
}