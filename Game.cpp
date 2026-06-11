#include "Game.h"
#include "Config.h"
#include <iostream>

// =====================================================
// BALL
// =====================================================

Ball::Ball() {
    shape.setRadius(BALL_RADIUS);
    shape.setFillColor(sf::Color::White);
    shape.setOrigin(BALL_RADIUS, BALL_RADIUS);
    shape.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 100.f);
    dx = BALL_START_SPEED;
    dy = -BALL_START_SPEED;
    isStuck = true;
}

void Ball::update() {
    if (!isStuck) {
        shape.move(dx, dy);
    }
}

void Ball::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

float Ball::getSpeed() const {
    return std::sqrt(dx * dx + dy * dy);
}

void Ball::setSpeed(float newDx, float newDy) {
    dx = newDx;
    dy = newDy;
}

void Ball::changeRandomDirection() {
    float speed = getSpeed();
    float angle = (rand() % 360) * 3.14159265f / 180.f;
    dx = std::cos(angle) * speed;
    dy = std::sin(angle) * speed;
    if (std::abs(dy) < 0.15f) {
        dy = (dy >= 0.f) ? 0.15f : -0.15f;
    }
}

// =====================================================
// PADDLE
// =====================================================

Paddle::Paddle() {
    width = PADDLE_WIDTH;
    speed = PADDLE_SPEED;
    shape.setSize(sf::Vector2f(width, PADDLE_HEIGHT));
    shape.setFillColor(sf::Color::Green);
    shape.setOrigin(width / 2.f, PADDLE_HEIGHT / 2.f);
    shape.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 30.f);
}

void Paddle::update(bool moveLeft, bool moveRight) {
    if (moveLeft) {
        shape.move(-speed, 0.f);
    }
    if (moveRight) {
        shape.move(speed, 0.f);
    }
    if (shape.getPosition().x - width / 2.f < 0.f) {
        shape.setPosition(width / 2.f, shape.getPosition().y);
    }
    if (shape.getPosition().x + width / 2.f > SCREEN_WIDTH) {
        shape.setPosition(SCREEN_WIDTH - width / 2.f, shape.getPosition().y);
    }
}

void Paddle::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

void Paddle::setWidth(float newWidth) {
    width = newWidth;
    if (width < 40.f) width = 40.f;
    if (width > 200.f) width = 200.f;
    shape.setSize(sf::Vector2f(width, PADDLE_HEIGHT));
    shape.setOrigin(width / 2.f, PADDLE_HEIGHT / 2.f);
}

// =====================================================
// BLOCK
// =====================================================

Block::Block(float x, float y, BlockType t) {
    type = t;
    active = true;
    shape.setSize(sf::Vector2f(BLOCK_WIDTH, BLOCK_HEIGHT));
    shape.setPosition(x, y);
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(sf::Color::Black);
    switch (type) {
    case INDESTRUCTIBLE:
        shape.setFillColor(sf::Color(100, 100, 100));
        hp = 999;
        break;
    case WITH_BONUS:
        shape.setFillColor(sf::Color(255, 215, 0));
        hp = 1;
        break;
    case SPEED_BOOST:
        shape.setFillColor(sf::Color::Cyan);
        hp = 1;
        break;
    case HEALTH:
        shape.setFillColor(sf::Color::Magenta);
        hp = 3;
        break;
    default:
        shape.setFillColor(sf::Color::Red);
        hp = 1;
        break;
    }
}

void Block::draw(sf::RenderWindow& window) {
    if (!active) return;
    if (type == HEALTH) {
        int color = 255 - (3 - hp) * 80;
        shape.setFillColor(sf::Color(color, 0, color));
    }
    window.draw(shape);
}

bool Block::hit() {
    if (!active) return false;
    if (type == INDESTRUCTIBLE) return false;
    hp--;
    if (hp <= 0) {
        active = false;
        return true;
    }
    return false;
}

