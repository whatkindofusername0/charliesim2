#include "Fighter.hpp"
#include <algorithm>
#include <cmath>

namespace {
    bool TryGetPressedAttack(const Controls& controls, bool specialAvailable, AttackType& outType) {
        if (IsKeyPressed(controls.lightKey)) {
            outType = AttackType::LIGHT;
            return true;
        }
        if (IsKeyPressed(controls.heavyKey)) {
            outType = AttackType::HEAVY;
            return true;
        }
        if (IsKeyPressed(controls.specialKey) && specialAvailable) {
            outType = AttackType::SPECIAL;
            return true;
        }
        return false;
    }

    //from pre initutive anim frames natrual histroiry site :)))
 /*    int GetAttackDuration(const Fighter& fighter, AttackType type) {
        switch (type) {
            case AttackType::LIGHT:   return fighter.lightConfig.totalFrames;
            case AttackType::HEAVY:   return fighter.heavyConfig.totalFrames;
            case AttackType::SPECIAL: return fighter.specialConfig.totalFrames;
            default:                  return 10;
        }
        } */
}

void Fighter::ResetForRound(Vector2 startPos, int startSide) {
    pos = startPos;
    vel = {0.0f, 0.0f};
    side = startSide;
    onGround = false;
    mstate = IDLE;
    prevMState = IDLE;

    special = true;
    attacking = false;
    hasLandedhit = false;
    isBlocking = false;
    blockImpactPose = false;
    isDead = false;
    isRoundWinner = false;
    victoryDone = false;

    attackFrames = 0;
    hitstopFrames = 0;
    stunFrames = 0;
    bufferedAttackFrames = 0;
    hasBufferedAttack = false;
    attackState = LIGHT;
    attackHitBox = {0.0f, 0.0f, 0.0f, 0.0f};

    // Reset all round buffs, debuffs, jump counts, and popups back to base values
    moveSpeed = baseMoveSpeed;
    jumpSpeed = baseJumpSpeed;
    jumpMultiplier = 1.0f;
    damageMultiplier = 1.0f;
    bonusDamage = 0;
    jumpsRemaining = maxJumps;
    popupText = nullptr;
    popupFrames = 0;

    poisonTimer = 0.0f;
    poisonTickAccum = 0.0f;
    poisonDps = 0;

    animTick = 0;
    health = maxHealth;
}

const AttackConfig& Fighter::GetActiveAttackConfig() const {
    switch (attackState) {
        case AttackType::HEAVY:   return heavyConfig;
        case AttackType::SPECIAL: return specialConfig;
        case AttackType::LIGHT:   return lightConfig;
        default:                  return lightConfig;
    }
}

void Fighter::OnStartSpecial() {
    if (specialSfx.frameCount > 0) {
        PlaySound(specialSfx);
    }
}

void Fighter::PerformSpecialAttack(int currentFrame, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag) {
    // Default special uses the SpecialMove config; subclasses can override this
    // for long-arm hitboxes, laser beams, sonic stun waves, etc.
    Attack(specialConfig, currentFrame, opponentHitBox, screenShakeFrames, screenShakeMag);
}

void Fighter::OnSpecialHit(int damageDealt) {
    (void)damageDealt;
    // Subclasses can override (e.g., life steal: Heal(damageDealt / 2))
}

void Fighter::OnWinRound() {
    isRoundWinner = true;
    victoryDone = false;
    attacking = false;
    isBlocking = false;
    vel.x = 0.0f;
    mstate = IDLE;
    animTick = 0;

    if (victorySfx.frameCount > 0) {
        PlaySound(victorySfx);
    }
}

void Fighter::UpdateVictory(float dt, float floorY, float stageLeft, float stageRight) {
    // Default winner behavior: finish falling to ground and hold idle victory pose
    ApplyPhysicsAndBounds(dt, floorY, stageLeft, stageRight, true);
    mstate = IDLE;
    victoryDone = true;
}

void Fighter::DrawVictory() {
    Draw();
}

void Fighter::ApplyPhysicsAndBounds(float dt, float floorY, float stageLeft, float stageRight, bool dampenHorizontal) {
    vel.y += gravity * dt;
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;

    if (dampenHorizontal) {
        vel.x *= (onGround ? 0.82f : 0.96f);
        if (std::abs(vel.x) < 5.0f) vel.x = 0.0f;
    }

    float bottomY = pos.y + size.y;
    if (bottomY >= floorY) {
        pos.y = floorY - size.y;
        vel.y = 0.0f;
        onGround = true;
        jumpsRemaining = maxJumps;
    } else {
        onGround = false;
    }

    if (pos.x < stageLeft) {
        pos.x = stageLeft;
        vel.x = 0.0f;
    } else if (pos.x + size.x > stageRight) {
        pos.x = stageRight - size.x;
        vel.x = 0.0f;
    }
}

