#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "game_types.h"
#include <cmath>
#include <string>

// Helper to draw cozy rounded rectangles with borders
inline void DrawCozyRect(Rectangle rec, Color fill, Color border, float roundness = 0.2f, float thick = 2.0f) {
    DrawRectangleRounded(rec, roundness, 8, fill);
    DrawRectangleRoundedLinesEx(rec, roundness, 8, thick, border);
}

// Draw procedural Santa Claus - Student la Universitatea Transilvania din Brasov
inline void DrawSanta(const Player &p, float globalTimer) {
    float x = p.pos.x + p.size.x * 0.5f;
    float y = p.pos.y + p.size.y;
    int dir = p.facing;

    // Invulnerability blink
    if (p.invulnTimer > 0.0f) {
        if ((int)(p.invulnTimer * 14.0f) % 2 == 0) return;
    }

    // Walking leg animation offset
    float legWalk = 0.0f;
    if (p.isGrounded && fabsf(p.vel.x) > 10.0f) {
        legWalk = sinf(p.walkAnim * 12.0f) * 6.0f;
    }

    // Speed boost glow effect (de la cafeaua de la Colină!)
    if (p.speedBoostTimer > 0.0f) {
        DrawCircle((int)x, (int)(y - 24), 28.0f, (Color){ 70, 160, 255, 80 });
    }

    // 1. Boots (Dark winter boots)
    DrawRectangle((int)(x - 11 + legWalk), (int)(y - 8), 9, 8, (Color){ 35, 25, 20, 255 });
    DrawRectangle((int)(x + 2 - legWalk), (int)(y - 8), 9, 8, (Color){ 35, 25, 20, 255 });
    // White fur cuffs above boots
    DrawRectangle((int)(x - 12 + legWalk), (int)(y - 11), 11, 4, (Color){ 245, 245, 250, 255 });
    DrawRectangle((int)(x + 1 - legWalk), (int)(y - 11), 11, 4, (Color){ 245, 245, 250, 255 });

    // 2. Red Coat Body
    Rectangle coatRec = { x - 13, y - 30, 26, 20 };
    DrawRectangleRounded(coatRec, 0.35f, 6, (Color){ 215, 30, 35, 255 });
    // Fluffy white bottom trim
    DrawRectangleRounded({ x - 14, y - 13, 28, 5 }, 0.5f, 4, (Color){ 250, 250, 255, 255 });

    // 3. Black Belt with Golden Buckle
    DrawRectangle((int)(x - 13), (int)(y - 21), 26, 6, (Color){ 25, 25, 25, 255 });
    DrawRectangle((int)(x - 5), (int)(y - 22), 10, 8, (Color){ 255, 215, 0, 255 });
    DrawRectangle((int)(x - 3), (int)(y - 20), 6, 4, (Color){ 40, 30, 10, 255 });

    // 4. White Beard
    DrawCircle((int)(x + dir * 2), (int)(y - 24), 9.0f, (Color){ 245, 245, 255, 255 });
    DrawCircle((int)(x + dir * 4), (int)(y - 20), 8.0f, (Color){ 250, 250, 255, 255 });
    DrawCircle((int)(x - dir * 2), (int)(y - 22), 7.5f, (Color){ 240, 240, 250, 255 });

    // 5. Head / Face
    DrawCircle((int)x, (int)(y - 32), 9.0f, (Color){ 255, 218, 185, 255 });
    // Rosy cheek
    DrawCircle((int)(x + dir * 5), (int)(y - 30), 3.0f, (Color){ 255, 140, 140, 180 });
    // Eye
    DrawCircle((int)(x + dir * 4), (int)(y - 34), 2.0f, (Color){ 20, 20, 20, 255 });
    DrawCircle((int)(x + dir * 5), (int)(y - 35), 0.8f, WHITE);
    // Red nose
    DrawCircle((int)(x + dir * 7), (int)(y - 31), 3.2f, (Color){ 230, 60, 60, 255 });

    // 6. Santa Hat
    DrawRectangleRounded({ x - 12, y - 41, 24, 7 }, 0.6f, 6, (Color){ 250, 250, 255, 255 });
    Vector2 hatP1 = { x - 10, y - 40 };
    Vector2 hatP2 = { x + 8, y - 40 };
    Vector2 hatP3 = { x - dir * 14, y - 50 };
    DrawTriangle(hatP1, hatP2, hatP3, (Color){ 215, 30, 35, 255 });
    float pomBob = sinf(globalTimer * 8.0f) * 1.5f;
    DrawCircle((int)(x - dir * 14), (int)(y - 50 + pomBob), 4.5f, (Color){ 255, 255, 255, 255 });

    // 7. UniTBV Royal Blue Student Scarf!
    // Scarf neck band (Royal Blue with white striping)
    DrawRectangleRounded({ x - 12, y - 28, 24, 6 }, 0.4f, 4, (Color){ 10, 85, 190, 255 });
    DrawRectangle((int)(x - 4), (int)(y - 28), 8, 6, WHITE);
    // Scarf trailing tail blowing in Brașov wind
    float scarfWave = sinf(globalTimer * 10.0f) * 3.0f;
    DrawRectangle((int)(x - dir * 11 + scarfWave * 0.5f), (int)(y - 24), 6, 12, (Color){ 10, 85, 190, 255 });
    DrawRectangle((int)(x - dir * 11 + scarfWave * 0.5f), (int)(y - 14), 6, 2, WHITE); // white fringe

    // 8. Festive Mitten
    DrawCircle((int)(x + dir * 10), (int)(y - 22), 4.5f, (Color){ 10, 85, 190, 255 }); // UniTBV Blue mitten!
}

// Draw Snowman Enemy with UniTBV Scarf
inline void DrawSnowman(const Enemy &e, float timer) {
    float x = e.pos.x + e.size.x * 0.5f;
    float y = e.pos.y + e.size.y;
    int dir = e.facing;

    // Bottom snowball
    DrawCircle((int)x, (int)(y - 14), 16.0f, (Color){ 240, 245, 255, 255 });
    DrawCircleLines((int)x, (int)(y - 14), 16.0f, (Color){ 190, 210, 235, 255 });
    // Bottom coal buttons
    DrawCircle((int)x, (int)(y - 17), 2.2f, (Color){ 30, 30, 35, 255 });
    DrawCircle((int)x, (int)(y - 10), 2.2f, (Color){ 30, 30, 35, 255 });

    // Head snowball
    DrawCircle((int)x, (int)(y - 33), 12.0f, (Color){ 248, 250, 255, 255 });
    DrawCircleLines((int)x, (int)(y - 33), 12.0f, (Color){ 190, 210, 235, 255 });

    // UniTBV Scarf (Royal Blue & White)
    DrawRectangleRounded({ x - 10, y - 24, 20, 6 }, 0.5f, 4, (Color){ 10, 90, 200, 255 });
    DrawRectangle((int)(x - 3), (int)(y - 24), 6, 6, WHITE);
    // Scarf tail
    DrawRectangle((int)(x - dir * 8), (int)(y - 20), 5, 10, (Color){ 10, 90, 200, 255 });

    // Coal eyes
    DrawCircle((int)(x + dir * 4), (int)(y - 35), 1.8f, (Color){ 30, 30, 35, 255 });
    // Carrot nose
    Vector2 n1 = { x + dir * 5, y - 32 };
    Vector2 n2 = { x + dir * 5, y - 30 };
    Vector2 n3 = { x + dir * 14, y - 31 };
    DrawTriangle(n1, n2, n3, (Color){ 255, 130, 20, 255 });

    // Black Top Hat with UniTBV Blue ribbon
    DrawRectangle((int)(x - 11), (int)(y - 44), 22, 3, (Color){ 35, 35, 40, 255 });
    DrawRectangle((int)(x - 7), (int)(y - 56), 14, 12, (Color){ 45, 45, 50, 255 });
    DrawRectangle((int)(x - 7), (int)(y - 47), 14, 3, (Color){ 20, 110, 230, 255 });
}

