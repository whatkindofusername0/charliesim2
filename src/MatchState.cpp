#include "MatchState.hpp"

void MatchController::StartMatch(Fighter& p1, Fighter& p2, Vector2 spawn1, Vector2 spawn2) {
    p1Spawn = spawn1;
    p2Spawn = spawn2;

    p1.opponetRefrence = &p2;
    p2.opponetRefrence = &p1;

    p1.ResetForRound(p1Spawn, 1);
    p2.ResetForRound(p2Spawn, -1);

    phase = MatchPhase::FIGHTING;
    winner = nullptr;
    loser = nullptr;
    victoryTimer = 0;
}

void MatchController::Update(Fighter& p1, Fighter& p2, float dt, float floorY, float stageLeft, float stageRight, int& screenShakeFrames, float& screenShakeMag) {
    if (phase == MatchPhase::FIGHTING) {
        float p1CenterX = p1.pos.x + p1.size.x * 0.5f;
        float p2CenterX = p2.pos.x + p2.size.x * 0.5f;

        Rectangle p1HurtBox = p1.GetHurtBox();
        Rectangle p2HurtBox = p2.GetHurtBox();

        p1.Update(dt, floorY, stageLeft, stageRight, p2CenterX, p2HurtBox, screenShakeFrames, screenShakeMag);
        p2.Update(dt, floorY, stageLeft, stageRight, p1CenterX, p1HurtBox, screenShakeFrames, screenShakeMag);

        // Check for KO
        if (p1.isDead || p2.isDead) {
            if (p1.isDead && p2.isDead) {
                // Rare double KO: give edge to whoever has higher health or P1
                winner = (p1.health >= p2.health) ? &p1 : &p2;
                loser  = (winner == &p1) ? &p2 : &p1;
            } else if (p1.isDead) {
                winner = &p2;
                loser  = &p1;
            } else {
                winner = &p1;
                loser  = &p2;
            }

            winner->OnWinRound();
            victoryTimer = 0;
            phase = MatchPhase::VICTORY_SEQUENCE;
        }
    } else if (phase == MatchPhase::VICTORY_SEQUENCE) {
        victoryTimer++;

        // Keep loser physics active so they finish falling to the floor
        if (loser != nullptr) {
            loser->Update(dt, floorY, stageLeft, stageRight, 0.0f, Rectangle{0, 0, 0, 0}, screenShakeFrames, screenShakeMag);
        }

        // Run winner's custom victory routine (e.g., walking over to plant UK flag)
        if (winner != nullptr) {
            winner->UpdateVictory(dt, floorY, stageLeft, stageRight);
            if (winner->victoryDone || victoryTimer >= maxVictoryFrames) {
                phase = MatchPhase::MATCH_OVER;
            }
        } else {
            phase = MatchPhase::MATCH_OVER;
        }
    } else if (phase == MatchPhase::MATCH_OVER) {
        // Keep loser grounded and let winner keep drawing victory state
        if (loser != nullptr) {
            loser->Update(dt, floorY, stageLeft, stageRight, 0.0f, Rectangle{0, 0, 0, 0}, screenShakeFrames, screenShakeMag);
        }
        if (winner != nullptr) {
            winner->UpdateVictory(dt, floorY, stageLeft, stageRight);
        }

        // Press R for an instant rematch
        if (IsKeyPressed(KEY_R)) {
            screenShakeFrames = 0;
            screenShakeMag = 0.0f;
            StartMatch(p1, p2, p1Spawn, p2Spawn);
        }
    }
}

void MatchController::DrawWorld(Fighter& p1, Fighter& p2) {
    if (phase == MatchPhase::FIGHTING) {
        p1.Draw();
        p2.Draw();
        return;
    }

    // Draw the loser first so the winner walks in front of them during victory sequences
    if (loser != nullptr) {
        loser->Draw();
    }
    if (winner != nullptr) {
        winner->DrawVictory();
    }
}

void MatchController::DrawHUD(int screenWidth, int screenHeight) {
    if (phase == MatchPhase::FIGHTING) return;

    if (phase == MatchPhase::VICTORY_SEQUENCE) {
        const char* koText = "K.O.!";
        int fontSize = 64;
        int textW = MeasureText(koText, fontSize);
        DrawText(koText, (screenWidth - textW) / 2, screenHeight / 4, fontSize, GOLD);
    } else if (phase == MatchPhase::MATCH_OVER) {
        const char* winText = (winner != nullptr && winner->id == 1) ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
        int winSize = 54;
        int winW = MeasureText(winText, winSize);
        DrawText(winText, (screenWidth - winW) / 2, screenHeight / 4, winSize, GOLD);


        const char* subText = "Press [R] for Rematch   |   Press [M] for Character Select";
        int subSize = 22;
        int subW = MeasureText(subText, subSize);
        DrawText(subText, (screenWidth - subW) / 2, screenHeight / 4 + 70, subSize, RAYWHITE);
    }
}