void Fighter::HandleGroundAndAirMovement() {
    switch (mstate) {
        case WALK: {
            float moveDir = 0.0f;
            if (IsKeyDown(controls.leftKey))  moveDir -= 1.0f;
            if (IsKeyDown(controls.rightKey)) moveDir += 1.0f;
            vel.x = moveDir * moveSpeed;

            if (IsKeyPressed(controls.jumpKey) && onGround && jumpsRemaining > 0) { // CHANGED: Use IsKeyPressed + check jumpsRemaining
                vel.y = -(jumpSpeed * jumpMultiplier);
                jumpsRemaining--; // CHANGED: Consume one jump on ground jump
                onGround = false;
                mstate = MobileState::JUMP;
            } else if (vel.x == 0.0f && onGround) {
                mstate = MobileState::IDLE;
            }
            break;
        }
        case IDLE: {
            vel.x = 0.0f;
            if (IsKeyDown(controls.leftKey) || IsKeyDown(controls.rightKey)) {
                mstate = MobileState::WALK;
            } else if (IsKeyPressed(controls.jumpKey) && onGround && jumpsRemaining > 0) {
                vel.y = -(jumpSpeed * jumpMultiplier);
                jumpsRemaining--;
                onGround = false;
                mstate = MobileState::JUMP;
            }
            break;
        }
        case JUMP: {
            float moveDir = 0.0f;
            if (IsKeyDown(controls.leftKey))  moveDir -= 1.0f;
            if (IsKeyDown(controls.rightKey)) moveDir += 1.0f;
            vel.x = moveDir * moveSpeed;

            if (!onGround && IsKeyPressed(controls.jumpKey) && jumpsRemaining > 0) {
                vel.y = -(jumpSpeed * jumpMultiplier);
                jumpsRemaining--;
            }

            if (onGround && vel.x == 0.0f) {
                mstate = MobileState::IDLE;
            } else if (onGround) {
                mstate = MobileState::WALK;
            }
            break;
        }
    }
}

void Fighter::Attack(const AttackConfig& config, int currentFrame, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag) {
    if (config.attackType == AttackType::SPECIAL && !special) return;

    float hitX = (side == 1)
        ? (config.hitBoxOffset.x + pos.x + size.x)
        : (pos.x - config.hitboxDimentions.x - config.hitBoxOffset.x);
    float hitY = config.hitBoxOffset.y + pos.y;
    attackHitBox = {hitX, hitY, config.hitboxDimentions.x, config.hitboxDimentions.y};

    if (currentFrame >= config.attackFramesStart && currentFrame <= config.attackFramesEnd) {
        if (opponetRefrence != nullptr && CheckCollisionRecs(attackHitBox, opponentHitBox)) {
            if (!hasLandedhit) {
                hasLandedhit = true;

                bool willBlock = opponetRefrence->isBlocking && opponetRefrence->onGround;
                float impulseX = side * config.knockbackSpeed;
                int rawDamage = static_cast<int>(std::round(config.attackDamage * damageMultiplier)) + bonusDamage;
                int finalDamage = std::max(1, rawDamage);
                opponetRefrence->TakeDamage(finalDamage, impulseX, willBlock);

                if (!willBlock && config.attackType == AttackType::SPECIAL) {
                    OnSpecialHit(config.attackDamage);
                }

                // Hitstop & screen shake on connect
                hitstopFrames = std::max(hitstopFrames, config.hitstopFrames);
                opponetRefrence->hitstopFrames = std::max(opponetRefrence->hitstopFrames, config.hitstopFrames);

                if (config.shakeMagnitude > 0.0f) {
                    screenShakeFrames = std::max(screenShakeFrames, config.hitstopFrames + 2);
                    screenShakeMag = std::max(screenShakeMag, config.shakeMagnitude);
                }
            }
        }
    } else {
        HandleGroundAndAirMovement();
    }
}

