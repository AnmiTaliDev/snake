#include "game.h"
#include <stdlib.h>

void InitSnake(Game* game) {
    game->snake.length = 3;
    game->snake.speed  = (Point){ 1, 0 };

    int startX = game->gridWidth  / 2;
    int startY = game->gridHeight / 2;

    game->snake.body[0] = (Point){ startX,     startY };
    game->snake.body[1] = (Point){ startX - 1, startY };
    game->snake.body[2] = (Point){ startX - 2, startY };

    game->snake.isAlive = true;
}

void GrowSnake(Game* game) {
    if (game->snake.length < game->snake.maxLength) {
        game->snake.body[game->snake.length] = game->snake.body[game->snake.length - 1];
        game->snake.length++;
    }
}

void ShrinkSnake(Game* game) {
    if (game->snake.length > 3) {
        game->snake.length--;
    } else {
        game->lives--;
    }
}

void UpdateSnake(Game* game) {
    if (!game->snake.isAlive) return;

    // Input - arrows and WASD
    Point speed = game->snake.speed;
    if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && speed.x == 0)
        game->snake.speed = (Point){ 1,  0 };
    if ((IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) && speed.x == 0)
        game->snake.speed = (Point){ -1, 0 };
    if ((IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) && speed.y == 0)
        game->snake.speed = (Point){ 0, -1 };
    if ((IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) && speed.y == 0)
        game->snake.speed = (Point){ 0,  1 };

    int currentDelay = game->moveDelay;
    if (game->boostTimer > 0) currentDelay /= 2;
    if (currentDelay < 2) currentDelay = 2;

    game->frameCounter++;
    if (game->frameCounter < currentDelay) return;
    game->frameCounter = 0;

    // Move body
    for (int i = game->snake.length - 1; i > 0; i--)
        game->snake.body[i] = game->snake.body[i - 1];

    // Move head
    game->snake.body[0].x += game->snake.speed.x;
    game->snake.body[0].y += game->snake.speed.y;

    // Wall collision
    if (game->settings.wallPassThrough) {
        // Wrap around
        if (game->snake.body[0].x < 0)                      game->snake.body[0].x = game->gridWidth  - 1;
        else if (game->snake.body[0].x >= game->gridWidth)   game->snake.body[0].x = 0;
        if (game->snake.body[0].y < 0)                      game->snake.body[0].y = game->gridHeight - 1;
        else if (game->snake.body[0].y >= game->gridHeight)  game->snake.body[0].y = 0;
    } else {
        if (game->snake.body[0].x < 0 || game->snake.body[0].x >= game->gridWidth ||
            game->snake.body[0].y < 0 || game->snake.body[0].y >= game->gridHeight) {
            game->lives--;
            if (game->lives <= 0) game->currentScreen = SCREEN_GAMEOVER;
            else InitSnake(game);
            return;
        }
    }

    // Self collision
    if (!game->settings.noCrash) {
        for (int i = 1; i < game->snake.length; i++) {
            if (game->snake.body[0].x == game->snake.body[i].x &&
                game->snake.body[0].y == game->snake.body[i].y) {
                game->lives--;
                if (game->lives <= 0) game->currentScreen = SCREEN_GAMEOVER;
                else InitSnake(game);
                return;
            }
        }
    }
}
