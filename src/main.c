#include "game.h"
#include <stdlib.h>
#include <string.h>

#ifdef HAVE_FONTCONFIG
#include <fontconfig/fontconfig.h>
#endif

static const char* FindSystemFont(void) {
#ifdef HAVE_FONTCONFIG
    static char path[512];
    FcConfig*  cfg   = FcInitLoadConfigAndFonts();
    FcPattern* pat   = FcNameParse((const FcChar8*)"sans-serif:lang=ru");
    FcConfigSubstitute(cfg, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcResult   res;
    FcPattern* match = FcFontMatch(cfg, pat, &res);
    const char* found = NULL;
    if (match) {
        FcChar8* file;
        if (FcPatternGetString(match, FC_FILE, 0, &file) == FcResultMatch) {
            strncpy(path, (char*)file, sizeof(path) - 1);
            found = path;
        }
        FcPatternDestroy(match);
    }
    FcPatternDestroy(pat);
    FcConfigDestroy(cfg);
    return found;
#elif defined(_WIN32)
    if (FileExists("C:/Windows/Fonts/arial.ttf"))   return "C:/Windows/Fonts/arial.ttf";
    if (FileExists("C:/Windows/Fonts/tahoma.ttf"))  return "C:/Windows/Fonts/tahoma.ttf";
    return NULL;
#else
    return NULL;
#endif
}

int main(void)
{
    InitLocale();

    SetConfigFlags(FLAG_WINDOW_UNDECORATED);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    Game game = {0};

    Vector2 dragOffset = { 0.0f, 0.0f };
    bool dragging = false;

    InitGame(&game);
    SetLanguage(game.settings.language);

    // Codepoints: Basic Latin + Cyrillic block
    int codepoints[351];
    for (int i = 0; i < 95;  i++) codepoints[i]     = 32 + i;
    for (int i = 0; i < 256; i++) codepoints[95 + i] = 0x0400 + i;

    const char* fontPath = FindSystemFont();
    if (fontPath) {
        game.font = LoadFontEx(fontPath, 32, codepoints, 351);
    }
    if (!fontPath || game.font.texture.id == 0) {
        game.font = GetFontDefault();
    }

    while (!WindowShouldClose())
    {
        Vector2 mousePos = GetMousePosition();

        // Window drag (title bar area, excluding buttons)
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (mousePos.y < TITLE_BAR_HEIGHT && mousePos.x < SCREEN_WIDTH - 70) {
                dragging = true;
                dragOffset = mousePos;
            }
        }
        if (dragging) {
            Vector2 winPos = GetWindowPosition();
            SetWindowPosition((int)(winPos.x + mousePos.x - dragOffset.x),
                              (int)(winPos.y + mousePos.y - dragOffset.y));
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) dragging = false;
        }

        if (IsKeyPressed(KEY_Q) && game.currentScreen == SCREEN_MENU) break;

        switch (game.currentScreen) {
            case SCREEN_MENU:     UpdateMenu(&game);     break;
            case SCREEN_SETTINGS: UpdateSettings(&game); break;
            case SCREEN_GAME:     UpdateGame(&game);     break;
            case SCREEN_PAUSE:
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER))
                    game.currentScreen = SCREEN_GAME;
                if (IsKeyPressed(KEY_M))
                    game.currentScreen = SCREEN_MENU;
                break;
            case SCREEN_GAMEOVER:
                if (IsKeyPressed(KEY_ENTER)) {
                    Settings savedSettings = game.settings;
                    int savedHighScore     = game.highScore;
                    InitGame(&game);
                    game.settings   = savedSettings;
                    game.highScore  = savedHighScore;
                    game.currentScreen = SCREEN_GAME;
                }
                if (IsKeyPressed(KEY_M)) {
                    game.currentScreen = SCREEN_MENU;
                }
                break;
        }

        BeginDrawing();
        ClearBackground(GetThemeColor(&game, "background"));

        if (game.currentScreen == SCREEN_MENU || game.currentScreen == SCREEN_SETTINGS) {
            ClearBackground(BLACK);
            if (game.currentScreen == SCREEN_MENU)     DrawMenu(&game);
            else                                        DrawSettings(&game);
        } else {
            DrawGame(&game);

            if (game.currentScreen == SCREEN_PAUSE) {
                DrawRectangle(0, TITLE_BAR_HEIGHT, SCREEN_WIDTH,
                              SCREEN_HEIGHT - TITLE_BAR_HEIGHT, Fade(BLACK, 0.6f));

                int cx = SCREEN_WIDTH  / 2;
                int cy = SCREEN_HEIGHT / 2;

                const char* pauseTitle = _("PAUSED");
                Vector2 pt = MeasureTextEx(game.font, pauseTitle, 42, 2);
                DrawTextEx(game.font, pauseTitle,
                           (Vector2){cx - pt.x / 2, cy - 40}, 42, 2, WHITE);

                const char* resume = _("[Enter] Resume");
                Vector2 rt = MeasureTextEx(game.font, resume, 18, 1);
                DrawTextEx(game.font, resume,
                           (Vector2){cx - rt.x / 2, cy + 20}, 18, 1, GRAY);

                const char* toMenu = _("[M] Main menu");
                Vector2 mt = MeasureTextEx(game.font, toMenu, 18, 1);
                DrawTextEx(game.font, toMenu,
                           (Vector2){cx - mt.x / 2, cy + 44}, 18, 1, GRAY);
            }

            if (game.currentScreen == SCREEN_GAMEOVER) {
                DrawRectangle(0, TITLE_BAR_HEIGHT, SCREEN_WIDTH,
                              SCREEN_HEIGHT - TITLE_BAR_HEIGHT, Fade(BLACK, 0.82f));

                int cx = SCREEN_WIDTH  / 2;
                int cy = SCREEN_HEIGHT / 2;

                const char* goTitle = _("GAME OVER");
                Vector2 ts = MeasureTextEx(game.font, goTitle, 42, 2);
                DrawTextEx(game.font, goTitle,
                           (Vector2){cx - ts.x / 2, cy - 60}, 42, 2, RED);

                const char* scoreStr = TextFormat("%s %i", _("Score:"), game.score);
                Vector2 ss = MeasureTextEx(game.font, scoreStr, 22, 1);
                DrawTextEx(game.font, scoreStr,
                           (Vector2){cx - ss.x / 2, cy}, 22, 1, WHITE);

                const char* bestStr = TextFormat("%s %i", _("Best:"), game.highScore);
                Vector2 bs = MeasureTextEx(game.font, bestStr, 20, 1);
                DrawTextEx(game.font, bestStr,
                           (Vector2){cx - bs.x / 2, cy + 30}, 20, 1, GOLD);

                const char* restart = _("[Enter] Play again");
                Vector2 rs = MeasureTextEx(game.font, restart, 18, 1);
                DrawTextEx(game.font, restart,
                           (Vector2){cx - rs.x / 2, cy + 68}, 18, 1, GRAY);

                const char* menu = _("[M] Main menu");
                Vector2 ms = MeasureTextEx(game.font, menu, 18, 1);
                DrawTextEx(game.font, menu,
                           (Vector2){cx - ms.x / 2, cy + 92}, 18, 1, GRAY);
            }
        }

        DrawTitleBar(&game);
        EndDrawing();
    }

    if (game.snake.body) free(game.snake.body);
    UnloadFont(game.font);
    CloseWindow();

    return 0;
}