// Draw Spiridușul Restanțier (Gingerbread Guard with exam sheet)
inline void DrawGingerbread(const Enemy &e, float timer) {
    float x = e.pos.x + e.size.x * 0.5f;
    float y = e.pos.y + e.size.y;
    int dir = e.facing;

    Color cookieColor = (Color){ 180, 105, 50, 255 };

    // Head
    DrawCircle((int)x, (int)(y - 28), 10.0f, cookieColor);
    // Body
    DrawRectangleRounded({ x - 9, y - 20, 18, 14 }, 0.4f, 4, cookieColor);
    // Legs
    DrawRectangle((int)(x - 8), (int)(y - 8), 6, 8, cookieColor);
    DrawRectangle((int)(x + 2), (int)(y - 8), 6, 8, cookieColor);

    // White icing trim
    DrawRectangle((int)(x - 8), (int)(y - 4), 6, 2, WHITE);
    DrawRectangle((int)(x + 2), (int)(y - 4), 6, 2, WHITE);

    // Face
    DrawCircle((int)(x + dir * 3), (int)(y - 30), 1.5f, WHITE);
    DrawCircle((int)(x - dir * 2), (int)(y - 30), 1.5f, WHITE);
    // Buttons (Blue UniTBV & Red)
    DrawCircle((int)x, (int)(y - 16), 2.2f, (Color){ 20, 100, 220, 255 });
    DrawCircle((int)x, (int)(y - 10), 2.2f, (Color){ 220, 40, 40, 255 });

    // Exam ticket / restanță sheet in hand
    DrawRectangle((int)(x + dir * 8), (int)(y - 20), 7, 9, WHITE);
    DrawRectangle((int)(x + dir * 9), (int)(y - 18), 5, 1, RED); // "Restanță" mark

    // Student festive cap
    Vector2 hp1 = { x - 7, y - 36 };
    Vector2 hp2 = { x + 7, y - 36 };
    Vector2 hp3 = { x + dir * 4, y - 44 };
    DrawTriangle(hp1, hp2, hp3, (Color){ 15, 80, 180, 255 });
    DrawCircle((int)(x + dir * 4), (int)(y - 44), 2.5f, (Color){ 255, 215, 0, 255 });
}

// Draw Falling Icicle
inline void DrawIcicle(const Enemy &e) {
    float x = e.pos.x + e.size.x * 0.5f;
    float topY = e.pos.y;
    float botY = e.pos.y + e.size.y;

    float wobble = 0.0f;
    if (e.triggered && e.stateTimer < 0.35f) {
        wobble = sinf(e.stateTimer * 45.0f) * 3.0f;
    }

    Vector2 p1 = { x - e.size.x * 0.5f + wobble, topY };
    Vector2 p2 = { x + e.size.x * 0.5f + wobble, topY };
    Vector2 p3 = { x + wobble, botY };

    DrawTriangle(p1, p2, p3, (Color){ 160, 230, 255, 230 });
    DrawLineEx({ x - 2 + wobble, topY + 2 }, { x + wobble, botY - 4 }, 2.0f, (Color){ 245, 255, 255, 240 });
}

// Draw Collectible
inline void DrawCollectible(const Collectible &c, float timer) {
    if (c.collected) return;

    float bob = sinf(timer * 4.0f + c.animTimer) * 4.5f;
    float x = c.pos.x;
    float y = c.pos.y + bob;

    if (c.type == COLLECT_GIFT_RED || c.type == COLLECT_GIFT_GREEN || c.type == COLLECT_GIFT_BLUE) {
        Color boxColor;
        Color ribbonColor;

        if (c.type == COLLECT_GIFT_BLUE) {
            boxColor = (Color){ 15, 90, 210, 255 };      // UniTBV Royal Blue!
            ribbonColor = (Color){ 255, 255, 255, 255 }; // White Ribbon
        } else if (c.type == COLLECT_GIFT_RED) {
            boxColor = (Color){ 220, 35, 45, 255 };      // Santa Red
            ribbonColor = (Color){ 255, 215, 0, 255 };   // Gold Ribbon
        } else {
            boxColor = (Color){ 30, 160, 70, 255 };      // Christmas Pine Green
            ribbonColor = (Color){ 255, 215, 0, 255 };
        }

        // Gift Box
        Rectangle boxRec = { x - 12, y - 12, 24, 24 };
        DrawRectangleRounded(boxRec, 0.2f, 4, boxColor);
        DrawRectangleRoundedLinesEx(boxRec, 0.2f, 4, 1.5f, (Color){ 255, 255, 255, 140 });

        // Ribbons
        DrawRectangle((int)(x - 3), (int)(y - 12), 6, 24, ribbonColor);
        DrawRectangle((int)(x - 12), (int)(y - 3), 24, 6, ribbonColor);

        // Top Bow
        DrawCircle((int)(x - 4), (int)(y - 14), 4.0f, ribbonColor);
        DrawCircle((int)(x + 4), (int)(y - 14), 4.0f, ribbonColor);
        DrawCircle((int)x, (int)(y - 13), 2.5f, (Color){ 255, 240, 150, 255 });

        // If UniTBV blue gift, draw miniature "U" monogram
        if (c.type == COLLECT_GIFT_BLUE) {
            DrawText("U", (int)(x - 4), (int)(y - 7), 10, WHITE);
        }
    }
    else if (c.type == COLLECT_CANDY_CANE) {
        // Cafea Fierbinte de la Automat / Colină (sau Covrig cald de Brașov!)
        // Coffee Cup with festive sleeve & steam
        DrawRectangleRounded({ x - 7, y - 6, 14, 17 }, 0.2f, 4, WHITE);
        DrawRectangle((int)(x - 7), (int)(y - 1), 14, 7, (Color){ 180, 50, 40, 255 }); // festive sleeve
        DrawRectangle((int)(x - 8), (int)(y - 8), 16, 3, (Color){ 60, 60, 60, 255 });  // lid
        // Steam puffs
        float steamOff = fmodf(timer * 20.0f, 15.0f);
        DrawCircle((int)(x + sinf(timer * 4.0f) * 2.0f), (int)(y - 10 - steamOff), 2.0f, (Color){ 255, 255, 255, (unsigned char)(180 - steamOff * 10) });
    }
    else if (c.type == COLLECT_GOLDEN_BELL) {
        // Carnet de Student UniTBV cu Nota 10!
        Rectangle bookRec = { x - 10, y - 11, 20, 24 };
        DrawRectangleRounded(bookRec, 0.15f, 4, (Color){ 10, 70, 180, 255 }); // UniTBV Blue cover
        DrawRectangleRoundedLinesEx(bookRec, 0.15f, 4, 1.5f, (Color){ 255, 215, 0, 255 }); // Gold edge
        DrawText("10", (int)(x - 6), (int)(y - 5), 12, (Color){ 255, 215, 0, 255 });
        // Golden sparkle
        DrawCircle((int)(x + 7), (int)(y - 8), 2.5f, (Color){ 255, 240, 120, 255 });
    }

    // Sparkles
    float sparkAngle = timer * 3.0f + c.animTimer * 2.0f;
    float sx = x + cosf(sparkAngle) * 16.0f;
    float sy = y + sinf(sparkAngle) * 12.0f;
    DrawCircle((int)sx, (int)sy, 2.0f, (Color){ 255, 255, 220, 200 });
}

