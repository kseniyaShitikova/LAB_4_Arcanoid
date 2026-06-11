#ifndef CONFIG_H
#define CONFIG_H

// Ýêðàí
constexpr int SCREEN_WIDTH = 800;
constexpr int SCREEN_HEIGHT = 600;

// Ìÿ÷
constexpr float BALL_RADIUS = 8.0f;
constexpr float BALL_START_SPEED = 2.0f;

// Êàðåòêà
constexpr float PADDLE_WIDTH = 100.0f;
constexpr float PADDLE_HEIGHT = 15.0f;
constexpr float PADDLE_SPEED = 2.0f;

// Áëîêè
constexpr int BLOCKS_ROWS = 5;
constexpr int BLOCKS_COLS = 10;
constexpr float BLOCK_WIDTH = 70.0f;
constexpr float BLOCK_HEIGHT = 20.0f;
constexpr float BLOCK_OFFSET_X = 50.0f;
constexpr float BLOCK_OFFSET_Y = 50.0f;

// Áîíóñû
constexpr float BONUS_FALL_SPEED = 0.15f;
constexpr int RANDOM_DIRECTION_INTERVAL = 8; // 8 ñåêóíä

// Èãðà
constexpr int START_LIVES = 3;

#endif