// =====================================================
// BONUS
// =====================================================

Bonus::Bonus(float x, float startY, BonusType t) {
    type = t;
    active = true;
    y = startY;
    shape.setSize(sf::Vector2f(20.f, 20.f));
    shape.setPosition(x, y);
    switch (type) {
    case EXTEND_PADDLE:
        shape.setFillColor(sf::Color::Green);
        break;
    case SHRINK_PADDLE:
        shape.setFillColor(sf::Color::Red);
        break;
    case SPEED_UP:
        shape.setFillColor(sf::Color::Cyan);
        break;
    case SPEED_DOWN:
        shape.setFillColor(sf::Color::Magenta);
        break;
    case STICKY:
        shape.setFillColor(sf::Color::Yellow);
        break;
    case ONE_LIFE_BOTTOM:
        shape.setFillColor(sf::Color::Blue);
        break;
    case RANDOM_TRAJECTORY:
        shape.setFillColor(sf::Color(255, 128, 0));
        break;
    }
}

void Bonus::update() {
    if (!active) return;
    y += BONUS_FALL_SPEED;
    shape.setPosition(shape.getPosition().x, y);
    if (y > SCREEN_HEIGHT) {
        active = false;
    }
}

void Bonus::draw(sf::RenderWindow& window) {
    if (active) {
        window.draw(shape);
    }
}

// =====================================================
// GAME
// =====================================================

Game::Game() {
    srand(time(nullptr));
    window.create(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Arkanoid");
    window.setFramerateLimit(60);
    score = 0;
    lives = START_LIVES;
    hasOneLifeBottom = false;
    stickyMode = false;
    lastRandomDirectionTime = 0;
    defaultFont.loadFromFile("arial.ttf");
    scoreText.setFont(defaultFont);
    scoreText.setString("Score: 0");
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, 10);
    livesText.setFont(defaultFont);
    livesText.setString("Lives: 3");
    livesText.setCharacterSize(24);
    livesText.setFillColor(sf::Color::White);
    livesText.setPosition(SCREEN_WIDTH - 150, 10);
    initBlocks();
}

Game::~Game() {
}

void Game::initBlocks() {
    blocks.clear();
    for (int row = 0; row < BLOCKS_ROWS; row++) {
        for (int col = 0; col < BLOCKS_COLS; col++) {
            float x = BLOCK_OFFSET_X + col * (BLOCK_WIDTH + 5);
            float y = BLOCK_OFFSET_Y + row * (BLOCK_HEIGHT + 5);
            BlockType type;
            if (row == 0 && col % 2 == 0) {
                type = INDESTRUCTIBLE;
            }
            else {
                int r = rand() % 100;
                if (r < 40)
                    type = NORMAL;
                else if (r < 65)
                    type = WITH_BONUS;
                else if (r < 85)
                    type = SPEED_BOOST;
                else
                    type = HEALTH;
            }
            blocks.push_back(Block(x, y, type));
        }
    }
}

void Game::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

// =====================================================
// EVENTS
// =====================================================

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                if (ball.isStuck) {
                    ball.isStuck = false;
                    if (stickyMode) {
                        stickyMode = false;
                    }
                }
            }
        }
    }
}

// =====================================================
// UPDATE
// =====================================================

