#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "raylib.h"
#include "game_types.h"
#include "audio_synth.h"
#include "level_data.h"
#include "renderer.h"

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

#include <vector>
#include <string>
#include <cmath>
#include <fstream>
#include <algorithm>

class GameManager;

#if defined(PLATFORM_WEB)
static GameManager* g_gameManagerPtr = nullptr;
static void WebUpdateLoop();
#endif

class GameManager {
private:
    int screenWidth;
    int screenHeight;
    std::string title;
    std::string bgMusicPath;
    Music customBgMusic;
    bool hasCustomMusic;

    GameSounds sounds;
    HolidayMusicPlayer music;

    int highScore;
    GameState state;
    Difficulty difficulty;
    int currentLevel;
    bool showInstructions;
    bool showCredits;
    float globalTimer;
    float levelTimer;
    float totalTimer;

    Player player;
    LevelInfo levelInfo;
    std::vector<Platform> platforms;
    std::vector<Collectible> collectibles;
    std::vector<Enemy> enemies;
    std::vector<Particle> particles;
    std::vector<Snowflake> snowflakes;
    Camera2D camera;

    int LoadHighScore() {
        std::ifstream file("highscore.dat");
        int hs = 0;
        if (file.is_open()) {
            file >> hs;
            file.close();
        }
        return hs;
    }

    void SaveHighScore(int hs) {
        std::ofstream file("highscore.dat");
        if (file.is_open()) {
            file << hs;
            file.close();
        }
    }

    void SpawnParticles(Vector2 pos, Color col, int count, float speed) {
        for (int i = 0; i < count; i++) {
            Particle p;
            p.pos = pos;
            float angle = (float)(rand() % 360) * (3.14159f / 180.0f);
            float spd = ((float)rand() / RAND_MAX * 0.8f + 0.2f) * speed;
            p.vel = { cosf(angle) * spd, sinf(angle) * spd };
            p.color = col;
            p.size = (float)(rand() % 4 + 2);
            p.life = 0.0f;
            p.maxLife = (float)rand() / RAND_MAX * 0.4f + 0.3f;
            particles.push_back(p);
        }
    }

public:
    GameManager(int width, int height, const std::string &gameTitle, const std::string &bgSoundPath = "")
        : screenWidth(width), screenHeight(height), title(gameTitle), bgMusicPath(bgSoundPath),
          hasCustomMusic(false), highScore(0), state(STATE_MENU), difficulty(DIFF_MEDIUM),
          currentLevel(1), showInstructions(false), showCredits(false), globalTimer(0.0f),
          levelTimer(0.0f), totalTimer(0.0f) {
        
        InitWindow(screenWidth, screenHeight, title.c_str());
        InitAudioDevice();
        SetTargetFPS(60);

        // Sound effects
        sounds.Init();

        // Background sound
        if (!bgMusicPath.empty() && FileExists(bgMusicPath.c_str())) {
            customBgMusic = LoadMusicStream(bgMusicPath.c_str());
            PlayMusicStream(customBgMusic);
            hasCustomMusic = true;
        } else {
            music.Init();
            hasCustomMusic = false;
        }

        highScore = LoadHighScore();

        // Camera setup
        camera = { 0 };
        camera.offset = { screenWidth * 0.5f, screenHeight * 0.65f };
        camera.zoom = 1.0f;

        // Snowflakes initialization
        for (int i = 0; i < 200; i++) {
            Snowflake s;
            s.pos = { (float)(rand() % screenWidth), (float)(rand() % screenHeight) };
            s.speedY = (float)(rand() % 60 + 40);
            s.size = (float)(rand() % 4 + 2);
            s.swayAmp = (float)(rand() % 30 + 15);
            s.swaySpeed = (float)(rand() % 20 + 10) * 0.1f;
            s.swayOffset = (float)(rand() % 100);
            s.alpha = (float)(rand() % 50 + 50) / 100.0f;
            snowflakes.push_back(s);
        }

        // Initialize Level 1
        BuildLevel(currentLevel, difficulty, levelInfo, platforms, collectibles, enemies, player);
    }

