#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include "raylib.h"
#include <vector>
#include <string>

enum Difficulty {
    DIFF_EASY = 0,
    DIFF_MEDIUM = 1,
    DIFF_HARD = 2
};

enum GameState {
    STATE_MENU,
    STATE_INSTRUCTIONS,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_LEVEL_CLEAR,
    STATE_VICTORY,
    STATE_GAME_OVER
};

enum PlatformType {
    PLATFORM_SOLID,
    PLATFORM_ICE,           // Ghețușul de pe Colina UniTBV
    PLATFORM_ONEWAY,        // Poduri și pasarele din campus
    PLATFORM_CRUMBLING,     // Cutii cadou fragile
    PLATFORM_MOVING_H,      // Telecabină Tâmpa / Platformă mobilă
    PLATFORM_MOVING_V,      // Lift vertical Corpul V
    PLATFORM_SPRING,        // Trambulină cadou cu arc
    PLATFORM_SPIKES         // Țurțuri / Țepi de gheață periculoși
};

struct Platform {
    Rectangle bounds;
    PlatformType type;
    Vector2 startPos;
    Vector2 endPos;
    float moveSpeed;
    float moveTimer;
    float crumbleTimer;
    bool crumbled;
    float respawnTimer;
    Color color;
};

enum CollectibleType {
    COLLECT_GIFT_RED,       // Cadou de Crăciun
    COLLECT_GIFT_GREEN,     // Cadou Verde Festiv
    COLLECT_GIFT_BLUE,      // Cadou Albastru UniTBV
    COLLECT_CANDY_CANE,     // Cafea Fierbinte de la Colină (Speed boost!)
    COLLECT_GOLDEN_BELL     // Carnet de Student cu Nota 10 (+1 Inimă / Viață)
};

struct Collectible {
    Vector2 pos;
    CollectibleType type;
    bool collected;
    float animTimer;
};

enum EnemyType {
    ENEMY_SNOWMAN,          // Om de zăpadă cu fular albastru UniTBV
    ENEMY_GINGERBREAD,      // Spiridușul Restanțier (fuge rapid)
    ENEMY_ICICLE,           // Țurțur ascuțit de pe corpurile universității
    ENEMY_SNOWBALL
};

struct Enemy {
    Vector2 pos;
    Vector2 size;
    Vector2 vel;
    EnemyType type;
    float minX;
    float maxX;
    int facing;
    bool alive;
    float stateTimer;
    bool triggered;
    float fallSpeed;
    float hopTimer;
};

struct Particle {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float size;
    float life;
    float maxLife;
};

struct Snowflake {
    Vector2 pos;
    float speedY;
    float size;
    float swayAmp;
    float swaySpeed;
    float swayOffset;
    float alpha;
};

struct Player {
    Vector2 pos;
    Vector2 vel;
    Vector2 size;
    bool isGrounded;
    bool isOnIce;
    int facing; // 1 = right, -1 = left
    float walkAnim;
    int lives;
    int maxLives;
    float invulnTimer;
    float coyoteTimer;
    float jumpBufferTimer;
    float speedBoostTimer;
    int score;
    int giftsCollected;
    int totalGiftsInLevel;
    Vector2 checkpointPos;
    bool dead;
    float deathTimer;
    float squishY;
};

struct LevelInfo {
    int id;
    std::string name;
    std::string subtitle;
    float width;
    float height;
    Rectangle exitTrigger;
    Vector2 spawnPos;
    Color skyTop;
    Color skyBottom;
    float windStrength;
    float requiredGiftRatio;
};

#endif // GAME_TYPES_H
