#pragma once

#include "Fighter.hpp"

// Helper to apply your exact row/column layout once moveSheet & attackSheet are set
void ConfigureStandardClips(Fighter& fighter,
                            int idleTicks = 20,
                            int walkTicks = 7,
                            int jumpTicks = 8,
                            int blockTicks = 6,
                            int lightTicks = 3,
                            int heavyTicks = 60,
                            int specialTicks = 20);
//well we just dont use the attack ticks anymoe since we need to syncronise to attackframe end ans start so im just laqaving them here incase it breaks somting and im lasy


class CenaFighter : public Fighter {
public:
    CenaFighter();
};

class HugoFighter : public Fighter {
public:
    HugoFighter();
    void PerformSpecialAttack(int currentFrame, Rectangle opponentHitbox, int& screenShakeFrames, float&screenShakeMag ) override;
};

class GiagiaFighter : public Fighter {
public:
    GiagiaFighter();
    void PerformSpecialAttack(
            int currentFrame,
            Rectangle opponentHitBox,
            int& screenShakeFrames,
            float& screenShakeMag
    ) override;
};

class RussieFighter : public Fighter {
public:
    RussieFighter();
    void OnSpecialHit(int damageDealt) override;
    void ResetForRound(Vector2 startPos, int startSide) override;
private:
    bool fishSlapBuffApplied = false;
};

class EmmaFighter : public Fighter {
public:
    EmmaFighter();
    void OnStartSpecial() override;
    void PerformSpecialAttack(int currentFrame, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag) override;
    void ResetForRound(Vector2 startPos, int startSide) override;

private:
    bool inductiveAdhdUsed = false;
};
