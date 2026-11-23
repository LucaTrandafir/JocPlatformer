#ifndef LEVEL_DATA_H
#define LEVEL_DATA_H

#include "game_types.h"
#include <vector>

inline void BuildLevel(int levelId, Difficulty difficulty,
                       LevelInfo &info,
                       std::vector<Platform> &platforms,
                       std::vector<Collectible> &collectibles,
                       std::vector<Enemy> &enemies,
                       Player &player) {
    platforms.clear();
    collectibles.clear();
    enemies.clear();

    info.id = levelId;

    // Difficulty settings for ratio
    if (difficulty == DIFF_EASY) info.requiredGiftRatio = 0.50f;
    else if (difficulty == DIFF_MEDIUM) info.requiredGiftRatio = 0.75f;
    else info.requiredGiftRatio = 1.0f;

    float enemySpeedMult = (difficulty == DIFF_EASY) ? 0.75f : (difficulty == DIFF_MEDIUM ? 1.0f : 1.35f);

    if (levelId == 1) {
        // NIVELUL 1: Colina Universității Transilvania (Campusul Colina & Corpul V)
        info.name = "Nivelul 1: Colina Universitatii Transilvania";
        info.subtitle = "Urca treptele inzapezite de la Colina si aduna cadourile pentru studenti!";
        info.width = 2800.0f;
        info.height = 720.0f;
        info.spawnPos = { 100.0f, 500.0f };
        info.skyTop = (Color){ 30, 80, 150, 255 };       // UniTBV blue day sky
        info.skyBottom = (Color){ 220, 235, 250, 255 };  // Snowy Brasov hills
        info.windStrength = 0.0f;

        // Ground segments - Treptele și aleile Colinei
        platforms.push_back({ { 0, 580, 850, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });
        // Pasarela Corp V
        platforms.push_back({ { 320, 480, 160, 30 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });
        platforms.push_back({ { 550, 400, 180, 30 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });

        // Ghețușul celebru de pe aleea de urcare spre cămine
        platforms.push_back({ { 890, 520, 80, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 160, 230, 255, 255 } });

        // Segmentul următor (Corpurile A & Căminul Colina)
        platforms.push_back({ { 980, 580, 620, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });
        // Pasarele suspendate din campus
        platforms.push_back({ { 1100, 460, 220, 25 }, PLATFORM_ONEWAY, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 210, 180, 140, 255 } });
        platforms.push_back({ { 1360, 380, 180, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });

        // Trambulină cadou festivă la intrarea în corpul universitar
        platforms.push_back({ { 1220, 560, 50, 20 }, PLATFORM_SPRING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 60, 80, 255 } });

        // Groapă cu gheață periculoasă
        platforms.push_back({ { 1600, 670, 150, 50 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 180, 220, 255, 255 } });
        // Platformă mobilă peste trecătoare
        platforms.push_back({ { 1620, 480, 100, 25 }, PLATFORM_MOVING_H, { 1620, 480 }, { 1720, 480 }, 65.0f, 0, 0, false, 0, (Color){ 220, 240, 255, 255 } });

        // Calea finală spre Corpul V / Aula Colina
        platforms.push_back({ { 1750, 580, 1050, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });
        platforms.push_back({ { 1900, 510, 150, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });
        platforms.push_back({ { 2100, 440, 180, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 160, 230, 255, 255 } });
        platforms.push_back({ { 2350, 480, 160, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 240, 245, 255, 255 } });

        // Exit: Clădirea Universității (Corpul V / Colina) împodobită de sărbători
        info.exitTrigger = { 2580, 470, 80, 110 };

        // Collectibles (Cadouri UniTBV, Cafea de la Colină, Carnet de Student)
        collectibles.push_back({ { 220, 540 }, COLLECT_GIFT_BLUE, false, 0 });
        collectibles.push_back({ { 400, 440 }, COLLECT_GIFT_GREEN, false, 0.5f });
        collectibles.push_back({ { 640, 360 }, COLLECT_GIFT_RED, false, 1.0f });
        collectibles.push_back({ { 930, 480 }, COLLECT_GIFT_BLUE, false, 1.5f });
        collectibles.push_back({ { 1220, 310 }, COLLECT_CANDY_CANE, false, 0.2f }); // Cafea fierbinte de la automat!
        collectibles.push_back({ { 1450, 340 }, COLLECT_GIFT_GREEN, false, 0.8f });
        collectibles.push_back({ { 1670, 440 }, COLLECT_GIFT_RED, false, 1.2f });
        collectibles.push_back({ { 1970, 470 }, COLLECT_GIFT_BLUE, false, 0.4f });
        collectibles.push_back({ { 2190, 400 }, COLLECT_GOLDEN_BELL, false, 0.7f }); // Carnetul de Student cu 10!
        collectibles.push_back({ { 2430, 440 }, COLLECT_GIFT_GREEN, false, 1.1f });

        // Enemies (Oameni de zăpadă cu fular albastru UniTBV)
        enemies.push_back({ { 480, 540 }, { 36, 46 }, { -60.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 350, 750, -1, true, 0, false, 0, 0 });
        enemies.push_back({ { 1200, 540 }, { 36, 46 }, { 70.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 1050, 1400, 1, true, 0, false, 0, 0 });
        enemies.push_back({ { 1850, 540 }, { 36, 46 }, { -65.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 1780, 2000, -1, true, 0, false, 0, 0 });
        if (difficulty >= DIFF_MEDIUM) {
            enemies.push_back({ { 2250, 540 }, { 36, 46 }, { 80.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 2150, 2450, 1, true, 0, false, 0, 0 });
        }
    }
    else if (levelId == 2) {
        // NIVELUL 2: Muntele Tâmpa & Telecabina Brașov
        info.name = "Nivelul 2: Muntele Tampa si Padurea de Brazi";
        info.subtitle = "Urca spre semnul BRASOV! Gheata este alunecoasa si cad turturi de pe brazi!";
        info.width = 3400.0f;
        info.height = 720.0f;
        info.spawnPos = { 100.0f, 500.0f };
        info.skyTop = (Color){ 10, 25, 55, 255 };        // Brașov twilight
        info.skyBottom = (Color){ 18, 70, 95, 255 };     // Twilight over Postăvaru & Tâmpa
        info.windStrength = 22.0f;

        // Traseu pe potecile Tâmpei
        platforms.push_back({ { 0, 580, 650, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });
        platforms.push_back({ { 350, 500, 180, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 140, 225, 255, 255 } });

        // Stânci cu țurțuri
        platforms.push_back({ { 500, 250, 200, 30 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 210, 230, 250, 255 } });

        // Râpa cu țepi de gheață
        platforms.push_back({ { 650, 680, 250, 40 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 180, 220, 255, 255 } });
        // Telecabina Tâmpa mobilă peste prăpastie
        platforms.push_back({ { 670, 500, 90, 25 }, PLATFORM_MOVING_H, { 670, 500 }, { 830, 500 }, 80.0f, 0, 0, false, 0, (Color){ 220, 240, 255, 255 } });

        // Zona Vârfului Tâmpa (Ghețuș montan)
        platforms.push_back({ { 900, 580, 300, 140 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 140, 225, 255, 255 } });
        platforms.push_back({ { 1020, 440, 160, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });
        platforms.push_back({ { 1200, 580, 400, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });

        // Stânci friabile
        platforms.push_back({ { 1280, 440, 110, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });
        platforms.push_back({ { 1440, 380, 120, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });

        // Trambulină de zăpadă
        platforms.push_back({ { 1520, 560, 45, 20 }, PLATFORM_SPRING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 50, 80, 255 } });

        // Traseu vertical Telecabină
        platforms.push_back({ { 1600, 680, 300, 40 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 180, 220, 255, 255 } });
        platforms.push_back({ { 1720, 420, 100, 25 }, PLATFORM_MOVING_V, { 1720, 520 }, { 1720, 340 }, 75.0f, 0, 0, false, 0, (Color){ 200, 235, 255, 255 } });

        // Coborâre spre Poiana Brașov / Belvedere
        platforms.push_back({ { 1900, 580, 700, 140 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 140, 225, 255, 255 } });
        platforms.push_back({ { 2050, 460, 150, 25 }, PLATFORM_ONEWAY, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 210, 180, 140, 255 } });
        platforms.push_back({ { 2250, 390, 160, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 140, 225, 255, 255 } });
        platforms.push_back({ { 2460, 470, 140, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });

        // Prăpastie Tâmpa
        platforms.push_back({ { 2600, 680, 150, 40 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 180, 220, 255, 255 } });
        platforms.push_back({ { 2640, 490, 70, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });

        // Belvedere Brașov & Bradul Fermecat
        platforms.push_back({ { 2750, 580, 650, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });
        platforms.push_back({ { 2900, 500, 140, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });
        platforms.push_back({ { 3100, 440, 180, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 230, 240, 255, 255 } });

        // Ieșire: Bradul uriaș de Crăciun de pe Tâmpa / Belvedere
        info.exitTrigger = { 3180, 460, 80, 120 };

        // Collectibles
        collectibles.push_back({ { 220, 540 }, COLLECT_GIFT_BLUE, false, 0 });
        collectibles.push_back({ { 420, 460 }, COLLECT_GIFT_GREEN, false, 0.4f });
        collectibles.push_back({ { 710, 450 }, COLLECT_GIFT_RED, false, 0.9f });
        collectibles.push_back({ { 1100, 400 }, COLLECT_CANDY_CANE, false, 1.2f }); // Covrig brașovean cald!
        collectibles.push_back({ { 1330, 400 }, COLLECT_GIFT_BLUE, false, 0.3f });
        collectibles.push_back({ { 1500, 340 }, COLLECT_GOLDEN_BELL, false, 0.7f }); // Carnet cu 10!
        collectibles.push_back({ { 1770, 290 }, COLLECT_GIFT_GREEN, false, 1.0f });
        collectibles.push_back({ { 2120, 420 }, COLLECT_GIFT_RED, false, 0.5f });
        collectibles.push_back({ { 2330, 350 }, COLLECT_GIFT_BLUE, false, 1.4f });
        collectibles.push_back({ { 2530, 430 }, COLLECT_CANDY_CANE, false, 0.8f });
        collectibles.push_back({ { 2970, 460 }, COLLECT_GIFT_GREEN, false, 1.3f });
        collectibles.push_back({ { 3150, 400 }, COLLECT_GIFT_RED, false, 0.2f });

        // Țurțuri de pe brazii Tâmpei
        enemies.push_back({ { 540, 275 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 400.0f, 0 });
        enemies.push_back({ { 610, 275 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 400.0f, 0 });
        enemies.push_back({ { 1480, 200 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 420.0f, 0 });
        enemies.push_back({ { 2350, 220 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 420.0f, 0 });
        if (difficulty == DIFF_HARD) {
            enemies.push_back({ { 1080, 260 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 450.0f, 0 });
            enemies.push_back({ { 2850, 320 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 450.0f, 0 });
        }

        // Inamici (Oameni de zăpadă și Spiriduși Restanțieri)
        enemies.push_back({ { 400, 540 }, { 36, 46 }, { -75.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 300, 580, -1, true, 0, false, 0, 0 });
        enemies.push_back({ { 1050, 540 }, { 30, 40 }, { 110.0f * enemySpeedMult, 0 }, ENEMY_GINGERBREAD, 920, 1180, 1, true, 0, false, 0, 0 });
        enemies.push_back({ { 1350, 540 }, { 36, 46 }, { -80.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 1220, 1500, -1, true, 0, false, 0, 0 });
        enemies.push_back({ { 2100, 540 }, { 30, 40 }, { 120.0f * enemySpeedMult, 0 }, ENEMY_GINGERBREAD, 1950, 2400, 1, true, 0, false, 0, 0 });
        enemies.push_back({ { 2850, 540 }, { 36, 46 }, { -85.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 2760, 3050, -1, true, 0, false, 0, 0 });
    }
    else {
        // NIVELUL 3: Rectoratul Universității Transilvania & Piața Sfatului
        info.name = "Nivelul 3: Rectoratul UniTBV si Piata Sfatului";
        info.subtitle = "Viscol in centrul Brasovului! Ajungi la Rectorat si Sania cu Cadouri a UniTBV!";
        info.width = 4000.0f;
        info.height = 760.0f;
        info.spawnPos = { 100.0f, 550.0f };
        info.skyTop = (Color){ 5, 12, 32, 255 };         // Brașov midnight blue
        info.skyBottom = (Color){ 25, 45, 80, 255 };     // Festive glow of City Center
        info.windStrength = 45.0f;

        // Bulevardul Eroilor & Parcul Central înzăpezit
        platforms.push_back({ { 0, 620, 520, 140 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 225, 235, 250, 255 } });
        platforms.push_back({ { 280, 520, 150, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 130, 220, 255, 255 } });

        // Platforme fragile de sărbătoare peste fântâna înghețată
        platforms.push_back({ { 520, 710, 430, 50 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 170, 215, 255, 255 } });
        platforms.push_back({ { 560, 520, 75, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });
        platforms.push_back({ { 690, 480, 75, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });
        platforms.push_back({ { 820, 440, 75, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });

        // Clădirea istorică din Centrul Vechi
        platforms.push_back({ { 950, 400, 500, 360 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 225, 235, 250, 255 } });
        platforms.push_back({ { 1100, 300, 160, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 130, 220, 255, 255 } });

        // Acoperiș cu țurțuri
        platforms.push_back({ { 1050, 150, 300, 30 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 200, 220, 245, 255 } });

        // Pasarele între corpurile universitare
        platforms.push_back({ { 1450, 710, 450, 50 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 170, 215, 255, 255 } });
        platforms.push_back({ { 1520, 380, 90, 25 }, PLATFORM_MOVING_H, { 1520, 380 }, { 1680, 380 }, 85.0f, 0, 0, false, 0, (Color){ 190, 230, 255, 255 } });
        platforms.push_back({ { 1740, 300, 90, 25 }, PLATFORM_MOVING_V, { 1740, 420 }, { 1740, 240 }, 90.0f, 0, 0, false, 0, (Color){ 190, 230, 255, 255 } });

        // Turnul Rectoratului UniTBV
        platforms.push_back({ { 1900, 480, 750, 280 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 130, 220, 255, 255 } });
        platforms.push_back({ { 2050, 360, 140, 25 }, PLATFORM_ONEWAY, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 210, 180, 140, 255 } });
        platforms.push_back({ { 2280, 280, 160, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });
        platforms.push_back({ { 2500, 380, 120, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 225, 235, 250, 255 } });

        // Trambulină spre sania din Piața Sfatului
        platforms.push_back({ { 2580, 460, 45, 20 }, PLATFORM_SPRING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 45, 75, 255 } });

        // Prăpastie
        platforms.push_back({ { 2650, 710, 450, 50 }, PLATFORM_SPIKES, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 170, 215, 255, 255 } });
        platforms.push_back({ { 2750, 320, 80, 25 }, PLATFORM_MOVING_H, { 2750, 320 }, { 2920, 320 }, 100.0f, 0, 0, false, 0, (Color){ 190, 230, 255, 255 } });
        platforms.push_back({ { 2980, 250, 80, 25 }, PLATFORM_CRUMBLING, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 255, 215, 0, 255 } });

        // Esplanada Rectoratului UniTBV cu Sania Magică
        platforms.push_back({ { 3100, 520, 900, 240 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 225, 235, 250, 255 } });
        platforms.push_back({ { 3250, 430, 160, 25 }, PLATFORM_ICE, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 130, 220, 255, 255 } });
        platforms.push_back({ { 3500, 360, 200, 25 }, PLATFORM_SOLID, {0,0}, {0,0}, 0, 0, 0, false, 0, (Color){ 225, 235, 250, 255 } });

        // Ieșire: Sania lui Moș Crăciun cu steagul UniTBV pregătită pentru zbor
        info.exitTrigger = { 3700, 400, 160, 120 };

        // Collectibles
        collectibles.push_back({ { 200, 580 }, COLLECT_GIFT_BLUE, false, 0 });
        collectibles.push_back({ { 350, 480 }, COLLECT_CANDY_CANE, false, 0.5f }); // Cafea caldă de la colină
        collectibles.push_back({ { 600, 470 }, COLLECT_GIFT_GREEN, false, 1.0f });
        collectibles.push_back({ { 730, 430 }, COLLECT_GIFT_RED, false, 1.5f });
        collectibles.push_back({ { 860, 390 }, COLLECT_GIFT_BLUE, false, 0.2f });
        collectibles.push_back({ { 1180, 260 }, COLLECT_GOLDEN_BELL, false, 0.8f }); // Carnet cu 10
        collectibles.push_back({ { 1600, 330 }, COLLECT_GIFT_GREEN, false, 1.2f });
        collectibles.push_back({ { 1780, 200 }, COLLECT_CANDY_CANE, false, 0.6f });
        collectibles.push_back({ { 2120, 320 }, COLLECT_GIFT_BLUE, false, 1.1f });
        collectibles.push_back({ { 2350, 240 }, COLLECT_GIFT_RED, false, 0.3f });
        collectibles.push_back({ { 2830, 270 }, COLLECT_GIFT_GREEN, false, 0.9f });
        collectibles.push_back({ { 3020, 200 }, COLLECT_GOLDEN_BELL, false, 1.4f });
        collectibles.push_back({ { 3320, 390 }, COLLECT_GIFT_BLUE, false, 0.4f });
        collectibles.push_back({ { 3580, 320 }, COLLECT_GIFT_RED, false, 1.0f });

        // Țurțuri
        enemies.push_back({ { 1100, 175 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 430.0f, 0 });
        enemies.push_back({ { 1200, 175 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 450.0f, 0 });
        enemies.push_back({ { 1300, 175 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 450.0f, 0 });
        enemies.push_back({ { 2150, 200 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 440.0f, 0 });
        enemies.push_back({ { 3300, 250 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 460.0f, 0 });
        if (difficulty == DIFF_HARD) {
            enemies.push_back({ { 2450, 200 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 480.0f, 0 });
            enemies.push_back({ { 3450, 250 }, { 20, 45 }, { 0, 0 }, ENEMY_ICICLE, 0, 0, 0, true, 0, false, 480.0f, 0 });
        }

        // Inamici (Oameni de zăpadă și Spiriduși Restanțieri)
        enemies.push_back({ { 320, 580 }, { 36, 46 }, { -80.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 200, 480, -1, true, 0, false, 0, 0 });
        enemies.push_back({ { 1150, 360 }, { 30, 40 }, { 130.0f * enemySpeedMult, 0 }, ENEMY_GINGERBREAD, 1000, 1400, 1, true, 0, false, 0, 0 });
        enemies.push_back({ { 2050, 440 }, { 36, 46 }, { -90.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 1920, 2200, -1, true, 0, false, 0, 0 });
        enemies.push_back({ { 2350, 440 }, { 30, 40 }, { 140.0f * enemySpeedMult, 0 }, ENEMY_GINGERBREAD, 2200, 2550, 1, true, 0, false, 0, 0 });
        enemies.push_back({ { 3300, 480 }, { 36, 46 }, { -95.0f * enemySpeedMult, 0 }, ENEMY_SNOWMAN, 3150, 3450, -1, true, 0, false, 0, 0 });
    }

    // Set player stats
    player.pos = info.spawnPos;
    player.vel = { 0, 0 };
    player.size = { 32, 46 };
    player.checkpointPos = info.spawnPos;
    player.isGrounded = false;
    player.isOnIce = false;
    player.facing = 1;
    player.walkAnim = 0;
    player.invulnTimer = 0;
    player.coyoteTimer = 0;
    player.jumpBufferTimer = 0;
    player.speedBoostTimer = 0;
    player.dead = false;
    player.deathTimer = 0;
    player.squishY = 1.0f;

    if (difficulty == DIFF_EASY) {
        player.maxLives = 5;
    } else if (difficulty == DIFF_MEDIUM) {
        player.maxLives = 3;
    } else {
        player.maxLives = 1;
    }
    if (levelId == 1 || player.lives <= 0) {
        player.lives = player.maxLives;
    }

    // Count gifts
    player.giftsCollected = 0;
    player.totalGiftsInLevel = 0;
    for (const auto &c : collectibles) {
        if (c.type == COLLECT_GIFT_RED || c.type == COLLECT_GIFT_GREEN || c.type == COLLECT_GIFT_BLUE) {
            player.totalGiftsInLevel++;
        }
    }
}

#endif // LEVEL_DATA_H
