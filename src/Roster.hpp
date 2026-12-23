#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <raylib.h>
#include "Fighter.hpp"

struct FighterProfile {
    std::string name;
    std::string title;
    std::string bioDesc;
    std::string passiveDesc;
    std::string lightDesc;
    std::string heavyDesc;
    std::string specialDesc;

    int maxHealth = 100;
    float baseMoveSpeed = 300.0f;
    float jumpSpeed = 620.0f;

    std::string specialSfxPath;
    std::string victorySfxPath;
    std::string moveSheetPath;
    std::string attackSheetPath;
    std::string previewSheetPath;
    Color fallbackColor = RAYWHITE;

    Texture2D moveSheet{};
    Texture2D attackSheet{};
    Sound specialSfx{};
    Sound victorySfx{};
    Texture2D previewTexture{};

    std::function<std::unique_ptr<Fighter>()> createInstance;
};

std::vector<FighterProfile> BuildCharacterRoster();
void LoadRosterTextures(std::vector<FighterProfile>& roster);
void UnloadRosterTextures(std::vector<FighterProfile>& roster);
void ApplyProfileVisuals(Fighter& fighter, const FighterProfile& profile);
