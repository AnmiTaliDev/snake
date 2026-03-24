#include "game.h"
#include <stdlib.h>

bool DrawButton(Game* game, const char* text, int x, int y, int fontSize, Color color) {
    Vector2 textSize = MeasureTextEx(game->font, text, fontSize, 1);
    Rectangle rect = { (float)x, (float)y, textSize.x + 20, (float)(fontSize + 10) };

    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);

    if (hovered) {
        DrawRectangleRec(rect, Fade(DARKGRAY, 0.5f));
        color = YELLOW;
    }

    DrawTextEx(game->font, text, (Vector2){x + 10, y + 5}, fontSize, 1, color);
    DrawRectangleLinesEx(rect, 2, hovered ? YELLOW : DARKGRAY);

    return hovered && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);
}

void DrawMenu(Game* game) {
    int centerX = SCREEN_WIDTH / 2;
    int centerY = SCREEN_HEIGHT / 2;

    const char* title = _("SNAKE");
    Vector2 titleSize = MeasureTextEx(game->font, title, 60, 2);
    DrawTextEx(game->font, title, (Vector2){centerX - titleSize.x / 2, centerY - 150}, 60, 2, GREEN);

    if (game->highScore > 0) {
        const char* bestText = TextFormat("%s %i", _("Best:"), game->highScore);
        Vector2 bestSize = MeasureTextEx(game->font, bestText, 18, 1);
        DrawTextEx(game->font, bestText, (Vector2){centerX - bestSize.x / 2, centerY - 90}, 18, 1, GOLD);
    }

    if (DrawButton(game, _("PLAY"), centerX - 100, centerY, 20, WHITE)
            || IsKeyPressed(KEY_ENTER)) {
        Settings s  = game->settings;
        int hs      = game->highScore;
        InitGame(game);
        game->settings  = s;
        game->highScore = hs;
        game->currentScreen = SCREEN_GAME;
    }

    if (DrawButton(game, _("SETTINGS"), centerX - 100, centerY + 50, 20, LIGHTGRAY)
            || IsKeyPressed(KEY_S)) {
        game->currentScreen = SCREEN_SETTINGS;
    }

    if (DrawButton(game, _("QUIT"), centerX - 100, centerY + 100, 20, DARKGRAY)
            || IsKeyPressed(KEY_Q)) {
        CloseWindow();
        exit(0);
    }

    if (game->settings.enablePowerups) {
        int legendY = SCREEN_HEIGHT - 100;
        DrawTextEx(game->font, _("Legend:"), (Vector2){20, legendY}, 18, 1, GRAY);

        DrawRectangle(20,  legendY + 28, 18, 18, RED);
        DrawTextEx(game->font, _("Point"),  (Vector2){44,  legendY + 28}, 16, 1, WHITE);
        DrawRectangle(150, legendY + 28, 18, 18, GOLD);
        DrawTextEx(game->font, _("Bonus"),  (Vector2){174, legendY + 28}, 16, 1, WHITE);
        DrawRectangle(300, legendY + 28, 18, 18, BROWN);
        DrawTextEx(game->font, _("Rotten"), (Vector2){324, legendY + 28}, 16, 1, WHITE);
        DrawRectangle(450, legendY + 28, 18, 18, SKYBLUE);
        DrawTextEx(game->font, _("Speed"),  (Vector2){474, legendY + 28}, 16, 1, WHITE);
    }
}

void DrawSettings(Game* game) {
    int x = 100;
    int y = 80;

    DrawTextEx(game->font, _("SETTINGS"), (Vector2){x, y}, 36, 2, WHITE);
    y += 56;

    // Difficulty
    DrawTextEx(game->font, _("Difficulty"), (Vector2){x, y + 5}, 20, 1, GRAY);
    const char* sizeText = "???";
    if (game->settings.cellSize == GRID_EASY)   sizeText = _("Easy");
    if (game->settings.cellSize == GRID_MEDIUM)  sizeText = _("Normal");
    if (game->settings.cellSize == GRID_HARD)    sizeText = _("Hard");
    if (DrawButton(game, sizeText, x + 250, y, 20, GREEN)) {
        if      (game->settings.cellSize == GRID_MEDIUM) game->settings.cellSize = GRID_EASY;
        else if (game->settings.cellSize == GRID_EASY)   game->settings.cellSize = GRID_HARD;
        else                                              game->settings.cellSize = GRID_MEDIUM;
    }
    y += 46;

    // Power-ups
    DrawTextEx(game->font, _("Power-ups"), (Vector2){x, y + 5}, 20, 1, GRAY);
    const char* powerText = game->settings.enablePowerups ? _("ON") : _("OFF");
    Color powerColor = game->settings.enablePowerups ? GREEN : RED;
    if (DrawButton(game, powerText, x + 250, y, 20, powerColor))
        game->settings.enablePowerups = !game->settings.enablePowerups;
    y += 46;

    // Theme
    DrawTextEx(game->font, _("Theme"), (Vector2){x, y + 5}, 20, 1, GRAY);
    const char* themeText = game->settings.darkTheme ? _("Dark") : _("Light");
    if (DrawButton(game, themeText, x + 250, y, 20, WHITE))
        game->settings.darkTheme = !game->settings.darkTheme;
    y += 46;

    // Language — labels stay in the native script so user always finds it
    DrawTextEx(game->font, _("Language"), (Vector2){x, y + 5}, 20, 1, GRAY);
    const char* langLabel = (game->settings.language == LANG_EN) ? "English" : "Русский";
    if (DrawButton(game, langLabel, x + 250, y, 20, GOLD)) {
        game->settings.language = (game->settings.language == LANG_EN) ? LANG_RU : LANG_EN;
        SetLanguage(game->settings.language);
    }
    y += 54;

    // Cheats
    DrawTextEx(game->font, _("Cheats"), (Vector2){x, y}, 18, 1, YELLOW);
    y += 34;

    DrawTextEx(game->font, _("Wrap walls"), (Vector2){x, y + 5}, 20, 1, GRAY);
    const char* wallText = game->settings.wallPassThrough ? _("ON") : _("OFF");
    Color wallColor = game->settings.wallPassThrough ? GREEN : RED;
    if (DrawButton(game, wallText, x + 250, y, 20, wallColor))
        game->settings.wallPassThrough = !game->settings.wallPassThrough;
    y += 46;

    DrawTextEx(game->font, _("No self-crash"), (Vector2){x, y + 5}, 20, 1, GRAY);
    const char* crashText = game->settings.noCrash ? _("ON") : _("OFF");
    Color crashColor = game->settings.noCrash ? GREEN : RED;
    if (DrawButton(game, crashText, x + 250, y, 20, crashColor))
        game->settings.noCrash = !game->settings.noCrash;
    y += 54;

    if (DrawButton(game, _("BACK"), x, y, 20, LIGHTGRAY) || IsKeyPressed(KEY_ESCAPE))
        game->currentScreen = SCREEN_MENU;
}

void UpdateMenu(Game* game)     { (void)game; }
void UpdateSettings(Game* game) { (void)game; }
