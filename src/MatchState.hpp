#pragma once

#include <raylib.h>
#include "Fighter.hpp"

enum class MatchPhase {
    FIGHTING,
    VICTORY_SEQUENCE,
    MATCH_OVER
};

struct MatchController {
    MatchPhase phase = MatchPhase::FIGHTING;
    Fighter* winner = nullptr;
    Fighter* loser = nullptr;
    int victoryTimer = 0;
    int maxVictoryFrames = 240; // fallback cap (4 seconds at 60 FPS) so match always reaches MATCH_OVER

    Vector2 p1Spawn = {0.0f, 0.0f};
    Vector2 p2Spawn = {0.0f, 0.0f};

    void StartMatch(Fighter& p1, Fighter& p2, Vector2 spawn1, Vector2 spawn2);
    void Update(Fighter& p1, Fighter& p2, float dt, float floorY, float stageLeft, float stageRight, int& screenShakeFrames, float& screenShakeMag);
    void DrawWorld(Fighter& p1, Fighter& p2);
    void DrawHUD(int screenWidth, int screenHeight);
};