// Draw Platform
inline void DrawPlatformEx(const Platform &p, float timer) {
    if (p.crumbled) return;

    Rectangle rec = p.bounds;

    if (p.type == PLATFORM_SOLID) {
        // Brașov stone & snow
        DrawRectangleRec(rec, (Color){ 65, 80, 110, 255 });
        Rectangle snowRec = { rec.x, rec.y, rec.width, fminf(18.0f, rec.height) };
        DrawRectangleRounded(snowRec, 0.3f, 4, (Color){ 245, 248, 255, 255 });
        for (float sx = rec.x + 10; sx < rec.x + rec.width - 15; sx += 35) {
            DrawCircle((int)sx, (int)(rec.y + 16), 4.0f, (Color){ 245, 248, 255, 255 });
        }
    }
    else if (p.type == PLATFORM_ICE) {
        // Ghețușul de pe aleea Colinei
        DrawRectangleRounded(rec, 0.25f, 4, (Color){ 130, 220, 255, 210 });
        DrawRectangleRoundedLinesEx(rec, 0.25f, 4, 2.0f, (Color){ 220, 250, 255, 255 });
        DrawLineEx({ rec.x + 10, rec.y + 4 }, { rec.x + rec.width - 20, rec.y + 4 }, 2.0f, (Color){ 255, 255, 255, 220 });
        DrawLineEx({ rec.x + 15, rec.y + 12 }, { rec.x + 45, rec.y + 12 }, 1.5f, (Color){ 255, 255, 255, 180 });
    }
    else if (p.type == PLATFORM_ONEWAY) {
        // Pasarelele și punțile din campusul UniTBV
        DrawRectangleRounded(rec, 0.3f, 4, (Color){ 160, 110, 60, 255 });
        DrawRectangleRounded({ rec.x, rec.y, rec.width, 6 }, 0.4f, 4, WHITE);
    }
    else if (p.type == PLATFORM_CRUMBLING) {
        float shake = 0.0f;
        if (p.crumbleTimer > 0.0f) {
            shake = sinf(p.crumbleTimer * 50.0f) * 4.0f;
        }
        Rectangle cRec = { rec.x + shake, rec.y, rec.width, rec.height };
        DrawRectangleRounded(cRec, 0.2f, 4, (Color){ 230, 180, 40, 255 });
        DrawRectangle((int)(cRec.x + cRec.width * 0.5f - 4), (int)cRec.y, 8, (int)cRec.height, (Color){ 220, 40, 40, 255 });
        DrawRectangleRoundedLinesEx(cRec, 0.2f, 4, 2.0f, (Color){ 255, 240, 150, 255 });
    }
    else if (p.type == PLATFORM_MOVING_H || p.type == PLATFORM_MOVING_V) {
        // Telecabina Tâmpa / Platformă mobilă cu luminițe
        DrawRectangleRounded(rec, 0.35f, 4, (Color){ 15, 80, 180, 255 }); // UniTBV Blue
        DrawRectangleRoundedLinesEx(rec, 0.35f, 4, 2.0f, (Color){ 255, 215, 0, 255 });
        DrawRectangleRounded({ rec.x + 4, rec.y, rec.width - 8, 6 }, 0.5f, 4, WHITE);
        // Telecabin hanger cable
        DrawLineEx({ rec.x + rec.width * 0.5f, rec.y }, { rec.x + rec.width * 0.5f, rec.y - 25 }, 2.0f, (Color){ 200, 215, 230, 180 });
        // Festive lights
        Color lights[] = { RED, GOLD, WHITE, (Color){ 100, 200, 255, 255 } };
        int lightIdx = 0;
        for (float lx = rec.x + 8; lx < rec.x + rec.width - 8; lx += 18) {
            Color lc = lights[(lightIdx + (int)(timer * 3.0f)) % 4];
            DrawCircle((int)lx, (int)(rec.y + rec.height + 3), 3.0f, lc);
            lightIdx++;
        }
    }
    else if (p.type == PLATFORM_SPRING) {
        // Trambulină
        DrawRectangleRounded(rec, 0.3f, 4, (Color){ 220, 30, 40, 255 });
        DrawRectangle((int)(rec.x + rec.width * 0.5f - 4), (int)rec.y, 8, (int)rec.height, (Color){ 255, 215, 0, 255 });
        float springTop = rec.y - 8.0f + sinf(timer * 6.0f) * 2.0f;
        DrawLineEx({ rec.x + 8, rec.y }, { rec.x + rec.width * 0.5f, springTop }, 3.0f, (Color){ 255, 215, 0, 255 });
        DrawLineEx({ rec.x + rec.width * 0.5f, springTop }, { rec.x + rec.width - 8, rec.y }, 3.0f, (Color){ 255, 215, 0, 255 });
    }
    else if (p.type == PLATFORM_SPIKES) {
        float spikeW = 20.0f;
        for (float sx = rec.x; sx < rec.x + rec.width; sx += spikeW) {
            Vector2 p1 = { sx, rec.y + rec.height };
            Vector2 p2 = { sx + spikeW, rec.y + rec.height };
            Vector2 p3 = { sx + spikeW * 0.5f, rec.y };
            DrawTriangle(p1, p2, p3, (Color){ 170, 230, 255, 255 });
            DrawLineEx(p1, p3, 1.5f, WHITE);
        }
    }
}

// Draw Level Exit / Destination Goal (Corpul V Colina / Bradul de pe Tampa / Rectoratul UniTBV)
inline void DrawLevelGoal(int levelId, Rectangle rec, float timer, bool unlocked) {
    if (levelId == 1) {
        // Nivelul 1: Clădirea Universității Transilvania - Corpul V (Colina)
        float x = rec.x;
        float y = rec.y;
        // University Facade (Stately university stone building)
        DrawRectangle((int)x, (int)(y + 15), 100, 95, (Color){ 110, 125, 145, 255 });
        // University Emblem Header / Roof
        DrawRectangle((int)(x - 5), (int)(y + 10), 110, 10, (Color){ 20, 60, 130, 255 }); // UniTBV Blue frieze
        DrawText("UNITBV - CORP V", (int)(x + 2), (int)(y + 12), 10, WHITE);
        // Roof with snow
        Vector2 r1 = { x - 10, y + 10 };
        Vector2 r2 = { x + 110, y + 10 };
        Vector2 r3 = { x + 50, y - 25 };
        DrawTriangle(r1, r2, r3, (Color){ 245, 248, 255, 255 });
        // Windows with warm light
        DrawRectangle((int)(x + 12), (int)(y + 30), 20, 24, (Color){ 255, 220, 80, 255 });
        DrawRectangle((int)(x + 68), (int)(y + 30), 20, 24, (Color){ 255, 220, 80, 255 });
        // Grand Entrance Door
        Color doorCol = unlocked ? (Color){ 30, 140, 60, 255 } : (Color){ 180, 50, 50, 255 };
        DrawRectangle((int)(x + 36), (int)(y + 55), 28, 55, doorCol);
        DrawCircle((int)(x + 50), (int)(y + 70), 7.0f, (Color){ 20, 90, 200, 255 }); // UniTBV Christmas wreath
        DrawCircle((int)(x + 50), (int)(y + 70), 2.5f, (Color){ 255, 215, 0, 255 });
    }
    else if (levelId == 2) {
        // Nivelul 2: Bradul de Crăciun de pe Tâmpa
        float cx = rec.x + rec.width * 0.5f;
        float base = rec.y + rec.height;

        DrawRectangle((int)(cx - 10), (int)(base - 25), 20, 25, (Color){ 110, 65, 30, 255 });

        Vector2 t1_1 = { cx - 55, base - 20 }, t1_2 = { cx + 55, base - 20 }, t1_3 = { cx, base - 70 };
        Vector2 t2_1 = { cx - 45, base - 60 }, t2_2 = { cx + 45, base - 60 }, t2_3 = { cx, base - 105 };
        Vector2 t3_1 = { cx - 35, base - 95 }, t3_2 = { cx + 35, base - 95 }, t3_3 = { cx, base - 140 };

        DrawTriangle(t1_1, t1_2, t1_3, (Color){ 25, 115, 50, 255 });
        DrawTriangle(t2_1, t2_2, t2_3, (Color){ 30, 135, 60, 255 });
        DrawTriangle(t3_1, t3_2, t3_3, (Color){ 35, 155, 70, 255 });

        DrawLineEx(t1_1, t1_3, 3.0f, WHITE);
        DrawLineEx(t1_2, t1_3, 3.0f, WHITE);
        DrawLineEx(t2_1, t2_3, 3.0f, WHITE);
        DrawLineEx(t2_2, t2_3, 3.0f, WHITE);

        // Baubles (UniTBV Blue, Gold, Red)
        Color baubleCols[] = { (Color){ 20, 100, 240, 255 }, GOLD, RED, WHITE, (Color){ 50, 200, 255, 255 } };
        for (int i = 0; i < 9; i++) {
            float bx = cx + sinf(i * 1.7f) * (20.0f + i * 2.5f);
            float by = base - 35 - i * 11.0f;
            Color bc = baubleCols[(i + (int)(timer * 2.5f)) % 5];
            DrawCircle((int)bx, (int)by, 4.0f, bc);
        }

        // Shining Star
        float starY = base - 145;
        DrawCircle((int)cx, (int)starY, 9.0f, (Color){ 255, 235, 60, 255 });
        DrawCircle((int)cx, (int)starY, 15.0f, (Color){ 255, 235, 60, (unsigned char)(100 + sinf(timer * 6.0f) * 60) });
    }
    else {
        // Nivelul 3: Rectoratul Universității Transilvania & Sania Magică
        float x = rec.x;
        float y = rec.y + 20;

        // Golden runners
        DrawLineEx({ x, y + 65 }, { x + 130, y + 65 }, 4.0f, (Color){ 255, 215, 0, 255 });
        DrawLineEx({ x + 130, y + 65 }, { x + 145, y + 45 }, 4.0f, (Color){ 255, 215, 0, 255 });

        // Royal Sleigh with UniTBV colors
        DrawRectangleRounded({ x + 15, y + 20, 100, 42 }, 0.4f, 6, (Color){ 10, 75, 180, 255 });
        DrawRectangleRoundedLinesEx({ x + 15, y + 20, 100, 42 }, 0.4f, 6, 2.5f, (Color){ 255, 215, 0, 255 });

        // UniTBV Flag on Sleigh
        DrawLineEx({ x + 105, y + 20 }, { x + 105, y - 25 }, 2.5f, (Color){ 230, 230, 230, 255 });
        DrawRectangle((int)(x + 107), (int)(y - 25), 32, 18, (Color){ 10, 80, 190, 255 });
        DrawText("UNITBV", (int)(x + 109), (int)(y - 21), 8, WHITE);

        // Huge sack of presents & diplomas
        DrawCircle((int)(x + 35), (int)(y + 12), 22.0f, (Color){ 175, 125, 70, 255 });
        DrawCircle((int)(x + 50), (int)(y + 8), 18.0f, (Color){ 195, 140, 80, 255 });
        DrawCircle((int)(x + 42), (int)(y - 5), 5.0f, (Color){ 255, 215, 0, 255 });

        float aura = sinf(timer * 5.0f) * 0.5f + 0.5f;
        DrawRectangleRoundedLinesEx({ x + 10, y + 15, 110, 52 }, 0.4f, 6, 2.0f, (Color){ 255, 230, 100, (unsigned char)(aura * 200) });
    }

    const char *statusTxt = unlocked ? "FINALIZAT! INTRA AICI!" : "BLOCAT! ADUNA MAI MULTE CADOURI!";
    Color txtCol = unlocked ? (Color){ 255, 240, 100, 255 } : (Color){ 255, 120, 120, 255 };
    int tw = MeasureText(statusTxt, 16);
    DrawText(statusTxt, (int)(rec.x + rec.width * 0.5f - tw * 0.5f), (int)(rec.y - 35), 16, txtCol);
}