void Fighter::Update(float dt, float floorY, float stageLeft, float stageRight, float opponentCenterX, Rectangle opponentHitBox, int& screenShakeFrames, float& screenShakeMag) {
    if (isDead) {
        ApplyPhysicsAndBounds(dt, floorY, stageLeft, stageRight, true);
        return;
    }

    if (poisonTimer > 0.0f) {
        poisonTimer -= dt;
        poisonTickAccum += dt;

        if (poisonTickAccum >= 1.0f) {
            poisonTickAccum -= 1.0f;
            health = std::max(0, health - poisonDps);
            if (health <= 0) {
                isDead = true;
                return;
            }
        }
    }


    //yes everything counts down exept anim frames confusing but im the onoy one here so
    // 1. Freeze fighter during hitstop frames
    if (hitstopFrames > 0) {
        hitstopFrames--;
        return;
    }

    animTick++;

    if (popupFrames > 0) {
            popupFrames--;
            if (popupFrames <= 0) {
                popupText = nullptr; //Reset popupText pointer
            }
    }

    // 2. Handle stun state (e.g., from sonic stun special)
    if (stunFrames > 0) {
        stunFrames--;
        attacking = false;
        isBlocking = false;
        blockImpactPose = false;
        mstate = IDLE;
        ApplyPhysicsAndBounds(dt, floorY, stageLeft, stageRight, true);
        return;
    }

    // 3. Update 5-frame input buffer countdown and capture new presses
    if (hasBufferedAttack) {
        bufferedAttackFrames--;
        if (bufferedAttackFrames <= 0) {
            hasBufferedAttack = false;
        }
    }

    AttackType pressedType = LIGHT;
    if (TryGetPressedAttack(controls, special, pressedType)) {
        if (attacking || isBlocking) {
            bufferedAttackType = pressedType;
            bufferedAttackFrames = 5;
            hasBufferedAttack = true;
        } else {
            attacking = true;
            animTick = 0;
            prevMState = mstate;
            hasLandedhit = false;
            attackState = pressedType;
            attackFrames = 0;
            if (pressedType == AttackType::SPECIAL) {
                OnStartSpecial();
            }
        }
    }

    // 4. Blocking stance (exclusive with attacking and walking)
    bool wantsBlock = !attacking && onGround && IsKeyDown(controls.blockKey);
    if (wantsBlock) {
        if (!isBlocking) {
            animTick = 0;
            blockImpactPose = false;
        }
        isBlocking = true;
        vel.x = 0.0f;
        mstate = MobileState::IDLE;
    } else {
        isBlocking = false;
        blockImpactPose = false;
    }

    // 5. Consume buffered attack as soon as fighter is free
    if (!attacking && !isBlocking && hasBufferedAttack) {
        hasBufferedAttack = false;
        bufferedAttackFrames = 0;
        attacking = true;
        animTick = 0;
        prevMState = mstate;
        hasLandedhit = false;
        attackState = bufferedAttackType;
        attackFrames = 0;
        if (bufferedAttackType == AttackType::SPECIAL) {
            OnStartSpecial();
        }
    }

    // 6. Run active attack or movement
    if (attacking) {
        attackFrames++;
        ApplyPhysicsAndBounds(dt, floorY, stageLeft, stageRight, true);

        const AttackConfig& activeCfg = GetActiveAttackConfig();//tot framws

        switch (attackState) {
            case AttackType::LIGHT:
                Attack(lightConfig, attackFrames, opponentHitBox, screenShakeFrames, screenShakeMag);
                break;
            case AttackType::HEAVY:
                Attack(heavyConfig, attackFrames, opponentHitBox, screenShakeFrames, screenShakeMag);
                break;
            case AttackType::SPECIAL:
                if (special) {
                    PerformSpecialAttack(attackFrames, opponentHitBox, screenShakeFrames, screenShakeMag);
                } else {
                    attackFrames = activeCfg.totalFrames;
                }
                break;
            default:
                break;
        }

        if (attackFrames >= activeCfg.totalFrames) {
            if (attackState == AttackType::SPECIAL) special = false;
            attacking = false;
            mstate = prevMState;
        }
    } else {
        if (!isBlocking) {
            HandleGroundAndAirMovement();
        }
        ApplyPhysicsAndBounds(dt, floorY, stageLeft, stageRight, false);
    }

    // 7. Face opponent when grounded and not mid-attack
    if (onGround && !attacking) {
        float myCenterX = pos.x + size.x * 0.5f;
        if (myCenterX > opponentCenterX + 4.0f) {
            side = -1;
        } else if (myCenterX < opponentCenterX - 4.0f) {
            side = 1;
        }
    }
}

