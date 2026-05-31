#ifndef CONFIG_H
#define CONFIG_H

// Экран
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

// Мяч
const float BALL_RADIUS = 8.0f;
const float BALL_START_SPEED = 2.0f;

// Каретка
const float PADDLE_WIDTH = 100.0f;
const float PADDLE_HEIGHT = 15.0f;
const float PADDLE_SPEED = 2.0f;

// Блоки
const int BLOCKS_ROWS = 5;
const int BLOCKS_COLS = 10;
const float BLOCK_WIDTH = 70.0f;
const float BLOCK_HEIGHT = 20.0f;
const float BLOCK_OFFSET_X = 50.0f;
const float BLOCK_OFFSET_Y = 50.0f;

// Бонусы
const float BONUS_FALL_SPEED = 0.15f;
const int RANDOM_DIRECTION_INTERVAL = 8; // 8 секунд

// Игра
const int START_LIVES = 3;

#endif