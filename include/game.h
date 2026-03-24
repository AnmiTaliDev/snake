#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdbool.h>
#include "lang.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define TITLE_BAR_HEIGHT 30

// GRID_EASY (32px) -> 25x18 grid, GRID_MEDIUM (25px) -> 32x24, GRID_HARD (20px) -> 40x30
typedef enum { GRID_EASY = 32, GRID_MEDIUM = 25, GRID_HARD = 20 } GridSize;

typedef enum {
    FOOD_REGULAR = 0,
    FOOD_GOLD,      // 5x score, disappears
    FOOD_ROTTEN,    // -1 life, -1 length
    FOOD_SPEED      // Temporarily faster snake
} FoodType;

typedef enum { SCREEN_MENU, SCREEN_SETTINGS, SCREEN_GAME, SCREEN_PAUSE, SCREEN_GAMEOVER } GameScreen;

typedef struct Point {
    int x;
    int y;
} Point;

typedef struct Snake {
    Point* body;
    int length;
    int maxLength;
    Point speed;
    bool isAlive;
} Snake;

typedef struct Food {
    Point position;
    FoodType type;
    float timer; // For Gold Apple (seconds)
    bool active;
} Food;

typedef struct Settings {
    GridSize cellSize;
    bool enablePowerups;
    bool darkTheme;
    Language language;
    // Cheats
    bool wallPassThrough; // Snake wraps around instead of dying
    bool noCrash;         // Self-collision doesn't kill
} Settings;

typedef struct Game {
    GameScreen currentScreen;
    Snake snake;
    Food food;
    Settings settings;
    Font font;

    // Stats
    int score;
    int highScore;
    int lives;
    int frameCounter;
    int moveDelay;   // Frames per movement
    int boostTimer;  // Frames left for speed boost

    // Grid dimensions (dynamic)
    int gridWidth;
    int gridHeight;
} Game;

void InitGame(Game* game);
void UpdateGame(Game* game);
void DrawGame(Game* game);

void InitSnake(Game* game);
void UpdateSnake(Game* game);
void GrowSnake(Game* game);
void ShrinkSnake(Game* game);

void SpawnFood(Game* game);
void UpdateFood(Game* game);
void DrawFood(Game* game);

void DrawMenu(Game* game);
void UpdateMenu(Game* game);

void DrawSettings(Game* game);
void UpdateSettings(Game* game);

void SaveHighScore(int score);
int  LoadHighScore(void);

// Locale
void InitLocale(void);
void SetLanguage(Language lang);

// Utils
Color GetThemeColor(Game* game, const char* element);
bool  DrawButton(Game* game, const char* text, int x, int y, int fontSize, Color color);
void  DrawTitleBar(Game* game);

#endif // GAME_H