    ~GameManager() {
        if (hasCustomMusic) {
            UnloadMusicStream(customBgMusic);
        } else {
            music.Close();
        }
        sounds.Close();
        CloseAudioDevice();
        CloseWindow();
    }

    void SetState(GameState s) { state = s; }

    void HandleLogic() {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;
        globalTimer += dt;

        if (hasCustomMusic) {
            UpdateMusicStream(customBgMusic);
        } else {
            music.Update();
        }

        if (IsKeyPressed(KEY_M)) {
            sounds.soundMuted = !sounds.soundMuted;
            if (hasCustomMusic) {
                SetMusicVolume(customBgMusic, sounds.soundMuted ? 0.0f : 0.8f);
            } else {
                music.ToggleMute();
            }
        }

        if (IsKeyPressed(KEY_F)) {
            ToggleFullscreen();
        }

        // Update atmospheric snowflakes
        for (auto &s : snowflakes) {
            s.pos.y += s.speedY * dt;
            s.pos.x += sinf(globalTimer * s.swaySpeed + s.swayOffset) * s.swayAmp * dt + levelInfo.windStrength * 0.3f * dt;
            if (s.pos.y > screenHeight) {
                s.pos.y = -10;
                s.pos.x = (float)(rand() % screenWidth);
            }
            if (s.pos.x < 0) s.pos.x += screenWidth;
            if (s.pos.x > screenWidth) s.pos.x -= screenWidth;
        }

        // State Machine Update
        switch (state) {
            case STATE_MENU: {
                Vector2 mouse = GetMousePosition();

                if (!showInstructions && !showCredits) {
                    Rectangle playBtnRec = { (float)(screenWidth * 0.5f - 170), 458, 340, 62 };
                    if (CheckCollisionPointRec(mouse, playBtnRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        currentLevel = 1;
                        BuildLevel(currentLevel, difficulty, levelInfo, platforms, collectibles, enemies, player);
                        player.score = 0;
                        levelTimer = 0.0f;
                        totalTimer = 0.0f;
                        state = STATE_PLAYING;
                    }

                    Rectangle instBtnRec = { (float)(screenWidth * 0.5f - 240), 532, 225, 40 };
                    if (CheckCollisionPointRec(mouse, instBtnRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        showInstructions = true;
                    }

                    Rectangle credBtnRec = { (float)(screenWidth * 0.5f + 15), 532, 225, 40 };
                    if (CheckCollisionPointRec(mouse, credBtnRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        showCredits = true;
                    }
                } else if (showInstructions) {
                    Rectangle modalRec = { (float)(screenWidth * 0.5f - 360), (float)(screenHeight * 0.5f - 240), 720, 480 };
                    Rectangle closeRec = { (float)(screenWidth * 0.5f - 90), (float)(modalRec.y + modalRec.height - 65), 180, 45 };
                    if ((CheckCollisionPointRec(mouse, closeRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ||
                        IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                        showInstructions = false;
                    }
                } else if (showCredits) {
                    Rectangle modalRec = { (float)(screenWidth * 0.5f - 350), (float)(screenHeight * 0.5f - 200), 700, 400 };
                    Rectangle closeRec = { (float)(screenWidth * 0.5f - 90), (float)(modalRec.y + modalRec.height - 60), 180, 42 };
                    if ((CheckCollisionPointRec(mouse, closeRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ||
                        IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                        showCredits = false;
                    }
                }
                break;
            }

            case STATE_PLAYING: {
                levelTimer += dt;
                totalTimer += dt;

                if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                    state = STATE_PAUSED;
                    break;
                }
                if (IsKeyPressed(KEY_R)) {
                    levelTimer = 0.0f;
                    BuildLevel(currentLevel, difficulty, levelInfo, platforms, collectibles, enemies, player);
                }

                if (player.invulnTimer > 0.0f) player.invulnTimer -= dt;
                if (player.speedBoostTimer > 0.0f) player.speedBoostTimer -= dt;

                float moveDir = 0.0f;
                if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) moveDir -= 1.0f;
                if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) moveDir += 1.0f;

                if (moveDir != 0.0f) {
                    player.facing = (moveDir > 0) ? 1 : -1;
                    player.walkAnim += dt * (player.speedBoostTimer > 0.0f ? 1.5f : 1.0f);
                }

                float targetSpeed = (player.speedBoostTimer > 0.0f ? 380.0f : 260.0f) * moveDir;
                float accel = player.isOnIce ? (player.isGrounded ? 500.0f : 350.0f) : (player.isGrounded ? 2200.0f : 1200.0f);
                float friction = player.isOnIce ? 260.0f : 1800.0f;

                if (moveDir != 0.0f) {
                    if (player.vel.x < targetSpeed) {
                        player.vel.x = fminf(player.vel.x + accel * dt, targetSpeed);
                    } else if (player.vel.x > targetSpeed) {
                        player.vel.x = fmaxf(player.vel.x - accel * dt, targetSpeed);
                    }
                } else {
                    if (player.vel.x > 0.0f) {
                        player.vel.x = fmaxf(player.vel.x - friction * dt, 0.0f);
                    } else if (player.vel.x < 0.0f) {
                        player.vel.x = fminf(player.vel.x + friction * dt, 0.0f);
                    }
                }

                if (levelInfo.windStrength > 0.0f) {
                    float windGust = sinf(globalTimer * 2.5f) * levelInfo.windStrength;
                    player.vel.x += windGust * dt * 0.4f;
                }

                if (player.isGrounded) {
                    player.coyoteTimer = 0.12f;
                } else {
                    if (player.coyoteTimer > 0.0f) player.coyoteTimer -= dt;
                }

                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) {
                    player.jumpBufferTimer = 0.14f;
                } else {
                    if (player.jumpBufferTimer > 0.0f) player.jumpBufferTimer -= dt;
                }

                if (player.jumpBufferTimer > 0.0f && player.coyoteTimer > 0.0f) {
                    player.vel.y = -520.0f;
                    player.isGrounded = false;
                    player.coyoteTimer = 0.0f;
                    player.jumpBufferTimer = 0.0f;
                    sounds.Play(sounds.jump);
                    SpawnParticles({ player.pos.x + player.size.x * 0.5f, player.pos.y + player.size.y }, WHITE, 8, 80.0f);
                }

                if ((IsKeyReleased(KEY_W) || IsKeyReleased(KEY_SPACE) || IsKeyReleased(KEY_UP)) && player.vel.y < -120.0f) {
                    player.vel.y *= 0.5f;
                }

                player.vel.y += 1150.0f * dt;
                if (player.vel.y > 750.0f) player.vel.y = 750.0f;

                // Platforms update
                for (auto &plat : platforms) {
                    if (plat.type == PLATFORM_MOVING_H) {
                        plat.moveTimer += dt;
                        float offset = (sinf(plat.moveTimer * plat.moveSpeed * 0.02f) + 1.0f) * 0.5f;
                        plat.bounds.x = plat.startPos.x + (plat.endPos.x - plat.startPos.x) * offset;
                    } else if (plat.type == PLATFORM_MOVING_V) {
                        plat.moveTimer += dt;
                        float offset = (sinf(plat.moveTimer * plat.moveSpeed * 0.02f) + 1.0f) * 0.5f;
                        plat.bounds.y = plat.startPos.y + (plat.endPos.y - plat.startPos.y) * offset;
                    } else if (plat.type == PLATFORM_CRUMBLING) {
                        if (plat.crumbled) {
                            plat.respawnTimer += dt;
                            if (plat.respawnTimer > 3.0f) {
                                plat.crumbled = false;
                                plat.crumbleTimer = 0.0f;
                                plat.respawnTimer = 0.0f;
                            }
                        } else if (plat.crumbleTimer > 0.0f) {
                            plat.crumbleTimer += dt;
                            if (plat.crumbleTimer > 0.75f) {
                                plat.crumbled = true;
                                SpawnParticles({ plat.bounds.x + plat.bounds.width * 0.5f, plat.bounds.y + plat.bounds.height * 0.5f }, (Color){ 255, 215, 0, 255 }, 16, 120.0f);
                                sounds.Play(sounds.stomp);
                            }
                        }
                    }
                }

                // Player Move X
                player.pos.x += player.vel.x * dt;
                Rectangle playerRecX = { player.pos.x, player.pos.y, player.size.x, player.size.y };

                for (const auto &plat : platforms) {
                    if (plat.crumbled) continue;
                    if (plat.type == PLATFORM_ONEWAY || plat.type == PLATFORM_SPIKES) continue;

                    if (CheckCollisionRecs(playerRecX, plat.bounds)) {
                        if (player.vel.x > 0) {
                            player.pos.x = plat.bounds.x - player.size.x;
                            player.vel.x = 0;
                        } else if (player.vel.x < 0) {
                            player.pos.x = plat.bounds.x + plat.bounds.width;
                            player.vel.x = 0;
                        }
                    }
                }

                if (player.pos.x < 0) {
                    player.pos.x = 0;
                    player.vel.x = 0;
                }
                if (player.pos.x > levelInfo.width - player.size.x) {
                    player.pos.x = levelInfo.width - player.size.x;
                    player.vel.x = 0;
                }

                // Player Move Y
                float prevY = player.pos.y;
                player.pos.y += player.vel.y * dt;
                Rectangle playerRecY = { player.pos.x, player.pos.y, player.size.x, player.size.y };

                player.isGrounded = false;
                player.isOnIce = false;

                for (auto &plat : platforms) {
                    if (plat.crumbled) continue;

                    if (plat.type == PLATFORM_SPIKES) {
                        if (CheckCollisionRecs(playerRecY, plat.bounds)) {
                            if (player.invulnTimer <= 0.0f) {
                                player.lives--;
                                player.invulnTimer = 2.0f;
                                sounds.Play(sounds.hurt);
                                player.vel.y = -400.0f;
                                if (player.lives <= 0) {
                                    state = STATE_GAME_OVER;
                                    sounds.Play(sounds.gameOver);
                                }
                            }
                        }
                        continue;
                    }

                    if (plat.type == PLATFORM_ONEWAY) {
                        bool dropThrough = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
                        if (!dropThrough && player.vel.y > 0.0f &&
                            (prevY + player.size.y <= plat.bounds.y + 6.0f) &&
                            CheckCollisionRecs(playerRecY, plat.bounds)) {
                            player.pos.y = plat.bounds.y - player.size.y;
                            player.vel.y = 0;
                            player.isGrounded = true;
                        }
                        continue;
                    }

                    if (CheckCollisionRecs(playerRecY, plat.bounds)) {
                        if (player.vel.y > 0.0f) {
                            player.pos.y = plat.bounds.y - player.size.y;
                            player.vel.y = 0;
                            player.isGrounded = true;

                            if (plat.type == PLATFORM_ICE) {
                                player.isOnIce = true;
                            } else if (plat.type == PLATFORM_SPRING) {
                                player.vel.y = -760.0f;
                                player.isGrounded = false;
                                sounds.Play(sounds.bounce);
                                SpawnParticles({ player.pos.x + player.size.x * 0.5f, plat.bounds.y }, (Color){ 255, 215, 0, 255 }, 12, 100.0f);
                            } else if (plat.type == PLATFORM_CRUMBLING) {
                                if (plat.crumbleTimer == 0.0f) plat.crumbleTimer = 0.01f;
                            }
                        } else if (player.vel.y < 0.0f) {
                            player.pos.y = plat.bounds.y + plat.bounds.height;
                            player.vel.y = 0;
                        }
                    }
                }

                if (player.pos.y > levelInfo.height + 50.0f) {
                    player.lives--;
                    sounds.Play(sounds.hurt);
                    if (player.lives <= 0) {
                        state = STATE_GAME_OVER;
                        sounds.Play(sounds.gameOver);
                    } else {
                        player.pos = player.checkpointPos;
                        player.vel = { 0, 0 };
                        player.invulnTimer = 1.5f;
                    }
                }

                // Collectibles
                Rectangle playerFullRec = { player.pos.x, player.pos.y, player.size.x, player.size.y };
                float scoreMultiplier = (difficulty == DIFF_EASY) ? 1.0f : (difficulty == DIFF_MEDIUM ? 1.5f : 2.5f);

                for (auto &c : collectibles) {
                    if (c.collected) continue;

                    Rectangle cRec = { c.pos.x - 12, c.pos.y - 12, 24, 24 };
                    if (CheckCollisionRecs(playerFullRec, cRec)) {
                        c.collected = true;
                        sounds.Play(sounds.collect);

                        if (c.type == COLLECT_GIFT_RED || c.type == COLLECT_GIFT_GREEN || c.type == COLLECT_GIFT_BLUE) {
                            player.giftsCollected++;
                            player.score += (int)(100 * scoreMultiplier);
                            Color pCol = (c.type == COLLECT_GIFT_BLUE) ? (Color){ 20, 110, 240, 255 } : (Color){ 255, 215, 0, 255 };
                            SpawnParticles(c.pos, pCol, 15, 90.0f);
                        } else if (c.type == COLLECT_CANDY_CANE) {
                            player.speedBoostTimer = 5.0f;
                            player.score += (int)(150 * scoreMultiplier);
                            SpawnParticles(c.pos, (Color){ 255, 120, 40, 255 }, 20, 110.0f);
                        } else if (c.type == COLLECT_GOLDEN_BELL) {
                            if (player.lives < player.maxLives) player.lives++;
                            player.score += (int)(200 * scoreMultiplier);
                            SpawnParticles(c.pos, (Color){ 255, 235, 100, 255 }, 25, 130.0f);
                        }
                    }
                }

                // Enemies
                for (auto &e : enemies) {
                    if (!e.alive) continue;

                    if (e.type == ENEMY_ICICLE) {
                        if (!e.triggered) {
                            if (fabsf(player.pos.x + player.size.x * 0.5f - (e.pos.x + e.size.x * 0.5f)) < 90.0f &&
                                player.pos.y > e.pos.y) {
                                e.triggered = true;
                                e.stateTimer = 0.0f;
                            }
                        } else {
                            e.stateTimer += dt;
                            if (e.stateTimer >= 0.35f) {
                                e.pos.y += e.fallSpeed * dt;

                                for (const auto &plat : platforms) {
                                    if (plat.crumbled) continue;
                                    if (CheckCollisionRecs({ e.pos.x, e.pos.y, e.size.x, e.size.y }, plat.bounds)) {
                                        e.alive = false;
                                        SpawnParticles({ e.pos.x + e.size.x * 0.5f, e.pos.y + e.size.y }, (Color){ 180, 230, 255, 255 }, 12, 80.0f);
                                        break;
                                    }
                                }
                            }
                        }
                    } else {
                        e.pos.x += e.vel.x * dt;
                        if (e.pos.x <= e.minX) {
                            e.pos.x = e.minX;
                            e.vel.x = -e.vel.x;
                            e.facing = 1;
                        } else if (e.pos.x + e.size.x >= e.maxX) {
                            e.pos.x = e.maxX - e.size.x;
                            e.vel.x = -e.vel.x;
                            e.facing = -1;
                        }
                    }

                    Rectangle eRec = { e.pos.x, e.pos.y, e.size.x, e.size.y };
                    if (CheckCollisionRecs(playerFullRec, eRec)) {
                        if (e.type == ENEMY_ICICLE) {
                            if (player.invulnTimer <= 0.0f) {
                                player.lives--;
                                player.invulnTimer = (difficulty == DIFF_EASY) ? 2.5f : (difficulty == DIFF_MEDIUM ? 1.8f : 1.0f);
                                sounds.Play(sounds.hurt);
                                e.alive = false;
                                SpawnParticles(e.pos, (Color){ 180, 230, 255, 255 }, 14, 90.0f);
                                if (player.lives <= 0) {
                                    state = STATE_GAME_OVER;
                                    sounds.Play(sounds.gameOver);
                                }
                            }
                        } else {
                            bool isStomp = (player.vel.y > 60.0f && (player.pos.y + player.size.y - player.vel.y * dt) <= e.pos.y + 16.0f);

                            if (isStomp) {
                                e.alive = false;
                                player.vel.y = -440.0f;
                                player.score += (int)(120 * scoreMultiplier);
                                sounds.Play(sounds.stomp);
                                SpawnParticles({ e.pos.x + e.size.x * 0.5f, e.pos.y + 10 }, (Color){ 245, 248, 255, 255 }, 18, 110.0f);
                            } else {
                                if (player.invulnTimer <= 0.0f) {
                                    player.lives--;
                                    player.invulnTimer = (difficulty == DIFF_EASY) ? 2.5f : (difficulty == DIFF_MEDIUM ? 1.8f : 1.0f);
                                    sounds.Play(sounds.hurt);
                                    int knockDir = (player.pos.x < e.pos.x) ? -1 : 1;
                                    player.vel.x = knockDir * 280.0f;
                                    player.vel.y = -260.0f;

                                    if (player.lives <= 0) {
                                        state = STATE_GAME_OVER;
                                        sounds.Play(sounds.gameOver);
                                    }
                                }
                            }
                        }
                    }
                }

                // Check Goal
                int reqGifts = (int)ceilf(player.totalGiftsInLevel * levelInfo.requiredGiftRatio);
                bool quotaMet = player.giftsCollected >= reqGifts;

                if (quotaMet && CheckCollisionRecs(playerFullRec, levelInfo.exitTrigger)) {
                    sounds.Play(sounds.win);
                    player.score += (int)(500 * scoreMultiplier);

                    if (player.score > highScore) {
                        highScore = player.score;
                        SaveHighScore(highScore);
                    }

                    if (currentLevel < 3) {
                        state = STATE_LEVEL_CLEAR;
                    } else {
                        state = STATE_VICTORY;
                    }
                }

                // Camera follow
                float targetCamX = player.pos.x + player.size.x * 0.5f;
                float targetCamY = player.pos.y + player.size.y * 0.5f;

                float minCamX = screenWidth * 0.5f;
                float maxCamX = levelInfo.width - screenWidth * 0.5f;
                if (targetCamX < minCamX) targetCamX = minCamX;
                if (targetCamX > maxCamX) targetCamX = maxCamX;

                camera.target.x += (targetCamX - camera.target.x) * 0.12f;
                camera.target.y += (targetCamY - camera.target.y) * 0.10f;
                break;
            }

            case STATE_PAUSED: {
                Vector2 mouse = GetMousePosition();
                Rectangle resRec = { (float)(screenWidth * 0.5f - 120), (float)(screenHeight * 0.5f - 55), 240, 45 };
                Rectangle rstRec = { (float)(screenWidth * 0.5f - 120), (float)(screenHeight * 0.5f + 5), 240, 45 };
                Rectangle menRec = { (float)(screenWidth * 0.5f - 120), (float)(screenHeight * 0.5f + 65), 240, 45 };

                if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE) ||
                    (CheckCollisionPointRec(mouse, resRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))) {
                    state = STATE_PLAYING;
                } else if (CheckCollisionPointRec(mouse, rstRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    levelTimer = 0.0f;
                    BuildLevel(currentLevel, difficulty, levelInfo, platforms, collectibles, enemies, player);
                    state = STATE_PLAYING;
                } else if (CheckCollisionPointRec(mouse, menRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    state = STATE_MENU;
                }
                break;
            }

            case STATE_LEVEL_CLEAR: {
                Vector2 mouse = GetMousePosition();
                Rectangle btnRec = { (float)(screenWidth * 0.5f - 150), (float)(screenHeight * 0.5f + 80), 300, 55 };
                if ((CheckCollisionPointRec(mouse, btnRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ||
                    IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                    currentLevel++;
                    levelTimer = 0.0f;
                    BuildLevel(currentLevel, difficulty, levelInfo, platforms, collectibles, enemies, player);
                    state = STATE_PLAYING;
                }
                break;
            }

            case STATE_VICTORY: {
                Vector2 mouse = GetMousePosition();
                Rectangle btnRec = { (float)(screenWidth * 0.5f - 140), (float)(screenHeight * 0.5f + 100), 280, 60 };
                if ((CheckCollisionPointRec(mouse, btnRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ||
                    IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
                    state = STATE_MENU;
                }
                break;
            }

            case STATE_GAME_OVER: {
                Vector2 mouse = GetMousePosition();
                Rectangle retryRec = { (float)(screenWidth * 0.5f - 110), (float)(screenHeight * 0.5f + 20), 220, 50 };
                Rectangle menuRec = { (float)(screenWidth * 0.5f - 110), (float)(screenHeight * 0.5f + 85), 220, 40 };

                if ((CheckCollisionPointRec(mouse, retryRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ||
                    IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_R)) {
                    levelTimer = 0.0f;
                    BuildLevel(currentLevel, difficulty, levelInfo, platforms, collectibles, enemies, player);
                    state = STATE_PLAYING;
                } else if (CheckCollisionPointRec(mouse, menuRec) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    state = STATE_MENU;
                }
                break;
            }

            default: break;
        }

        // Particles
        for (size_t i = 0; i < particles.size();) {
            particles[i].life += dt;
            particles[i].pos.x += particles[i].vel.x * dt;
            particles[i].pos.y += particles[i].vel.y * dt;
            if (particles[i].life >= particles[i].maxLife) {
                particles.erase(particles.begin() + i);
            } else {
                i++;
            }
        }
    }

    void HandleRender() {
        BeginDrawing();
        ClearBackground((Color){ 10, 22, 50, 255 });

        if (state == STATE_MENU) {
            DrawStartMenu(difficulty, highScore, globalTimer, showInstructions, showCredits, snowflakes);
        } else {
            DrawParallaxBackground(levelInfo, camera, globalTimer);

            BeginMode2D(camera);

            for (const auto &p : platforms) {
                DrawPlatformEx(p, globalTimer);
            }

            int reqGifts = (int)ceilf(player.totalGiftsInLevel * levelInfo.requiredGiftRatio);
            bool unlocked = player.giftsCollected >= reqGifts;
            DrawLevelGoal(levelInfo.id, levelInfo.exitTrigger, globalTimer, unlocked);

            for (const auto &c : collectibles) {
                DrawCollectible(c, globalTimer);
            }

            for (const auto &e : enemies) {
                if (!e.alive) continue;
                if (e.type == ENEMY_SNOWMAN) DrawSnowman(e, globalTimer);
                else if (e.type == ENEMY_GINGERBREAD) DrawGingerbread(e, globalTimer);
                else if (e.type == ENEMY_ICICLE) DrawIcicle(e);
            }

            DrawSanta(player, globalTimer);

            for (const auto &p : particles) {
                float alpha = (1.0f - p.life / p.maxLife);
                Color pCol = p.color;
                pCol.a = (unsigned char)(alpha * 255);
                DrawCircle((int)p.pos.x, (int)p.pos.y, p.size * alpha, pCol);
            }

            EndMode2D();

            for (const auto &s : snowflakes) {
                DrawCircle((int)s.pos.x, (int)s.pos.y, s.size, (Color){ 255, 255, 255, (unsigned char)(s.alpha * 190) });
            }

            DrawHUD(player, levelInfo, difficulty, globalTimer, highScore, levelTimer);

            if (state == STATE_PAUSED) {
                DrawPauseOverlay();
            } else if (state == STATE_LEVEL_CLEAR) {
                DrawLevelClearScreen(levelInfo.id, player.score, player.giftsCollected, player.totalGiftsInLevel, globalTimer, levelTimer);
            } else if (state == STATE_VICTORY) {
                DrawVictoryScreen(player.score, difficulty, globalTimer, totalTimer);
            } else if (state == STATE_GAME_OVER) {
                DrawGameOverScreen(player.score, globalTimer, levelTimer);
            }
        }

        EndDrawing();
    }

    void Start() {
#if defined(PLATFORM_WEB)
        g_gameManagerPtr = this;
        emscripten_set_main_loop(WebUpdateLoop, 0, 1);
#else
        while (!WindowShouldClose()) {
            HandleLogic();
            HandleRender();
        }
#endif
    }
};

#if defined(PLATFORM_WEB)
static void WebUpdateLoop() {
    if (g_gameManagerPtr) {
        g_gameManagerPtr->HandleLogic();
        g_gameManagerPtr->HandleRender();
    }
}
#endif

#endif // GAMEMANAGER_H