void Game::update() {
    bool moveLeft = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);
    bool moveRight = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
    paddle.update(moveLeft, moveRight);
    if (ball.isStuck) {
        ball.shape.setPosition(paddle.shape.getPosition().x,
            paddle.shape.getPosition().y - PADDLE_HEIGHT / 2.f - BALL_RADIUS);
        if (!stickyMode) {
            ball.dx = 0.f;
            ball.dy = -BALL_START_SPEED;
        }
    }
    else {
        ball.update();
    }
    float now = randomDirectionTimer.getElapsedTime().asSeconds();
    if (!ball.isStuck && now - lastRandomDirectionTime > RANDOM_DIRECTION_INTERVAL) {
        ball.changeRandomDirection();
        lastRandomDirectionTime = now;
    }
    checkCollisions();
    updateBonuses();
    if (!ball.isStuck && ball.shape.getPosition().y + BALL_RADIUS > SCREEN_HEIGHT) {
        if (hasOneLifeBottom) {
            hasOneLifeBottom = false;
            ball.shape.setPosition(ball.shape.getPosition().x,
                SCREEN_HEIGHT - BALL_RADIUS - 1.f);
            ball.dy = -std::abs(ball.dy);
        }
        else {
            lives--;
            if (lives <= 0) {
                std::cout << "Game Over! Score: " << score << std::endl;
                window.close();
            }
            else {
                resetBall();
            }
        }
    }
    if (checkWin()) {
        std::cout << "You Win! Score: " << score << std::endl;
        window.close();
    }
}

// =====================================================
// COLLISIONS
// =====================================================

void Game::checkCollisions() {
    if (ball.shape.getPosition().x - BALL_RADIUS < 0) {
        ball.shape.setPosition(BALL_RADIUS, ball.shape.getPosition().y);
        ball.dx = -ball.dx;
    }
    if (ball.shape.getPosition().x + BALL_RADIUS > SCREEN_WIDTH) {
        ball.shape.setPosition(SCREEN_WIDTH - BALL_RADIUS, ball.shape.getPosition().y);
        ball.dx = -ball.dx;
    }
    if (ball.shape.getPosition().y - BALL_RADIUS < 0) {
        ball.shape.setPosition(ball.shape.getPosition().x, BALL_RADIUS);
        ball.dy = -ball.dy;
    }
    if (!ball.isStuck &&
        ball.shape.getGlobalBounds().intersects(paddle.shape.getGlobalBounds())) {
        float hitPos = (ball.shape.getPosition().x - (paddle.shape.getPosition().x - paddle.width / 2.f)) / paddle.width;
        float angle = (hitPos * 180.f - 90.f) * 3.14159265f / 180.f;
        float speed = ball.getSpeed();
        ball.dx = std::cos(angle) * speed;
        ball.dy = -std::sin(angle) * speed;
        if (stickyMode) {
            ball.isStuck = true;
        }
        ball.shape.setPosition(ball.shape.getPosition().x,
            paddle.shape.getPosition().y - PADDLE_HEIGHT / 2.f - BALL_RADIUS);
    }
    for (auto& block : blocks) {
        if (!block.active) continue;
        if (!ball.shape.getGlobalBounds().intersects(block.shape.getGlobalBounds())) continue;
        if (block.type == SPEED_BOOST) {
            if (ball.getSpeed() < 8.0f) {
                ball.dx *= 1.2f;
                ball.dy *= 1.2f;
            }
        }
        bool destroyed = block.hit();
        if (block.type == HEALTH) {
            score += 1;
        }
        else if (destroyed) {
            score += 10;
            // Блок типа 2: при разрушении бонус падает вертикально вниз
            if (block.type == WITH_BONUS) {
                BonusType bonus = static_cast<BonusType>(rand() % 7);
                createBonus(block.shape.getPosition().x + BLOCK_WIDTH / 2.f,
                    block.shape.getPosition().y + BLOCK_HEIGHT, bonus);
            }
        }
        float overlapLeft = (ball.shape.getPosition().x + BALL_RADIUS) - block.shape.getPosition().x;
        float overlapRight = (block.shape.getPosition().x + BLOCK_WIDTH) - (ball.shape.getPosition().x - BALL_RADIUS);
        float overlapTop = (ball.shape.getPosition().y + BALL_RADIUS) - block.shape.getPosition().y;
        float overlapBottom = (block.shape.getPosition().y + BLOCK_HEIGHT) - (ball.shape.getPosition().y - BALL_RADIUS);
        bool fromLeft = overlapLeft < overlapRight;
        bool fromTop = overlapTop < overlapBottom;
        if (fromLeft && overlapLeft < overlapTop && overlapLeft < overlapBottom) {
            ball.dx = -std::abs(ball.dx);
        }
        else if (!fromLeft && overlapRight < overlapTop && overlapRight < overlapBottom) {
            ball.dx = std::abs(ball.dx);
        }
        else if (fromTop && overlapTop < overlapLeft && overlapTop < overlapRight) {
            ball.dy = -std::abs(ball.dy);
        }
        else {
            ball.dy = std::abs(ball.dy);
        }
        break;
    }
}

