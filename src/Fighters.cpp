#include "Fighters.hpp"
#include "algorithm"

void ConfigureStandardClips(Fighter& fighter,
                            int idleTicks,
                            int walkTicks,
                            int jumpTicks,
                            int blockTicks,
                            int lightTicks,
                            int heavyTicks,
                            int specialTicks) {
    fighter.visuals.cellWidth = 32;
    fighter.visuals.cellHeight = 32;
    fighter.visuals.drawScale = 3.2f;

    fighter.visuals.idle    = { &fighter.visuals.moveSheet,   0, 0, 2, idleTicks    };
    fighter.visuals.walk    = { &fighter.visuals.moveSheet,   0, 2, 2, walkTicks    };
    fighter.visuals.jump    = { &fighter.visuals.moveSheet,   0, 3, 2, jumpTicks    };
    fighter.visuals.block   = { &fighter.visuals.moveSheet,   0, 1, 2, blockTicks   };

    fighter.visuals.light   = { &fighter.visuals.attackSheet, 0, 0, 3, lightTicks   };
    fighter.visuals.heavy   = { &fighter.visuals.attackSheet, 0, 1, 3, heavyTicks   };
    fighter.visuals.special = { &fighter.visuals.attackSheet, 0, 2, 3, specialTicks };
}

//base health = 100 -> int
// base speed = 300 -> f
// base jumpSpeed = 620 -> f
// maxJumpt = 1 -> int obviously

CenaFighter::CenaFighter() {
    maxHealth = 110;
    health = maxHealth;

    baseMoveSpeed = 430.0f;
    moveSpeed = baseMoveSpeed;

    baseJumpSpeed = 720.0f;
    jumpSpeed = baseJumpSpeed;
    maxJumps = 2;
    jumpsRemaining = maxJumps;

    size = {50.0f, 100.0f};

    lightConfig.attackDamage = 7;
    lightConfig.totalFrames = 10;
    lightConfig.attackFramesStart = 3;
    lightConfig.attackFramesEnd = 7;
    lightConfig.hitboxDimentions = {20.0f, 15.0f};
    lightConfig.hitBoxOffset = {10.0f, 25.0f};

    heavyConfig.attackDamage = 15;
    heavyConfig.totalFrames = 25;
    heavyConfig.attackFramesStart = 5;
    heavyConfig.attackFramesEnd = 15;
    heavyConfig.hitboxDimentions = {20.0f, 15.0f};
    heavyConfig.hitBoxOffset = {5.0f, 25.0f};

    specialConfig.attackDamage = 40;
    specialConfig.totalFrames = 50;
    specialConfig.attackFramesStart = 10;
    specialConfig.attackFramesEnd = 30;
    specialConfig.hitboxDimentions = {35.0f, 35.0f};
    specialConfig.hitBoxOffset  = {10.0f, 15.0f};

    //idle, walk, jump
    ConfigureStandardClips(*this, 20, 7, 8, 6, 3, 60, 60);
}
HugoFighter::HugoFighter() {
    maxHealth = 200;
    health = maxHealth;

    baseMoveSpeed = 160.0f;
    moveSpeed = baseMoveSpeed;

    baseJumpSpeed = 550.0f;
    jumpSpeed = baseJumpSpeed;
    maxJumps = 1;
    jumpsRemaining = maxJumps;

    size = {90.0f, 100.0f};

    lightConfig.attackDamage = 18;
    lightConfig.totalFrames = 25;
    lightConfig.attackFramesStart = 10;
    lightConfig.attackFramesEnd = 20;
    lightConfig.hitboxDimentions = {25.0f, 30.0f};
    lightConfig.hitBoxOffset = {-10.0f, 35.0f};

    heavyConfig.attackDamage = 35;
    heavyConfig.totalFrames = 50;
    heavyConfig.attackFramesStart = 35;
    heavyConfig.attackFramesEnd = 45;
    heavyConfig.hitboxDimentions = {30.0f, 20.0f};
    heavyConfig.hitBoxOffset = {-10.0f, 10.0f};

    specialConfig.attackType = AttackType::SPECIAL;
    specialConfig.attackDamage = 70;
    specialConfig.totalFrames = 80;
    specialConfig.attackFramesStart = 12;
    specialConfig.attackFramesEnd = 30;
    specialConfig.knockbackSpeed = 650.0f;
    specialConfig.hitstopFrames = 10;
    specialConfig.shakeMagnitude = 12.0f;
    specialConfig.hitboxDimentions = {35.0f, 25.0f};
    specialConfig.hitBoxOffset = {-10.0f, 10.0f};

    ConfigureStandardClips(*this, 20, 7, 8, 6, 3, 60, 20);
}