// Draw Background Scenery with Brașov & Mount Tâmpa Landmarks!
inline void DrawParallaxBackground(const LevelInfo &info, const Camera2D &camera, float timer) {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    // Sky gradient
    DrawRectangleGradientV(0, 0, sw, sh, info.skyTop, info.skyBottom);

    // Glowing Moon
    Vector2 moonPos = { (float)sw - 180, 110 };
    DrawCircle((int)moonPos.x, (int)moonPos.y, 42.0f, (Color){ 255, 255, 230, 255 });
    DrawCircle((int)moonPos.x, (int)moonPos.y, 55.0f, (Color){ 255, 255, 230, 45 });
    DrawCircle((int)moonPos.x, (int)moonPos.y, 75.0f, (Color){ 255, 255, 230, 20 });

    // Parallax Layer 1: Distant Massif Postăvaru & Bucegi Mountains
    float camOffsetX = camera.target.x * 0.12f;
    for (int i = -2; i < 8; i++) {
        float mx = i * 460.0f - camOffsetX;
        Vector2 m1 = { mx, (float)sh };
        Vector2 m2 = { mx + 460, (float)sh };
        Vector2 m3 = { mx + 230, (float)sh - 330.0f };
        DrawTriangle(m1, m2, m3, (Color){ 35, 55, 95, 180 });

        // Snowy peak
        Vector2 sp1 = { mx + 165, (float)sh - 235.0f };
        Vector2 sp2 = { mx + 295, (float)sh - 235.0f };
        Vector2 sp3 = m3;
        DrawTriangle(sp1, sp2, sp3, (Color){ 220, 235, 255, 210 });
    }

    // Parallax Layer 2: Muntele TÂMPA with the famous illuminated "BRASOV" sign!
    float tampaOffsetX = camera.target.x * 0.22f;
    float tampaBaseX = 400.0f - tampaOffsetX;
    float tampaTopY = (float)sh - 360.0f;

    // Draw Mount Tâmpa Silhouette
    Vector2 tm1 = { tampaBaseX - 350, (float)sh };
    Vector2 tm2 = { tampaBaseX + 450, (float)sh };
    Vector2 tm3 = { tampaBaseX + 50, tampaTopY };
    DrawTriangle(tm1, tm2, tm3, (Color){ 20, 40, 75, 240 });

    // Illuminated "BRASOV" sign on Mount Tâmpa!
    float signX = tampaBaseX + 5;
    float signY = tampaTopY + 45.0f;
    DrawRectangle((int)(signX - 5), (int)(signY - 2), 95, 18, (Color){ 10, 25, 50, 220 });
    DrawRectangleLines((int)(signX - 5), (int)(signY - 2), 95, 18, (Color){ 255, 255, 255, 150 });
    DrawText("B R A S O V", (int)signX, (int)signY, 14, WHITE);
    // Subtle glow on sign
    DrawCircle((int)(signX + 42), (int)(signY + 7), 16.0f, (Color){ 255, 255, 255, 30 });

    // Parallax Layer 3: Brașov Old Town Silhouettes (Biserica Neagră & Turnul Sfatului)
    float camOffsetX2 = camera.target.x * 0.38f;
    for (int i = -1; i < 7; i++) {
        float cx = i * 400.0f - camOffsetX2 + 100;
        float cy = (float)sh - 130.0f;
        // Church spire / Biserica Neagră steeple
        DrawRectangle((int)cx, (int)cy, 50, 60, (Color){ 20, 35, 60, 230 });
        DrawTriangle({ cx - 5, cy }, { cx + 55, cy }, { cx + 25, cy - 70 }, (Color){ 15, 28, 50, 255 });
        // Clock / Rose window
        DrawCircle((int)(cx + 25), (int)(cy - 20), 5.0f, (Color){ 255, 220, 100, 180 });
    }

    // Parallax Layer 4: Pine Trees along Colina & Tâmpa
    float camOffsetX3 = camera.target.x * 0.50f;
    for (int i = -2; i < 16; i++) {
        float px = i * 160.0f - camOffsetX3;
        float py = (float)sh - 140.0f;
        Vector2 p1 = { px - 35, py };
        Vector2 p2 = { px + 35, py };
        Vector2 p3 = { px, py - 85.0f };
        DrawTriangle(p1, p2, p3, (Color){ 18, 45, 65, 230 });
    }
}

// Draw in-game HUD
inline void DrawHUD(const Player &player, const LevelInfo &info, Difficulty difficulty, float gameTimer, int highscore, float levelTimer) {
    int sw = GetScreenWidth();

    // Top UniTBV Blue HUD banner
    DrawRectangleRounded({ 15, 12, (float)(sw - 30), 54 }, 0.3f, 6, (Color){ 12, 35, 80, 235 });
    DrawRectangleRoundedLinesEx({ 15, 12, (float)(sw - 30), 54 }, 0.3f, 6, 2.0f, (Color){ 255, 215, 0, 220 });

    // 1. Lives / Hearts
    DrawText("VIETI:", 35, 30, 18, (Color){ 255, 215, 0, 255 });
    for (int i = 0; i < player.maxLives; i++) {
        float hx = 105.0f + i * 26.0f;
        float hy = 38.0f;
        if (i < player.lives) {
            DrawCircle((int)(hx - 4), (int)(hy - 3), 6.0f, (Color){ 230, 35, 45, 255 });
            DrawCircle((int)(hx + 4), (int)(hy - 3), 6.0f, (Color){ 230, 35, 45, 255 });
            Vector2 p1 = { hx - 9, hy };
            Vector2 p2 = { hx + 9, hy };
            Vector2 p3 = { hx, hy + 9 };
            DrawTriangle(p1, p2, p3, (Color){ 230, 35, 45, 255 });
            DrawCircle((int)(hx - 4), (int)(hy - 4), 2.0f, (Color){ 255, 180, 180, 255 });
        } else {
            DrawCircle((int)(hx - 4), (int)(hy - 3), 5.0f, (Color){ 80, 90, 110, 255 });
            DrawCircle((int)(hx + 4), (int)(hy - 3), 5.0f, (Color){ 80, 90, 110, 255 });
            Vector2 p1 = { hx - 8, hy };
            Vector2 p2 = { hx + 8, hy };
            Vector2 p3 = { hx, hy + 8 };
            DrawTriangle(p1, p2, p3, (Color){ 80, 90, 110, 255 });
        }
    }

    // 2. Cadouri / Credite UniTBV
    int reqGifts = (int)ceilf(player.totalGiftsInLevel * info.requiredGiftRatio);
    bool quotaMet = player.giftsCollected >= reqGifts;

    float gx = 250.0f;
    // Mini gift icon
    DrawRectangle((int)gx, 28, 18, 18, (Color){ 20, 100, 220, 255 });
    DrawRectangle((int)(gx + 7), 28, 4, 18, WHITE);
    DrawRectangle((int)gx, 35, 18, 4, WHITE);

    std::string giftStr = "CADOURI: " + std::to_string(player.giftsCollected) + " / " + std::to_string(player.totalGiftsInLevel);
    if (quotaMet) giftStr += " (GATA!)";
    else giftStr += " (" + std::to_string(reqGifts) + ")";

    Color giftCol = quotaMet ? (Color){ 100, 255, 140, 255 } : WHITE;
    DrawText(giftStr.c_str(), (int)(gx + 24), 30, 16, giftCol);

    // 3. Scor
    std::string scoreStr = "SCOR: " + std::to_string(player.score);
    DrawText(scoreStr.c_str(), 570, 30, 17, (Color){ 255, 230, 100, 255 });

    // 4. Timer Live
    int mins = (int)levelTimer / 60;
    int secs = (int)levelTimer % 60;
    char timerStr[32];
    snprintf(timerStr, sizeof(timerStr), "TIMP: %02d:%02d", mins, secs);
    DrawText(timerStr, 710, 30, 17, (Color){ 100, 255, 220, 255 });

    // 5. Difficulty Tag Badge
    const char *diffNames[] = { "BOBOC", "INTEGRALIST", "LICENTA PRO" };
    Color diffCols[] = { (Color){ 80, 220, 100, 255 }, (Color){ 255, 190, 40, 255 }, (Color){ 255, 70, 70, 255 } };
    DrawRectangleRounded({ 850, 22, 130, 32 }, 0.4f, 4, (Color){ 20, 30, 60, 255 });
    DrawRectangleRoundedLinesEx({ 850, 22, 130, 32 }, 0.4f, 4, 1.5f, diffCols[difficulty]);
    int dnw = MeasureText(diffNames[difficulty], 13);
    DrawText(diffNames[difficulty], (int)(850 + 65 - dnw * 0.5f), 31, 13, diffCols[difficulty]);

    // 6. UniTBV Stamp
    DrawText("UNITBV", 1005, 30, 17, (Color){ 160, 210, 255, 255 });

    // 7. Audio controls
    DrawText("[M] Sunet  [P] Pauza", 1105, 31, 14, (Color){ 200, 220, 245, 200 });

    // Speed Boost Bar (Cafea de la Colină)
    if (player.speedBoostTimer > 0.0f) {
        float boostPct = player.speedBoostTimer / 5.0f;
        DrawRectangleRounded({ 35, 72, 230, 22 }, 0.3f, 4, (Color){ 15, 30, 60, 220 });
        DrawRectangleRounded({ 38, 75, 224 * boostPct, 16 }, 0.3f, 4, (Color){ 255, 120, 40, 255 });
        DrawText("ENERGIE CAFEA COLINA!", 50, 76, 13, WHITE);
    }
}

