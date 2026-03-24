#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Colors - Dark Theme
static Color darkBg    = { 20,  20,  20,  255 };
static Color darkGrid  = { 40,  40,  40,  255 };
static Color darkSnake = { 0,   220, 0,   255 };
static Color darkText  = { 200, 200, 200, 255 };

// Colors - Light Theme
static Color lightBg    = { 245, 245, 245, 255 };
static Color lightGrid  = { 200, 200, 200, 255 };
static Color lightSnake = { 0,   117, 44,  255 };
static Color lightText  = { 60,  60,  60,  255 };

static const char* GetSavePath(void) {
    static char path[512];
#if defined(_WIN32)
    const char* base = getenv("APPDATA");
    snprintf(path, sizeof(path), "%s\\snake_save.dat", base ? base : ".");
#elif defined(__APPLE__)
    const char* home = getenv("HOME");
    snprintf(path, sizeof(path), "%s/Library/Application Support/snake_save.dat", home ? home : ".");
#else
    const char* home = getenv("HOME");
    snprintf(path, sizeof(path), "%s/.local/share/snake_save.dat", home ? home : ".");
#endif
    return path;
}

void SaveHighScore(int score) {
    FILE* f = fopen(GetSavePath(), "wb");
    if (f) { fwrite(&score, sizeof(int), 1, f); fclose(f); }
}

int LoadHighScore(void) {
    int score = 0;
    FILE* f = fopen(GetSavePath(), "rb");
    if (f) { fread(&score, sizeof(int), 1, f); fclose(f); }
    return score;
}

Color GetThemeColor(Game* game, const char* element) {
    bool dark = game->settings.darkTheme;
    if (strcmp(element, "background") == 0) return dark ? darkBg    : lightBg;
    if (strcmp(element, "grid")       == 0) return dark ? darkGrid  : lightGrid;
    if (strcmp(element, "snake")      == 0) return dark ? darkSnake : lightSnake;
    if (strcmp(element, "text")       == 0) return dark ? darkText  : lightText;
    return MAGENTA;
}

void DrawTitleBar(Game* game) {
    DrawRectangle(0, 0, SCREEN_WIDTH, TITLE_BAR_HEIGHT, (Color){18, 18, 18, 255});

    DrawTextEx(game->font, _("SNAKE"), (Vector2){10, 5}, 20, 1, (Color){180, 180, 180, 255});

    // Window buttons
    Rectangle closeRect = { SCREEN_WIDTH - 30.0f, 0, 30, 30 };
    Rectangle minRect   = { SCREEN_WIDTH - 60.0f, 0, 30, 30 };

    bool closeHov = CheckCollisionPointRec(GetMousePosition(), closeRect);
    bool minHov   = CheckCollisionPointRec(GetMousePosition(), minRect);

    if (closeHov) DrawRectangleRec(closeRect, RED);
    if (minHov)   DrawRectangleRec(minRect, (Color){80,80,80,255});

    // X
    DrawLine((int)closeRect.x + 9,  (int)closeRect.y + 9,
             (int)closeRect.x + 21, (int)closeRect.y + 21, WHITE);
    DrawLine((int)closeRect.x + 21, (int)closeRect.y + 9,
             (int)closeRect.x + 9,  (int)closeRect.y + 21, WHITE);
    // _
    DrawLine((int)minRect.x + 9,  (int)minRect.y + 20,
             (int)minRect.x + 21, (int)minRect.y + 20, WHITE);

    if (closeHov && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) { CloseWindow(); exit(0); }
    if (minHov   && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) MinimizeWindow();

    DrawLine(0, TITLE_BAR_HEIGHT - 1, SCREEN_WIDTH, TITLE_BAR_HEIGHT - 1, DARKGREEN);
}