// =====================================================
// BONUSES
// =====================================================

void Game::updateBonuses() {
    for (auto& bonus : bonuses) {
        bonus.update();
    }
    for (auto it = bonuses.begin(); it != bonuses.end();) {
        if (!it->active) {
            it = bonuses.erase(it);
        }
        else if (it->shape.getGlobalBounds().intersects(paddle.shape.getGlobalBounds())) {
            applyBonus(it->type);
            it = bonuses.erase(it);
        }
        else {
            ++it;
        }
    }
}

void Game::createBonus(float x, float y, BonusType type) {
    bonuses.push_back(Bonus(x, y, type));
}

void Game::applyBonus(BonusType type) {
    switch (type) {
    case EXTEND_PADDLE:
        paddle.setWidth(paddle.width * 1.3f);
        break;
    case SHRINK_PADDLE:
        paddle.setWidth(paddle.width * 0.7f);
        break;
    case SPEED_UP:
        if (ball.getSpeed() < 8.0f) {
            ball.dx *= 1.2f;
            ball.dy *= 1.2f;
        }
        break;
    case SPEED_DOWN:
        if (ball.getSpeed() > 1.0f) {
            ball.dx *= 0.8f;
            ball.dy *= 0.8f;
        }
        break;
    case STICKY:
        stickyMode = true;
        ball.isStuck = true;
        break;
    case ONE_LIFE_BOTTOM:
        hasOneLifeBottom = true;
        break;
    case RANDOM_TRAJECTORY:
        ball.changeRandomDirection();
        break;
    }
}

// =====================================================
// RESET
// =====================================================

void Game::resetBall() {
    ball.shape.setPosition(SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 100.f);
    ball.dx = BALL_START_SPEED;
    ball.dy = -BALL_START_SPEED;
    ball.isStuck = true;
    stickyMode = false;
    hasOneLifeBottom = false;
}

// =====================================================
// WIN
// =====================================================

bool Game::checkWin() {
    for (auto& block : blocks) {
        if (block.active && block.type != INDESTRUCTIBLE) {
            return false;
        }
    }
    return true;
}

// =====================================================
// UI
// =====================================================

void Game::drawUI() {
    scoreText.setString("Score: " + std::to_string(score));
    livesText.setString("Lives: " + std::to_string(lives));
    window.draw(scoreText);
    window.draw(livesText);
    if (hasOneLifeBottom) {
        sf::Text text;
        text.setFont(defaultFont);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::Blue);
        text.setString("Bottom Shield");
        text.setPosition(SCREEN_WIDTH / 2.f - 70.f, 10.f);
        window.draw(text);
    }
    if (stickyMode) {
        sf::Text text;
        text.setFont(defaultFont);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::Yellow);
        text.setString("Sticky");
        text.setPosition(SCREEN_WIDTH / 2.f - 35.f, 40.f);
        window.draw(text);
    }
}

// =====================================================
// RENDER
// =====================================================

void Game::render() {
    window.clear(sf::Color::Black);
    for (auto& block : blocks) {
        block.draw(window);
    }
    for (auto& bonus : bonuses) {
        bonus.draw(window);
    }
    ball.draw(window);
    paddle.draw(window);
    drawUI();
    window.display();
}