// Draw Start Menu - UniTBV Brașov Christmas Edition
inline void DrawStartMenu(Difficulty &selectedDiff, int highscore, float timer, bool showInstructions, bool showCredits, const std::vector<Snowflake> &snowflakes) {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    // Deep Winter Night Gradient (UniTBV Navy Blue into Midnight)
    DrawRectangleGradientV(0, 0, sw, sh, (Color){ 8, 22, 55, 255 }, (Color){ 18, 48, 90, 255 });

    // Mount Tâmpa in Background with illuminated "BRASOV"
    Vector2 tm1 = { (float)sw * 0.5f - 400, (float)sh };
    Vector2 tm2 = { (float)sw * 0.5f + 450, (float)sh };
    Vector2 tm3 = { (float)sw * 0.5f + 20, (float)sh - 340 };
    DrawTriangle(tm1, tm2, tm3, (Color){ 15, 35, 70, 255 });
    // "BRASOV" sign on Mount Tâmpa in Menu!
    DrawRectangle((int)(sw * 0.5f - 30), (int)(sh - 310), 100, 20, (Color){ 8, 20, 45, 230 });
    DrawRectangleLines((int)(sw * 0.5f - 30), (int)(sh - 310), 100, 20, (Color){ 255, 255, 255, 180 });
    DrawText("B R A S O V", (int)(sw * 0.5f - 26), (int)(sh - 308), 15, WHITE);

    // Snowy hills at bottom
    DrawCircle(200, sh + 80, 380, (Color){ 235, 245, 255, 255 });
    DrawCircle(sw - 200, sh + 120, 450, (Color){ 225, 240, 255, 255 });

    // Santa Student on left
    Player menuSanta = { 0 };
    menuSanta.pos = { 130, (float)(sh - 180) };
    menuSanta.size = { 32, 46 };
    menuSanta.facing = 1;
    menuSanta.isGrounded = true;
    menuSanta.walkAnim = sinf(timer * 2.0f);
    DrawSanta(menuSanta, timer);

    // Snowman on right with UniTBV Scarf
    Enemy menuSnowman = { 0 };
    menuSnowman.pos = { (float)(sw - 180), (float)(sh - 180) };
    menuSnowman.size = { 36, 46 };
    menuSnowman.facing = -1;
    DrawSnowman(menuSnowman, timer);

    // Atmospheric Snowflakes
    for (const auto &s : snowflakes) {
        DrawCircle((int)s.pos.x, (int)s.pos.y, s.size, (Color){ 255, 255, 255, (unsigned char)(s.alpha * 255) });
    }

    // Festive Title Box
    float titleY = 65.0f;
    DrawCozyRect({ (float)(sw * 0.5f - 460), titleY - 12, 920, 120 }, (Color){ 10, 30, 70, 240 }, (Color){ 255, 215, 0, 255 }, 0.25f, 3.5f);

    // Christmas Lights Garland
    Color garlandCols[] = { (Color){ 20, 100, 240, 255 }, RED, GOLD, WHITE, (Color){ 50, 220, 120, 255 } };
    for (int i = 0; i < 20; i++) {
        float gx = (sw * 0.5f - 440) + i * 46.0f;
        float gy = titleY - 12 + sinf(i * 0.8f + timer * 2.0f) * 4.0f;
        Color lc = garlandCols[(i + (int)(timer * 3.0f)) % 5];
        DrawCircle((int)gx, (int)gy, 4.0f, lc);
    }

    const char *titleText = "CRACIUN LA UNITBV: MISIUNEA DIN BRASOV";
    int tw = MeasureText(titleText, 36);
    DrawText(titleText, (int)(sw * 0.5f - tw * 0.5f + 2), (int)(titleY + 14), 36, (Color){ 180, 20, 30, 255 });
    DrawText(titleText, (int)(sw * 0.5f - tw * 0.5f), (int)(titleY + 12), 36, (Color){ 255, 245, 220, 255 });

    const char *subTitle = "Universitatea Transilvania din Brasov * Editie Speciala de Sarbatori";
    int stw = MeasureText(subTitle, 19);
    DrawText(subTitle, (int)(sw * 0.5f - stw * 0.5f), (int)(titleY + 62), 19, (Color){ 255, 215, 0, 255 });

    const char *subTitle2 = "Colina Universitatii - Muntele Tampa - Rectoratul UniTBV";
    int stw2 = MeasureText(subTitle2, 16);
    DrawText(subTitle2, (int)(sw * 0.5f - stw2 * 0.5f), (int)(titleY + 86), 16, (Color){ 180, 225, 255, 240 });

    // High Score Badge
    std::string hsStr = "RECORD RECORD: " + std::to_string(highscore) + " CREDITE / PUNCTE";
    int hsw = MeasureText(hsStr.c_str(), 17);
    DrawCozyRect({ (float)(sw * 0.5f - hsw * 0.5f - 18), 195, (float)(hsw + 36), 32 }, (Color){ 15, 40, 85, 230 }, (Color){ 255, 215, 0, 190 }, 0.4f, 1.5f);
    DrawText(hsStr.c_str(), (int)(sw * 0.5f - hsw * 0.5f), 202, 17, (Color){ 255, 235, 120, 255 });

    // Difficulty Selection Label
    const char *diffLabel = "Selecteaza Nivelul Studentiei (Dificultatea):";
    int dlw = MeasureText(diffLabel, 21);
    DrawText(diffLabel, (int)(sw * 0.5f - dlw * 0.5f), 242, 21, WHITE);

    // 3 Difficulty Cards (Boboc / Integralist / Licență)
    struct DiffCard {
        Difficulty diff;
        const char *name;
        const char *hearts;
        const char *desc1;
        const char *desc2;
        const char *scoreBonus;
        Color accent;
    };

    DiffCard cards[] = {
        { DIFF_EASY, "BOBOC (USOR)", "5 Inimi (Student An 1)", "Inamici lenti", "50% Cadouri minime", "Scor x1.0 (Lejer)", (Color){ 70, 210, 110, 255 } },
        { DIFF_MEDIUM, "INTEGRALIST (MEDIU)", "3 Inimi (Student An 2)", "Viteza normala", "75% Cadouri minime", "Scor x1.5 (Normal)", (Color){ 255, 195, 45, 255 } },
        { DIFF_HARD, "LICENTA (GREU)", "1 Inima! (An Terminal)", "Inamici rapizi", "100% Cadouri obligatorii", "Scor x2.5 (Sesiune grea!)", (Color){ 255, 60, 75, 255 } }
    };

    float cardWidth = 250.0f;
    float cardHeight = 160.0f;
    float startCardX = sw * 0.5f - (3 * cardWidth + 2 * 25.0f) * 0.5f;
    float cardY = 275.0f;

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 3; i++) {
        float cx = startCardX + i * (cardWidth + 25.0f);
        Rectangle cardRec = { cx, cardY, cardWidth, cardHeight };
        bool isHover = CheckCollisionPointRec(mouse, cardRec);
        bool isSelected = (selectedDiff == cards[i].diff);

        if (isHover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedDiff = cards[i].diff;
        }

        Color bgCol = isSelected ? (Color){ 20, 50, 105, 255 } : (isHover ? (Color){ 18, 40, 85, 240 } : (Color){ 12, 30, 65, 230 });
        Color borderCol = isSelected ? cards[i].accent : (isHover ? WHITE : (Color){ 80, 115, 170, 180 });
        float thick = isSelected ? 3.5f : 1.5f;

        DrawCozyRect(cardRec, bgCol, borderCol, 0.2f, thick);

        // Header Pill
        DrawRectangleRounded({ cx + 12, cardY + 12, cardWidth - 24, 32 }, 0.4f, 4, cards[i].accent);
        int nw = MeasureText(cards[i].name, 17);
        DrawText(cards[i].name, (int)(cx + cardWidth * 0.5f - nw * 0.5f), (int)(cardY + 18), 17, (Color){ 10, 20, 35, 255 });

        DrawText(cards[i].hearts, (int)(cx + 16), (int)(cardY + 54), 15, (Color){ 255, 220, 220, 255 });
        DrawText(cards[i].desc1, (int)(cx + 16), (int)(cardY + 76), 14, (Color){ 210, 230, 255, 255 });
        DrawText(cards[i].desc2, (int)(cx + 16), (int)(cardY + 98), 14, (Color){ 210, 230, 255, 255 });
        DrawText(cards[i].scoreBonus, (int)(cx + 16), (int)(cardY + 122), 15, cards[i].accent);

        if (isSelected) {
            DrawCircle((int)(cx + cardWidth - 18), (int)(cardY + 28), 7.0f, WHITE);
            DrawText("V", (int)(cx + cardWidth - 21), (int)(cardY + 22), 12, (Color){ 20, 20, 20, 255 });
        }
    }

    // Big Play Button
    Rectangle playBtnRec = { (float)(sw * 0.5f - 170), 458, 340, 62 };
    bool isPlayHover = CheckCollisionPointRec(mouse, playBtnRec);
    float pulse = sinf(timer * 6.0f) * 2.0f;
    Rectangle animPlayRec = { playBtnRec.x - (isPlayHover ? pulse : 0), playBtnRec.y - (isPlayHover ? pulse : 0),
                              playBtnRec.width + (isPlayHover ? pulse * 2 : 0), playBtnRec.height + (isPlayHover ? pulse * 2 : 0) };

    Color playBg = isPlayHover ? (Color){ 235, 45, 55, 255 } : (Color){ 200, 30, 40, 255 };
    DrawCozyRect(animPlayRec, playBg, (Color){ 255, 215, 0, 255 }, 0.3f, 3.0f);

    const char *playText = "INCEPE AVENTURA UNITBV!";
    int ptw = MeasureText(playText, 22);
    DrawText(playText, (int)(sw * 0.5f - ptw * 0.5f), (int)(playBtnRec.y + 19), 22, WHITE);

    // Left Button: Instructions (Ghidul Studentului)
    Rectangle instBtnRec = { (float)(sw * 0.5f - 240), 532, 225, 40 };
    bool isInstHover = CheckCollisionPointRec(mouse, instBtnRec);
    Color instBg = isInstHover ? (Color){ 30, 75, 140, 255 } : (Color){ 18, 50, 100, 230 };
    DrawCozyRect(instBtnRec, instBg, (Color){ 160, 210, 255, 200 }, 0.3f, 2.0f);

    const char *instText = "Ghid Student (Taste)";
    int itw = MeasureText(instText, 16);
    DrawText(instText, (int)(instBtnRec.x + instBtnRec.width * 0.5f - itw * 0.5f), (int)(instBtnRec.y + 12), 16, (Color){ 230, 245, 255, 255 });

    // Right Button: Credits (Credite & Autori)
    Rectangle credBtnRec = { (float)(sw * 0.5f + 15), 532, 225, 40 };
    bool isCredHover = CheckCollisionPointRec(mouse, credBtnRec);
    Color credBg = isCredHover ? (Color){ 180, 140, 30, 255 } : (Color){ 130, 95, 20, 230 };
    DrawCozyRect(credBtnRec, credBg, (Color){ 255, 215, 0, 220 }, 0.3f, 2.0f);

    const char *credText = "Credite & Autori";
    int ctw = MeasureText(credText, 16);
    DrawText(credText, (int)(credBtnRec.x + credBtnRec.width * 0.5f - ctw * 0.5f), (int)(credBtnRec.y + 12), 16, (Color){ 255, 245, 210, 255 });

    // Quick tips (Controls)
    const char *quickTips = "[A]/[D] Miscare   |   [W]/[Spatiu] Saritura   |   [P] Pauza   |   [M] Sunet";
    int qtw = MeasureText(quickTips, 15);
    DrawText(quickTips, (int)(sw * 0.5f - qtw * 0.5f), sh - 46, 15, (Color){ 180, 215, 255, 220 });

    // Elegant Authors Credit Banner in Main Menu
    const char *authorsBanner = "Luca Trandafir si Andrei Moldovan - Facultatea de Matematica si Informatica (UniTBV)";
    int abw = MeasureText(authorsBanner, 15);
    DrawText(authorsBanner, (int)(sw * 0.5f - abw * 0.5f), sh - 24, 15, (Color){ 255, 220, 100, 255 });

    // Instructions Modal
    if (showInstructions) {
        DrawRectangle(0, 0, sw, sh, (Color){ 5, 15, 35, 235 });

        Rectangle modalRec = { (float)(sw * 0.5f - 360), (float)(sh * 0.5f - 240), 720, 480 };
        DrawCozyRect(modalRec, (Color){ 15, 35, 75, 255 }, (Color){ 255, 215, 0, 255 }, 0.2f, 3.0f);

        const char *mTitle = "GHIDUL STUDENTULUI LA UNITBV - EDITIE DE CRACIUN";
        int mtw = MeasureText(mTitle, 22);
        DrawText(mTitle, (int)(sw * 0.5f - mtw * 0.5f), (int)(modalRec.y + 25), 22, (Color){ 255, 215, 0, 255 });

        int iy = (int)(modalRec.y + 70);
        DrawText("- [A] / [D] sau Sageti: Alearga pe Colina si pe strazile Brasovului", (int)(modalRec.x + 35), iy, 16, WHITE); iy += 30;
        DrawText("- [W] / [Spatiu]: Sari (tine apasat pentru salturi mai inalte!)", (int)(modalRec.x + 35), iy, 16, WHITE); iy += 30;
        DrawText("- Calca pe capul Oamenilor de Zapada si Spiridusilor Restantieri pentru a-i invinge!", (int)(modalRec.x + 35), iy, 16, (Color){ 140, 255, 160, 255 }); iy += 30;
        DrawText("- Atentie la ghetusul legendar de pe treptele Colinei Universitatii - e alunecos!", (int)(modalRec.x + 35), iy, 16, (Color){ 150, 230, 255, 255 }); iy += 30;
        DrawText("- Bea 'Cafeaua fierbinte de la Colina' pentru a primi 5 secunde de viteza sporita!", (int)(modalRec.x + 35), iy, 16, (Color){ 255, 180, 120, 255 }); iy += 30;
        DrawText("- Gaseste 'Carnetul de Student cu nota 10' pentru a primi o inima (viata) in plus!", (int)(modalRec.x + 35), iy, 16, (Color){ 255, 220, 100, 255 }); iy += 30;
        DrawText("- Fereste-te de turturii care cad si de cutiile cadou fragile!", (int)(modalRec.x + 35), iy, 16, (Color){ 255, 150, 150, 255 }); iy += 30;
        DrawText("- Strange numarul minim de cadouri pentru a deschide Corpul V, Tampa si Rectoratul!", (int)(modalRec.x + 35), iy, 16, (Color){ 180, 235, 255, 255 }); iy += 40;

        Rectangle closeRec = { (float)(sw * 0.5f - 90), (float)(modalRec.y + modalRec.height - 65), 180, 45 };
        bool isCloseHover = CheckCollisionPointRec(mouse, closeRec);
        Color closeBg = isCloseHover ? (Color){ 220, 40, 50, 255 } : (Color){ 180, 30, 40, 255 };
        DrawCozyRect(closeRec, closeBg, (Color){ 255, 215, 0, 255 }, 0.3f, 2.0f);
        const char *cText = "AM INTELES";
        int ctw = MeasureText(cText, 18);
        DrawText(cText, (int)(sw * 0.5f - ctw * 0.5f), (int)(closeRec.y + 14), 18, WHITE);
    }

    // Credits Modal
    if (showCredits) {
        DrawRectangle(0, 0, sw, sh, (Color){ 5, 15, 35, 235 });

        Rectangle modalRec = { (float)(sw * 0.5f - 350), (float)(sh * 0.5f - 200), 700, 400 };
        DrawCozyRect(modalRec, (Color){ 12, 32, 70, 255 }, (Color){ 255, 215, 0, 255 }, 0.2f, 3.5f);

        const char *cTitle = "CREDITE JOC - UNITBV";
        int cmtw = MeasureText(cTitle, 24);
        DrawText(cTitle, (int)(sw * 0.5f - cmtw * 0.5f), (int)(modalRec.y + 25), 24, (Color){ 255, 215, 0, 255 });

        Rectangle innerCard = { (float)(modalRec.x + 30), (float)(modalRec.y + 65), (float)(modalRec.width - 60), 230 };
        DrawCozyRect(innerCard, (Color){ 8, 20, 48, 240 }, (Color){ 50, 130, 230, 200 }, 0.2f, 1.5f);

        const char *presentsText = "Joc Creat & Dezvoltat de:";
        int ptw = MeasureText(presentsText, 18);
        DrawText(presentsText, (int)(sw * 0.5f - ptw * 0.5f), (int)(innerCard.y + 20), 18, (Color){ 180, 220, 255, 255 });

        // Authors Highlight
        const char *authors = "Luca Trandafir si Andrei Moldovan";
        int aw = MeasureText(authors, 26);
        DrawText(authors, (int)(sw * 0.5f - aw * 0.5f), (int)(innerCard.y + 60), 26, (Color){ 255, 220, 80, 255 });

        // Faculty
        const char *fac = "Facultatea de Matematica si Informatica";
        int fw = MeasureText(fac, 20);
        DrawText(fac, (int)(sw * 0.5f - fw * 0.5f), (int)(innerCard.y + 105), 20, WHITE);

        // University
        const char *uni = "Universitatea Transilvania din Brasov";
        int uw = MeasureText(uni, 18);
        DrawText(uni, (int)(sw * 0.5f - uw * 0.5f), (int)(innerCard.y + 140), 18, (Color){ 100, 200, 255, 255 });

        const char *edition = "Editie Speciala de Craciun * Realizat in C++ cu Raylib";
        int ew = MeasureText(edition, 15);
        DrawText(edition, (int)(sw * 0.5f - ew * 0.5f), (int)(innerCard.y + 185), 15, (Color){ 255, 215, 0, 220 });

        // Close Button
        Rectangle closeRec = { (float)(sw * 0.5f - 90), (float)(modalRec.y + modalRec.height - 60), 180, 42 };
        bool isCloseHover = CheckCollisionPointRec(mouse, closeRec);
        Color closeBg = isCloseHover ? (Color){ 220, 40, 50, 255 } : (Color){ 180, 30, 40, 255 };
        DrawCozyRect(closeRec, closeBg, (Color){ 255, 215, 0, 255 }, 0.3f, 2.0f);
        const char *cText = "INAPOI";
        int cbt = MeasureText(cText, 18);
        DrawText(cText, (int)(sw * 0.5f - cbt * 0.5f), (int)(closeRec.y + 12), 18, WHITE);
    }
}