void HugoFighter::PerformSpecialAttack(
    int currentFrame,
    Rectangle opponentHitBox,
    int& screenShakeFrames,
    float& screenShakeMag
) {
    if (!special) {
        attackFrames = specialConfig.totalFrames;
        return;
    }

    const float dashSpeed = 950.0f;
    if (currentFrame >= specialConfig.attackFramesStart &&
        currentFrame <= specialConfig.attackFramesEnd) {
        vel.x = static_cast<float>(side) * dashSpeed;
    } else if (currentFrame < specialConfig.attackFramesStart) {
        vel.x = 0.0f;
    }

    Attack(specialConfig, currentFrame, opponentHitBox, screenShakeFrames, screenShakeMag);
}

GiagiaFighter::GiagiaFighter() {

    size = {40, 90};

    maxHealth = 75;
    health = maxHealth;

    baseMoveSpeed = 220.0f;
    moveSpeed = baseMoveSpeed;

    jumpSpeed = 595.0f;
    maxJumps = 1;
    jumpsRemaining = maxJumps;

    lightConfig.attackDamage = 3;
    lightConfig.hitboxDimentions = {20.0f, 20.0f};
    lightConfig.hitBoxOffset = {10.0f, 40.0f};

    heavyConfig.attackDamage = 20;
    heavyConfig.hitboxDimentions = {15.0f, 20.0f};
    heavyConfig.hitBoxOffset = {20.0f, 55.0f};

    specialConfig.attackType = AttackType::SPECIAL;
    specialConfig.attackDamage = 150;
    specialConfig.totalFrames = 120;
    specialConfig.attackFramesStart = 40;
    specialConfig.attackFramesEnd = 90;
    specialConfig.knockbackSpeed = 920.0f;
    specialConfig.hitstopFrames = 20;
    specialConfig.shakeMagnitude = 20.0f;

    ConfigureStandardClips(*this, 20, 7, 8, 6, 3, 60, 20);
}

void GiagiaFighter::PerformSpecialAttack(
    int currentFrame,
    Rectangle opponentHitBox,
    int& screenShakeFrames,
    float& screenShakeMag
) {
    if (!special) {
        attackFrames = specialConfig.totalFrames;
        return;
    }

    AttackConfig reachConfig = specialConfig;
    if (currentFrame >= specialConfig.attackFramesStart &&
        currentFrame <= specialConfig.attackFramesEnd) {
        // Extended long-stick reach without permanently mutating specialConfig
        reachConfig.hitboxDimentions.x = std::max(reachConfig.hitboxDimentions.x, 180.0f);
        reachConfig.hitBoxOffset.x = 10.0f;
    }

    Attack(reachConfig, currentFrame, opponentHitBox, screenShakeFrames, screenShakeMag);
}

