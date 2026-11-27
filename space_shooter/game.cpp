#include "game.h"
#include <cstdlib>
#include <string>
#include <ctime>

Game::Game()
    : window(sf::VideoMode(800, 600), "Space Shooter")
{
    window.setFramerateLimit(60);

    // Load player image
    if (!playerTexture.loadFromFile("assets/player.png"))
    {
        window.close();
        return;
    }

    // Load enemy image
    if (!enemyTexture.loadFromFile("assets/enemy.png"))
    {
        window.close();
        return;
    }

    // Set player image
    player.setTexture(playerTexture);

    player.setScale(
        50.0f / playerTexture.getSize().x,
        50.0f / playerTexture.getSize().y
    );

    player.setPosition(375, 520);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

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

void Game::processEvents()
{
    sf::Event event;

    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window.close();

        if (!gameOver &&
            event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Space)
        {
            shoot();
        }
    }
}

void Game::update(float deltaTime)
{
    // Player movement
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
        player.setPosition(0, player.getPosition().y);

    if (player.getPosition().x + player.getGlobalBounds().width > 800)
        player.setPosition(
            800 - player.getGlobalBounds().width,
            player.getPosition().y
        );

    // Move bullets
    for (auto& bullet : bullets)
    {
        bullet.move(0, -bulletSpeed * deltaTime);
    }

    // Remove bullets outside the screen
    for (int i = bullets.size() - 1; i >= 0; i--)
    {
        if (bullets[i].getPosition().y < 0)
            bullets.erase(bullets.begin() + i);
    }

    // Spawn enemies
    if (enemyClock.getElapsedTime().asSeconds() > 1.0f)
    {
        spawnEnemy();
        enemyClock.restart();
    }

    // Move enemies
    for (auto& enemy : enemies)
    {
        enemy.move(0, enemySpeed * deltaTime);

        // Enemy reaches player area
        if (enemy.getPosition().y > 570)
        {
            gameOver = true;
            window.setTitle("GAME OVER! Final Score: " +
                std::to_string(score));
        }
    }

    // Bullet and enemy collision
    for (int i = enemies.size() - 1; i >= 0; i--)
    {
        for (int j = bullets.size() - 1; j >= 0; j--)
        {
            if (enemies[i].getGlobalBounds().intersects(
                bullets[j].getGlobalBounds()))
            {
                enemies.erase(enemies.begin() + i);
                bullets.erase(bullets.begin() + j);

                score++;

                window.setTitle("Space Shooter | Score: " +
                    std::to_string(score));

                break;
            }
        }
    }
}

void Game::shoot()
{
    sf::RectangleShape bullet;

    bullet.setSize(sf::Vector2f(6, 15));
    bullet.setFillColor(sf::Color::Yellow);

    bullet.setPosition(
        player.getPosition().x + 22,
        player.getPosition().y
    );

    bullets.push_back(bullet);
}

void Game::spawnEnemy()
{
    sf::RectangleShape enemy;

    enemy.setSize(sf::Vector2f(35, 35));
    enemy.setFillColor(sf::Color::Red);

    int x = rand() % 765;

    enemy.setPosition(x, 0);

    enemies.push_back(enemy);
}

void Game::draw()
{
    window.clear(sf::Color(10, 10, 30));

    window.draw(player);

    for (auto& bullet : bullets)
        window.draw(bullet);

    for (auto& enemy : enemies)
        window.draw(enemy);

    window.display();
}