// Draw Level Complete Screen
inline void DrawLevelClearScreen(int levelId, int score, int gifts, int totalGifts, float timer, float levelTimer) {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){ 8, 20, 45, 220 });

    Rectangle boxRec = { (float)(sw * 0.5f - 300), (float)(sh * 0.5f - 190), 600, 380 };
    DrawCozyRect(boxRec, (Color){ 15, 35, 80, 255 }, (Color){ 255, 215, 0, 255 }, 0.25f, 3.5f);

    const char *lvlNames[] = { "", "COLINA A FOST SALVATA!", "VARFUL TAMPA A FOST CUCERIT!", "RECTORATUL UNITBV A FOST ATINS!" };
    int tw = MeasureText(lvlNames[levelId], 24);
    DrawText(lvlNames[levelId], (int)(sw * 0.5f - tw * 0.5f), (int)(boxRec.y + 25), 24, (Color){ 255, 215, 0, 255 });

    int stars = 1;
    if (gifts >= totalGifts * 0.8f) stars = 2;
    if (gifts == totalGifts) stars = 3;

    for (int i = 0; i < 3; i++) {
        float sx = sw * 0.5f + (i - 1) * 60.0f;
        float sy = boxRec.y + 95.0f;
        Color starCol = (i < stars) ? (Color){ 255, 215, 0, 255 } : (Color){ 80, 95, 125, 255 };
        DrawCircle((int)sx, (int)sy, 18.0f, starCol);
        DrawCircle((int)sx, (int)sy, 24.0f, (Color){ starCol.r, starCol.g, starCol.b, 60 });
        DrawText("★", (int)(sx - 9), (int)(sy - 13), 26, (Color){ 20, 25, 35, 255 });
    }

    std::string giftStr = "Cadouri UniTBV colectate: " + std::to_string(gifts) + " din " + std::to_string(totalGifts);
    int gw = MeasureText(giftStr.c_str(), 18);
    DrawText(giftStr.c_str(), (int)(sw * 0.5f - gw * 0.5f), (int)(boxRec.y + 145), 18, WHITE);

    std::string scoreStr = "Credite / Scor: " + std::to_string(score) + " puncte";
    int sww = MeasureText(scoreStr.c_str(), 20);
    DrawText(scoreStr.c_str(), (int)(sw * 0.5f - sww * 0.5f), (int)(boxRec.y + 175), 20, (Color){ 255, 230, 120, 255 });

    // Live level timer display
    int lmins = (int)levelTimer / 60;
    int lsecs = (int)levelTimer % 60;
    char ltimeStr[48];
    snprintf(ltimeStr, sizeof(ltimeStr), "Timp Nivel: %02d:%02d", lmins, lsecs);
    int ltw = MeasureText(ltimeStr, 18);
    DrawText(ltimeStr, (int)(sw * 0.5f - ltw * 0.5f), (int)(boxRec.y + 205), 18, (Color){ 100, 255, 220, 255 });

    Rectangle btnRec = { (float)(sw * 0.5f - 150), (float)(boxRec.y + 280), 300, 55 };
    Vector2 mouse = GetMousePosition();
    bool isHover = CheckCollisionPointRec(mouse, btnRec);
    Color btnCol = isHover ? (Color){ 230, 45, 55, 255 } : (Color){ 195, 30, 40, 255 };
    DrawCozyRect(btnRec, btnCol, (Color){ 255, 215, 0, 255 }, 0.3f, 2.5f);

    const char *btnTxt = (levelId < 3) ? "SPRE URMATORUL NIVEL ->" : "VEZI VICTORIA UNITBV!";
    int btw = MeasureText(btnTxt, 18);
    DrawText(btnTxt, (int)(sw * 0.5f - btw * 0.5f), (int)(btnRec.y + 18), 18, WHITE);
}

