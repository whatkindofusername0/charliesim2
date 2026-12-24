#pragma once

#include <raylib.h>



struct Controls {
    int leftKey;
    int rightKey;
    int jumpKey;
    int lightKey;
    int heavyKey;
    int specialKey;
    int blockKey;
};

enum MobileState {
    IDLE,
    WALK,
    JUMP
};

enum AttackType {
    LIGHT,
    HEAVY,
    SPECIAL,
    BLOCK
};

struct AttackConfig {
    int attackDamage;
    int attackFramesStart;
    int attackFramesEnd;
    Vector2 hitboxDimentions;
    Vector2 hitBoxOffset;
    float knockbackSpeed;
    int hitstopFrames;
    float shakeMagnitude;
    AttackType attackType;
    int totalFrames;
};

struct SpriteClip {
    const Texture2D* sheet = nullptr;
    int startCol = 0;
    int row = 0;
    int frameCount = 1;
    int ticksPerFrame = 6;
};

struct FighterVisualConfig {
    Texture2D moveSheet{};
    Texture2D attackSheet{};
    int cellWidth = 32;
    int cellHeight = 32;
    float drawScale = 3.2f;
    Vector2 drawOffset = {0.0f, 0.0f};

    SpriteClip idle{};
    SpriteClip walk{};
    SpriteClip jump{};
    SpriteClip block{};
    SpriteClip light{};
    SpriteClip heavy{};
    SpriteClip special{};
};

class Fighter {
public:
    virtual ~Fighter() = default;

    int id = 0;

    // Mobility and structure
    Vector2 vel = {0.0f, 0.0f};
    Vector2 pos = {0.0f, 0.0f};
    Vector2 size = {50.0f, 90.0f};
    int side = 1; // -1 facing left, 1 facing right
    bool onGround = false;
    MobileState mstate = IDLE;
    MobileState prevMState = IDLE;

    bool special = true;
    bool attacking = false;
    bool hasLandedhit = false;
    bool isBlocking = false;
    bool blockImpactPose = false;
    bool isDead = false;
    bool isRoundWinner = false;
    bool victoryDone = false;
    bool DebugHitBoxActive = true;

    //poisdon
    float poisonTimer = 0.0f;
    float poisonTickAccum = 0.0f;
    int poisonDps = 0;

    Fighter* opponetRefrence = nullptr;

    // Attack, stun & input buffer timers
    int attackFrames = 0;
    int hitstopFrames = 0;
    int stunFrames = 0;
    int bufferedAttackFrames = 0;
    AttackType bufferedAttackType = LIGHT;
    bool hasBufferedAttack = false;
    AttackType attackState = LIGHT;
    Rectangle attackHitBox = {0.0f, 0.0f, 0.0f, 0.0f};
    //damage, attkstart, attcken, dimentions, offset(from centre), knockbackspeed, hitstopframes, shake mag, tot frames
    AttackConfig lightConfig   = {10, 4,  8, {35.0f, 35.0f}, {5.0f, 20.0f}, 220.0f, 4, 4.0f, AttackType::LIGHT, 10};
    AttackConfig heavyConfig   = {20, 10, 20, {48.0f, 42.0f}, {5.0f, 18.0f}, 380.0f, 7, 8.0f, AttackType::HEAVY, 30};
    AttackConfig specialConfig = {45, 20, 40, {65.0f, 48.0f}, {5.0f, 15.0f}, 550.0f, 10, 12.0f, AttackType::SPECIAL, 60};

    // Animation & visuals
    int animTick = 0;
    FighterVisualConfig visuals{};
    Color tint = RAYWHITE;

    // Audio
    Sound specialSfx{};
    Sound victorySfx{};

    // Physics, health & input
    float gravity = 1600.0f;
    float jumpSpeed = 620.0f;
    float moveSpeed = 300.0f;
    int maxHealth = 100;
    int health = 100;
    Controls controls{};

    // Base stats (used to reset buffs/debuffs each round)
    float baseMoveSpeed = 300.0f;
    float baseJumpSpeed = 620.0f;
    float jumpMultiplier = 1.0f;
    float damageMultiplier = 1.0f;
    int bonusDamage = 0;
    int maxJumps = 1;
    int jumpsRemaining = 1;

    // Floating status text (for spells, debuffs, or victory popups)
    const char* popupText = nullptr;
    int popupFrames = 0;

    // Core match lifecycle
    virtual void ResetForRound(Vector2 startPos, int startSide);
    virtual void Update(float dt, float floorY, float stageLeft, float stageRight, float opponentCenterX, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag);
    virtual void Draw();

    // Combat & utility helpers
    Rectangle GetHurtBox();
    virtual void TakeDamage(int damage, float knockbackImpulseX, bool blocked);
    void Heal(int amount);
    void ApplyStun(int frames);
    void Attack(const AttackConfig& config, int currentFrame, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag);

    // Virtual hooks for character subclasses
    virtual const AttackConfig& GetActiveAttackConfig() const;
    virtual void OnStartSpecial();
    virtual void PerformSpecialAttack(int currentFrame, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag);
    virtual void OnSpecialHit(int damageDealt);
    virtual void OnWinRound();
    virtual void UpdateVictory(float dt, float floorY, float stageLeft, float stageRight);
    virtual void DrawVictory();

protected:
    void ApplyPhysicsAndBounds(float dt, float floorY, float stageLeft, float stageRight, bool dampenHorizontal);
    void HandleGroundAndAirMovement();
};