void Fighter::Draw() {
    Rectangle body = GetHurtBox();
    Color drawColor = (stunFrames > 0) ? YELLOW : tint;

    const SpriteClip* activeClip = nullptr;
    int col = 0;

    if (attacking) {
        const AttackConfig& cfg = GetActiveAttackConfig();
        switch (attackState) {
            case AttackType::LIGHT:   activeClip = &visuals.light;   break;
            case AttackType::HEAVY:   activeClip = &visuals.heavy;   break;
            case AttackType::SPECIAL: activeClip = &visuals.special; break;
            default:                  activeClip = &visuals.idle;    break;
        }

        int maxColOffset = std::max(0, activeClip->frameCount - 1); //Clamp column offset to clip's available frames
        int phaseOffset = 0; //Determine frame offset by combat phase

        if (attackFrames < cfg.attackFramesStart) {
            phaseOffset = 0; //Startup phase (before active hitbox window)
        } else if (attackFrames <= cfg.attackFramesEnd) {
            phaseOffset = std::min(1, maxColOffset); //Active hitbox phase locked to middle/strike sprite
        } else {
            phaseOffset = std::min(2, maxColOffset); // Recovery phase after active hitbox closes
        }

        col = activeClip->startCol + phaseOffset; //Select sprite column using phase-synced offset
    } else if (isBlocking) {
        activeClip = &visuals.block;
        int frameOffset = (blockImpactPose && activeClip->frameCount > 1) ? 1 : 0;
        col = activeClip->startCol + frameOffset;
    } else if (!onGround || mstate == MobileState::JUMP) {
        activeClip = &visuals.jump;
        if (vel.y < 0.0f || activeClip->frameCount <= 1) {
            col = activeClip->startCol + 0;
        } else {
            col = activeClip->startCol + 1;
        }
    } else if (mstate == MobileState::WALK) {
        activeClip = &visuals.walk;
        int frames = std::max(1, activeClip->frameCount);
        int ticks = std::max(1, activeClip->ticksPerFrame);
        col = activeClip->startCol + ((animTick / ticks) % frames);
    } else {
        activeClip = &visuals.idle;
        int frames = std::max(1, activeClip->frameCount);
        int ticks = std::max(1, activeClip->ticksPerFrame);
        col = activeClip->startCol + ((animTick / ticks) % frames);
    }

    bool drewSprite = false;
    if (activeClip != nullptr && activeClip->sheet != nullptr && activeClip->sheet->id != 0 &&
        visuals.cellWidth > 0 && visuals.cellHeight > 0 && visuals.drawScale > 0.0f) {

        float cellW = (float)visuals.cellWidth;
        float cellH = (float)visuals.cellHeight;
        float srcW = (side == -1) ? -cellW : cellW;

        Rectangle source = {
            col * cellW,
            activeClip->row * cellH,
            srcW,
            cellH
        };

        float destW = cellW * visuals.drawScale;
        float destH = cellH * visuals.drawScale;
        float feetCenterX = pos.x + size.x * 0.5f + visuals.drawOffset.x;
        float feetY = pos.y + size.y + visuals.drawOffset.y;

        Rectangle dest = {
            feetCenterX,
            feetY,
            destW,
            destH
        };
        Vector2 origin = { destW * 0.5f, destH };

        DrawTexturePro(*activeClip->sheet, source, dest, origin, 0.0f, drawColor);
        drewSprite = true;
    }

    if (!drewSprite) {
        DrawRectangleRec(body, drawColor);
        float eyeX = (side == 1) ? (body.x + body.width - 12.0f) : (body.x + 4.0f);
        DrawRectangle((int)eyeX, (int)(body.y + 14.0f), 8, 8, BLACK);
    }

    if (DebugHitBoxActive) {
        DrawRectangleLinesEx(body, 2.0f, GREEN);
        if (attacking) {
            DrawRectangleLinesEx(attackHitBox, 2.0f, RED);
        }
    }
}

Rectangle Fighter::GetHurtBox()  {
    return Rectangle{pos.x, pos.y, size.x, size.y};
}

void Fighter::TakeDamage(int damage, float knockbackImpulseX, bool blocked) {
    if (isDead) return;

    if (blocked) {
        blockImpactPose = true;
        vel.x = knockbackImpulseX * 0.45f;
        if (opponetRefrence != nullptr && opponetRefrence->attacking && opponetRefrence->attackState == AttackType::LIGHT) {
            return;
        }
        int chip = std::max(0, damage - 10);
        health = std::max(0, health - chip);
    } else {
        vel.x = knockbackImpulseX;
        if (!onGround) {
            vel.y = -180.0f;
        }
        health = std::max(0, health - damage);
    }

    if (health <= 0) {
        isDead = true;
    }
}

void Fighter::Heal(int amount) {
    if (isDead || amount <= 0) return;
    health = std::min(maxHealth, health + amount);
}

void Fighter::ApplyStun(int frames) {
    if (isDead || frames <= 0) return;
    stunFrames = std::max(stunFrames, frames);
}