// Draw Grand Victory Screen - UniTBV Saved!
inline void DrawVictoryScreen(int finalScore, Difficulty diff, float timer, float totalTimer) {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){ 6, 18, 42, 240 });

    Rectangle boxRec = { (float)(sw * 0.5f - 350), (float)(sh * 0.5f - 240), 700, 480 };
    DrawCozyRect(boxRec, (Color){ 15, 38, 85, 255 }, (Color){ 255, 215, 0, 255 }, 0.25f, 4.0f);

    const char *title = "FELICITARI! AI SALVAT CRACIUNUL LA UNITBV!";
    int tw = MeasureText(title, 24);
    DrawText(title, (int)(sw * 0.5f - tw * 0.5f), (int)(boxRec.y + 30), 24, (Color){ 255, 215, 0, 255 });

    const char *msg1 = "Mos Craciun a ajuns la Rectorat cu toate cadourile si notele de 10!";
    int m1w = MeasureText(msg1, 18);
    DrawText(msg1, (int)(sw * 0.5f - m1w * 0.5f), (int)(boxRec.y + 75), 18, WHITE);

    const char *msg2 = "Toti studentii Universitatii Transilvania din Brasov au promovat sesiunea!";
    int m2w = MeasureText(msg2, 17);
    DrawText(msg2, (int)(sw * 0.5f - m2w * 0.5f), (int)(boxRec.y + 102), 17, (Color){ 200, 235, 255, 255 });

    const char *diffNames[] = { "STATUT: BOBOC EROU", "STATUT: INTEGRALIST DE ELITA", "STATUT: SEF DE PROMOTIE (LEGENDAR!)" };
    int dw = MeasureText(diffNames[diff], 20);
    DrawText(diffNames[diff], (int)(sw * 0.5f - dw * 0.5f), (int)(boxRec.y + 145), 20, (Color){ 100, 255, 140, 255 });

    std::string scoreStr = "SCOR FINAL: " + std::to_string(finalScore) + " CREDITE";
    int sww = MeasureText(scoreStr.c_str(), 24);
    DrawText(scoreStr.c_str(), (int)(sw * 0.5f - sww * 0.5f), (int)(boxRec.y + 190), 24, (Color){ 255, 235, 120, 255 });

    // Total Time
    int tmins = (int)totalTimer / 60;
    int tsecs = (int)totalTimer % 60;
    char ttimeStr[48];
    snprintf(ttimeStr, sizeof(ttimeStr), "TIMP TOTAL DE JOC: %02d:%02d", tmins, tsecs);
    int ttw = MeasureText(ttimeStr, 20);
    DrawText(ttimeStr, (int)(sw * 0.5f - ttw * 0.5f), (int)(boxRec.y + 225), 20, (Color){ 100, 255, 220, 255 });

    // Authors Credit
    const char *credVic1 = "Joc creat cu mandrie de:";
    DrawText(credVic1, (int)(sw * 0.5f - MeasureText(credVic1, 14) * 0.5f), (int)(boxRec.y + 265), 14, (Color){ 180, 220, 255, 255 });
    const char *credVic2 = "Luca Trandafir si Andrei Moldovan - Facultatea de Matematica si Informatica";
    DrawText(credVic2, (int)(sw * 0.5f - MeasureText(credVic2, 16) * 0.5f), (int)(boxRec.y + 288), 16, (Color){ 255, 220, 80, 255 });

    // Festive Confetti
    for (int i = 0; i < 25; i++) {
        float cx = boxRec.x + 20 + fmodf(i * 57.0f + timer * 80.0f, boxRec.width - 40);
        float cy = boxRec.y + 30 + fmodf(i * 33.0f + timer * 45.0f, boxRec.height - 120);
        Color cCols[] = { (Color){ 20, 100, 240, 255 }, GOLD, RED, WHITE, (Color){ 50, 220, 120, 255 } };
        DrawCircle((int)cx, (int)cy, 3.5f, cCols[i % 5]);
    }

    Rectangle btnRec = { (float)(sw * 0.5f - 140), (float)(boxRec.y + 360), 280, 55 };
    Vector2 mouse = GetMousePosition();
    bool isHover = CheckCollisionPointRec(mouse, btnRec);
    Color btnCol = isHover ? (Color){ 230, 45, 55, 255 } : (Color){ 195, 30, 40, 255 };
    DrawCozyRect(btnRec, btnCol, (Color){ 255, 215, 0, 255 }, 0.3f, 3.0f);

    const char *btnTxt = "JOACA DIN NOU";
    int btw = MeasureText(btnTxt, 22);
    DrawText(btnTxt, (int)(sw * 0.5f - btw * 0.5f), (int)(btnRec.y + 17), 22, WHITE);
}

