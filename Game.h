#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

// Типы блоков

enum BlockType {
    NORMAL = 0,
    INDESTRUCTIBLE = 1,
    WITH_BONUS = 2,
    SPEED_BOOST = 3,
    HEALTH = 4
};

// Типы бонусов

enum BonusType {
    EXTEND_PADDLE = 0,
    SHRINK_PADDLE = 1,
    SPEED_UP = 2,
    SPEED_DOWN = 3,
    STICKY = 4,
    ONE_LIFE_BOTTOM = 5,
    RANDOM_TRAJECTORY = 6
};

// Мяч


struct Ball {
    sf::CircleShape shape;

    float dx;
    float dy;

    bool isStuck;

    Ball();

    void update();
    void draw(sf::RenderWindow& window);

    void changeRandomDirection();
    void setSpeed(float newDx, float newDy);

    float getSpeed() const;
};

// Каретка


struct Paddle {
    sf::RectangleShape shape;

    float width;
    float speed;

    Paddle();

    void update(bool moveLeft, bool moveRight);
    void draw(sf::RenderWindow& window);

    void setWidth(float newWidth);
};

// Блок


struct Block {
    sf::RectangleShape shape;

    BlockType type;

    int hp;
    bool active;

    Block(float x, float y, BlockType t);

    void draw(sf::RenderWindow& window);

    bool hit();
};

// Бонус 7

struct Bonus {
    sf::RectangleShape shape;

    BonusType type;

    bool active;

    float y;

    Bonus(float x, float y, BonusType t);

    void update();
    void draw(sf::RenderWindow& window);
};

// Игра

class Game {
public:
    Game();
    ~Game();

    void run();

private:
    
    sf::RenderWindow window;

    Ball ball;
    Paddle paddle;

    std::vector<Block> blocks;
    std::vector<Bonus> bonuses;

    // Игровая статистика
    int score;
    int lives;

    bool stickyMode;
    bool hasOneLifeBottom;

    // Таймер случайной траектории
    sf::Clock randomDirectionTimer;
    float lastRandomDirectionTime;
    
    sf::Font font;

    sf::Text scoreText;
    sf::Text livesText;
    sf::Font defaultFont;

    void initBlocks();

    void handleEvents();

    void update();

    void checkCollisions();

    void updateBonuses();

    void createBonus(float x, float y, BonusType type);

    void applyBonus(BonusType type);

    void resetBall();

    bool checkWin();

    void drawUI();

    void render();
};

#endif