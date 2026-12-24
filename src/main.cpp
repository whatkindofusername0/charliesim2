#include <memory>
#include <raylib.h>
#include "Fighter.hpp"
#include "MatchState.hpp"
#include "Menu.hpp"
#include "Roster.hpp"

enum class AppScreen {
    SELECT,
    FIGHT
};

int main() {
    const int screenHeight = 720;
    const int screenWidth = 1080;
    InitWindow(screenWidth, screenHeight, "Travlos cpp");
    InitAudioDevice();
    Font gameFont = LoadGameFontWithGreek("assets/fonts/Roboto-VariableFont_wdth,wght.ttf", 32);

    SetTargetFPS(60);

    const float floorY = screenHeight - 80.0f;
    const float stageLeft = 50.0f;
    const float stageRight = screenWidth - 50.0f;
    const Color bgColor = Color{18, 20, 28, 255};

    const Rectangle p1hBar = {100, 40, 200, 40};
    const Rectangle p2hBar = {screenWidth - 300, 40, 200, 40};

    std::vector<FighterProfile> roster = BuildCharacterRoster();
    LoadRosterTextures(roster);

    CharacterSelectMenu menu{};
    menu.p1Index = 0;
    menu.p2Index = (roster.size() > 1) ? 1 : 0;
    menu.font = gameFont;

    std::unique_ptr<Fighter> p1;
    std::unique_ptr<Fighter> p2;
    MatchController match{};
    AppScreen currentScreen = AppScreen::SELECT;

    int screenShakeFrames = 0;
    float screenShakeMag = 0.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        if (currentScreen == AppScreen::SELECT) {
            if (menu.Update(roster)) {
                const FighterProfile& p1Prof = roster[menu.p1Index];
                const FighterProfile& p2Prof = roster[menu.p2Index];

                p1 = p1Prof.createInstance();
                p1->id = 1;
                //p1->size = {50.0f, 90.0f};
                p1->controls = {KEY_A, KEY_D, KEY_W, KEY_F, KEY_G, KEY_H, KEY_S};
                ApplyProfileVisuals(*p1, p1Prof);

                p2 = p2Prof.createInstance();
                p2->id = 2;
                //p2->size = {50.0f, 90.0f};
                p2->controls = {KEY_LEFT, KEY_RIGHT, KEY_UP, KEY_J, KEY_K, KEY_L, KEY_DOWN};
                ApplyProfileVisuals(*p2, p2Prof);

                Vector2 p1Spawn = {screenWidth * 0.30f - p1->size.x * 0.5f, floorY - p1->size.y};
                Vector2 p2Spawn = {screenWidth * 0.70f - p2->size.x * 0.5f, floorY - p2->size.y};

                screenShakeFrames = 0;
                screenShakeMag = 0.0f;
                match.StartMatch(*p1, *p2, p1Spawn, p2Spawn);
                currentScreen = AppScreen::FIGHT;
            }

            BeginDrawing();
                ClearBackground(bgColor);
                menu.Draw(roster, screenWidth, screenHeight);
            EndDrawing();
        } else {
            match.Update(*p1, *p2, dt, floorY, stageLeft, stageRight, screenShakeFrames, screenShakeMag);

            if (match.phase == MatchPhase::MATCH_OVER && IsKeyPressed(KEY_M)) {
                menu.Reset();
                currentScreen = AppScreen::SELECT;
                continue;
            }

            Vector2 shakeOffset = {0.0f, 0.0f};
            if (screenShakeFrames > 0) {
                screenShakeFrames--;
                shakeOffset.x = (float)GetRandomValue(-100, 100) / 100.0f * screenShakeMag;
                shakeOffset.y = (float)GetRandomValue(-100, 100) / 100.0f * screenShakeMag;
                if (screenShakeFrames == 0) screenShakeMag = 0.0f;
            }

            Camera2D camera{};
            camera.target = shakeOffset;
            camera.offset = {0.0f, 0.0f};
            camera.rotation = 0.0f;
            camera.zoom = 1.0f;

            BeginDrawing();
                ClearBackground(bgColor);

                BeginMode2D(camera);
                    DrawRectangle(0, (int)floorY, screenWidth, screenHeight - (int)floorY, DARKGRAY);
                    DrawLine((int)stageLeft, (int)floorY - 180, (int)stageLeft, (int)floorY, GRAY);
                    DrawLine((int)stageRight, (int)floorY - 180, (int)stageRight, (int)floorY, GRAY);

                    match.DrawWorld(*p1, *p2);
                EndMode2D();

                //HUD
                DrawRectangleLinesEx(p1hBar, 5, BLACK);
                DrawRectangleLinesEx(p2hBar, 5, BLACK);
                DrawRectangle(100, 40, (int)(200.0f * ((float)p1->health / (float)p1->maxHealth)), 35, GREEN);
                DrawRectangle(screenWidth - 300, 40, (int)(200.0f * ((float)p2->health / (float)p2->maxHealth)), 35, GREEN);
                DrawText(TextFormat("%s (P1): %i", roster[menu.p1Index].name.c_str(), p1->health), 100, 15, 16, RAYWHITE);
                DrawText(TextFormat("%s (P2): %i", roster[menu.p2Index].name.c_str(), p2->health), screenWidth - 300, 15, 16, RAYWHITE);
                DrawText(TextFormat("FPS: %i", GetFPS()), screenWidth / 2 - 35, 10, 20, RAYWHITE);

                match.DrawHUD(screenWidth, screenHeight);
            EndDrawing();
        }
    }

    UnloadRosterTextures(roster);
    if (gameFont.texture.id != 0) {
        UnloadFont(gameFont);
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