// Draw Game Over Screen
inline void DrawGameOverScreen(int score, float timer, float levelTimer) {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){ 15, 10, 20, 225 });

    Rectangle boxRec = { (float)(sw * 0.5f - 270), (float)(sh * 0.5f - 170), 540, 340 };
    DrawCozyRect(boxRec, (Color){ 35, 20, 30, 255 }, (Color){ 220, 50, 50, 255 }, 0.25f, 3.0f);

    const char *title = "AI PICAT SESIUNEA!";
    int tw = MeasureText(title, 28);
    DrawText(title, (int)(sw * 0.5f - tw * 0.5f), (int)(boxRec.y + 30), 28, (Color){ 255, 80, 80, 255 });

    const char *sub = "Nu te da batut! Exista restante si Mos Craciun crede in tine!";
    int sww = MeasureText(sub, 16);
    DrawText(sub, (int)(sw * 0.5f - sww * 0.5f), (int)(boxRec.y + 75), 16, (Color){ 235, 215, 215, 255 });

    std::string sStr = "Credite obtinute: " + std::to_string(score) + " puncte";
    int stw = MeasureText(sStr.c_str(), 19);
    DrawText(sStr.c_str(), (int)(sw * 0.5f - stw * 0.5f), (int)(boxRec.y + 115), 19, (Color){ 255, 220, 120, 255 });

    int gmins = (int)levelTimer / 60;
    int gsecs = (int)levelTimer % 60;
    char gtimeStr[48];
    snprintf(gtimeStr, sizeof(gtimeStr), "Timp supravietuit: %02d:%02d", gmins, gsecs);
    int gtw = MeasureText(gtimeStr, 17);
    DrawText(gtimeStr, (int)(sw * 0.5f - gtw * 0.5f), (int)(boxRec.y + 145), 17, (Color){ 255, 200, 140, 255 });

    Rectangle retryRec = { (float)(sw * 0.5f - 110), (float)(boxRec.y + 190), 220, 48 };
    Vector2 mouse = GetMousePosition();
    bool isHover = CheckCollisionPointRec(mouse, retryRec);
    Color rCol = isHover ? (Color){ 220, 45, 55, 255 } : (Color){ 180, 30, 40, 255 };
    DrawCozyRect(retryRec, rCol, (Color){ 255, 215, 0, 255 }, 0.3f, 2.0f);

    const char *rText = "REINCEARCA";
    int rtw = MeasureText(rText, 20);
    DrawText(rText, (int)(sw * 0.5f - rtw * 0.5f), (int)(retryRec.y + 14), 20, WHITE);

    Rectangle menuRec = { (float)(sw * 0.5f - 110), (float)(boxRec.y + 252), 220, 40 };
    bool isMenuHover = CheckCollisionPointRec(mouse, menuRec);
    Color mCol = isMenuHover ? (Color){ 60, 75, 105, 255 } : (Color){ 40, 55, 80, 255 };
    DrawCozyRect(menuRec, mCol, (Color){ 180, 205, 235, 200 }, 0.3f, 1.5f);

    const char *mText = "MENIU PRINCIPAL";
    int mtw = MeasureText(mText, 16);
    DrawText(mText, (int)(sw * 0.5f - mtw * 0.5f), (int)(menuRec.y + 12), 16, WHITE);
}

// Draw Pause Overlay
inline void DrawPauseOverlay() {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){ 8, 20, 40, 195 });

    Rectangle boxRec = { (float)(sw * 0.5f - 190), (float)(sh * 0.5f - 140), 380, 280 };
    DrawCozyRect(boxRec, (Color){ 15, 35, 75, 255 }, (Color){ 255, 215, 0, 255 }, 0.25f, 3.0f);

    const char *title = "PAUZA DE CURSURI";
    int tw = MeasureText(title, 24);
    DrawText(title, (int)(sw * 0.5f - tw * 0.5f), (int)(boxRec.y + 30), 24, (Color){ 255, 215, 0, 255 });

    Vector2 mouse = GetMousePosition();

    Rectangle resRec = { (float)(sw * 0.5f - 120), (float)(boxRec.y + 85), 240, 45 };
    bool h1 = CheckCollisionPointRec(mouse, resRec);
    DrawCozyRect(resRec, h1 ? (Color){ 45, 175, 85, 255 } : (Color){ 30, 135, 65, 255 }, WHITE, 0.3f, 1.5f);
    DrawText("CONTINUA", (int)(sw * 0.5f - MeasureText("CONTINUA", 18) * 0.5f), (int)(resRec.y + 14), 18, WHITE);

    Rectangle rstRec = { (float)(sw * 0.5f - 120), (float)(boxRec.y + 145), 240, 45 };
    bool h2 = CheckCollisionPointRec(mouse, rstRec);
    DrawCozyRect(rstRec, h2 ? (Color){ 220, 60, 70, 255 } : (Color){ 180, 40, 50, 255 }, WHITE, 0.3f, 1.5f);
    DrawText("RESTART NIVEL", (int)(sw * 0.5f - MeasureText("RESTART NIVEL", 18) * 0.5f), (int)(rstRec.y + 14), 18, WHITE);

    Rectangle menRec = { (float)(sw * 0.5f - 120), (float)(boxRec.y + 205), 240, 45 };
    bool h3 = CheckCollisionPointRec(mouse, menRec);
    DrawCozyRect(menRec, h3 ? (Color){ 50, 75, 115, 255 } : (Color){ 35, 55, 90, 255 }, WHITE, 0.3f, 1.5f);
    DrawText("MENIU PRINCIPAL", (int)(sw * 0.5f - MeasureText("MENIU PRINCIPAL", 18) * 0.5f), (int)(menRec.y + 14), 18, WHITE);
}

#endif // RENDERER_H