RussieFighter::RussieFighter() {
    maxHealth = 110;
    health = maxHealth;

    baseMoveSpeed = 300.0f;
    moveSpeed = baseMoveSpeed;

    jumpSpeed = 620.0f;
    maxJumps = 1;
    jumpsRemaining = maxJumps;

    lightConfig.attackDamage = 7;
    lightConfig.hitboxDimentions = {20, 15};
    lightConfig.hitBoxOffset = {20, 20};

    heavyConfig.attackDamage = 12;
    heavyConfig.totalFrames = 20;
    heavyConfig.attackFramesStart = 6;
    heavyConfig.attackFramesEnd = 15;
    heavyConfig.hitboxDimentions = {20, 15};
    heavyConfig.hitBoxOffset = {10, 20};


    specialConfig.attackType = AttackType::SPECIAL;
    specialConfig.attackDamage = 40;
    specialConfig.totalFrames = 28;
    specialConfig.attackFramesStart = 10;
    specialConfig.attackFramesEnd = 18;
    specialConfig.knockbackSpeed = 420.0f;
    specialConfig.hitstopFrames = 7;
    specialConfig.shakeMagnitude = 7.0f;

    ConfigureStandardClips(*this, 20, 7, 8, 6, 3, 60, 20);
}

void RussieFighter::ResetForRound(Vector2 startPos, int startSide) {
    Fighter::ResetForRound(startPos, startSide);
    fishSlapBuffApplied = false;
}

void RussieFighter::OnSpecialHit(int damageDealt) {
    (void)damageDealt;

    // Self buff: +10 bonus damage
    if (!fishSlapBuffApplied) {
        bonusDamage += 10;
        fishSlapBuffApplied = true;
    }

    // Foe debuffs: -10% speed and -10% damage
    if (opponetRefrence != nullptr) {
        opponetRefrence->moveSpeed *= 0.90f;
        opponetRefrence->damageMultiplier *= 0.90f;
    }
}

EmmaFighter::EmmaFighter() {
    maxHealth = 100;
    health = maxHealth;

    baseMoveSpeed = 300.0f;
    moveSpeed = baseMoveSpeed;

    jumpSpeed = 620.0f;
    maxJumps = 1;
    jumpsRemaining = maxJumps;

    lightConfig.attackDamage = 10;
    lightConfig.hitboxDimentions = {20, 15};
    lightConfig.hitBoxOffset = {7, 18};

    heavyConfig.attackDamage = 25;
    heavyConfig.totalFrames = 40;
    heavyConfig.attackFramesStart = 8;
    heavyConfig.attackFramesEnd = 30;
    heavyConfig.hitboxDimentions = {25, 25};
    heavyConfig.hitBoxOffset = {0, 5};

    specialConfig.attackType = AttackType::SPECIAL;
    specialConfig.totalFrames = 80;

    ConfigureStandardClips(*this, 20, 7, 8, 6, 3, 60, 20);
}

void EmmaFighter::OnStartSpecial() {
    Fighter::OnStartSpecial();

    if (inductiveAdhdUsed) {
        return;
    }
    inductiveAdhdUsed = true;

    Heal(50);
    bonusDamage += 10;
    moveSpeed *= 1.50f;
    jumpMultiplier *= 1.25f;
    maxJumps = 2;
    if (jumpsRemaining < 2) {
        jumpsRemaining = 2;
    }

    popupText = "INDUCTIVE ADHD!";
    popupFrames = 110;

    if (opponetRefrence != nullptr) {
        opponetRefrence->damageMultiplier *= 0.50f;
        opponetRefrence->moveSpeed *= 0.70f;
        opponetRefrence->popupText = "OVERSTIMULATED! (-50% DMG, -30% SPD)";
        opponetRefrence->popupFrames = 110;
    }
}

void EmmaFighter::PerformSpecialAttack(int currentFrame, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag) {
    (void)opponentHitBox;

    if (!special) {
        attackFrames = specialConfig.totalFrames;
        return;
    }

    if (currentFrame == 79) {
        screenShakeFrames = 6;
        screenShakeMag = 4.0f;
    }

}

void EmmaFighter::ResetForRound(Vector2 startPos, int startSide) {
    maxJumps = 1;
    inductiveAdhdUsed = false;
    Fighter::ResetForRound(startPos, startSide);
    jumpsRemaining = maxJumps;
}