void InitGame(Game* game) {
    bool firstInit = (game->settings.cellSize == 0);
    if (firstInit) {
        game->settings.cellSize      = GRID_MEDIUM;
        game->settings.enablePowerups = false;
        game->settings.darkTheme     = true;
        game->settings.language      = LANG_EN;
        game->settings.wallPassThrough = false;
        game->settings.noCrash       = false;
        game->highScore = LoadHighScore();
    }

    game->currentScreen = SCREEN_MENU;
    game->score         = 0;
    game->lives         = 3;
    game->frameCounter  = 0;
    game->moveDelay     = 10;
    game->boostTimer    = 0;

    game->gridWidth  = SCREEN_WIDTH  / game->settings.cellSize;
    game->gridHeight = (SCREEN_HEIGHT - TITLE_BAR_HEIGHT) / game->settings.cellSize;

    int maxCells = game->gridWidth * game->gridHeight;
    game->snake.maxLength = maxCells;

    if (game->snake.body) free(game->snake.body);
    game->snake.body = (Point*)malloc(maxCells * sizeof(Point));

    InitSnake(game);
    SpawnFood(game);
}

void DrawGame(Game* game) {
    int cellSize = game->settings.cellSize;
    int offsetY  = TITLE_BAR_HEIGHT;

    Color bgColor   = GetThemeColor(game, "background");
    Color gridColor = GetThemeColor(game, "grid");
    Color snakeColor= GetThemeColor(game, "snake");
    Color textColor = GetThemeColor(game, "text");

    ClearBackground(bgColor);

    // Grid
    for (int i = 0; i <= game->gridWidth; i++)
        DrawLine(i * cellSize, offsetY, i * cellSize, SCREEN_HEIGHT, gridColor);
    for (int i = 0; i <= game->gridHeight; i++)
        DrawLine(0, offsetY + i * cellSize, SCREEN_WIDTH, offsetY + i * cellSize, gridColor);

    // Food
    if (game->food.active) {
        Color fc;
        switch (game->food.type) {
            case FOOD_REGULAR: fc = RED;    break;
            case FOOD_GOLD:    fc = GOLD;   break;
            case FOOD_ROTTEN:  fc = BROWN;  break;
            case FOOD_SPEED:   fc = SKYBLUE; break;
            default:           fc = MAGENTA; break;
        }
        int fx = game->food.position.x * cellSize;
        int fy = offsetY + game->food.position.y * cellSize;
        DrawRectangle(fx, fy, cellSize, cellSize, fc);

        if (game->food.type == FOOD_GOLD) {
            float ratio = game->food.timer / 5.0f;
            DrawRectangle(fx, fy + cellSize - 4, (int)(cellSize * ratio), 4, WHITE);
        }
    }

    // Snake - head slightly brighter
    for (int i = 0; i < game->snake.length; i++) {
        Color c = (i == 0) ? WHITE : snakeColor;
        int sx = game->snake.body[i].x * cellSize;
        int sy = offsetY + game->snake.body[i].y * cellSize;
        DrawRectangle(sx, sy, cellSize, cellSize, c);
        DrawRectangleLines(sx, sy, cellSize, cellSize, gridColor);
    }

    // HUD
    DrawTextEx(game->font,
               TextFormat("%s %04i", _("SCORE:"), game->score),
               (Vector2){20, offsetY + 10}, 20, 1, textColor);

    bool immortal = game->settings.wallPassThrough && game->settings.noCrash;
    if (!immortal) {
        const char* livesText = TextFormat("%s %i", _("LIVES:"), game->lives);
        Vector2 livesSize = MeasureTextEx(game->font, livesText, 20, 1);
        DrawTextEx(game->font, livesText,
                   (Vector2){SCREEN_WIDTH - livesSize.x - 20, offsetY + 10}, 20, 1, textColor);
    }

    if (game->boostTimer > 0) {
        const char* boostText = _("SPEED BOOST!");
        Vector2 bs = MeasureTextEx(game->font, boostText, 20, 1);
        DrawTextEx(game->font, boostText,
                   (Vector2){SCREEN_WIDTH / 2 - bs.x / 2, offsetY + 10}, 20, 1, SKYBLUE);
    }
}

void UpdateGame(Game* game) {
    if (IsKeyPressed(KEY_ESCAPE)) { game->currentScreen = SCREEN_PAUSE; return; }
    UpdateSnake(game);
    UpdateFood(game);
    if (game->boostTimer > 0) game->boostTimer--;

    if (game->score > game->highScore) {
        game->highScore = game->score;
        SaveHighScore(game->highScore);
    }
}
