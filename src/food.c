#include "game.h"
#include <stdlib.h>

void SpawnFood(Game* game) {
    // Determine Type
    if (game->settings.enablePowerups) {
        int r = GetRandomValue(0, 100);
        if (r < 60) game->food.type = FOOD_REGULAR;
        else if (r < 75) game->food.type = FOOD_GOLD;
        else if (r < 90) game->food.type = FOOD_ROTTEN;
        else game->food.type = FOOD_SPEED;
    } else {
        game->food.type = FOOD_REGULAR;
    }

    // Set Timer for Gold
    if (game->food.type == FOOD_GOLD) game->food.timer = 5.0f; // 5 seconds
    else game->food.timer = 0;

    // Find valid position
    bool valid = false;
    while (!valid) {
        game->food.position.x = GetRandomValue(0, game->gridWidth - 1);
        game->food.position.y = GetRandomValue(0, game->gridHeight - 1);
        
        valid = true;
        for (int i = 0; i < game->snake.length; i++) {
            if (game->food.position.x == game->snake.body[i].x && 
                game->food.position.y == game->snake.body[i].y) {
                valid = false;
                break;
            }
        }
    }
    game->food.active = true;
}

void UpdateFood(Game* game) {
    if (!game->food.active) {
        SpawnFood(game);
        return;
    }

    // Gold Apple Timer
    if (game->food.type == FOOD_GOLD) {
        game->food.timer -= GetFrameTime();
        if (game->food.timer <= 0) {
            SpawnFood(game); 
        }
    }

    // Collision with Head
    if (game->snake.body[0].x == game->food.position.x && 
        game->snake.body[0].y == game->food.position.y) {
        
        switch (game->food.type) {
            case FOOD_REGULAR:
                game->score += 10;
                game->snake.length++; 
                break;
            case FOOD_GOLD:
                game->score += 50;
                break; 
            case FOOD_ROTTEN:
                game->score -= 10;
                if (game->snake.length > 3) game->snake.length--;
                game->lives--;
                if (game->lives <= 0) game->currentScreen = SCREEN_GAMEOVER;
                break;
            case FOOD_SPEED:
                game->score += 20;
                game->boostTimer = 300; // 5 seconds at 60fps
                break;
        }
        
        SpawnFood(game);
    }
}

// DrawFood moved to src/game.c DrawGame for better consistency with Title Bar offset
