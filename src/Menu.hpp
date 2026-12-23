#pragma once

#include <vector>
#include <raylib.h>
#include "Roster.hpp"

Font LoadGameFontWithGreek(const char* ttfPath, int fontSize);

struct CharacterSelectMenu {
    int p1Index = 0;
    int p2Index = 0;
    bool p1Ready = false;
    bool p2Ready = false;
    int previewTick = 0;
    Font font = GetFontDefault();

    void Reset();
    bool Update(const std::vector<FighterProfile>& roster);
    void Draw(const std::vector<FighterProfile>& roster, int screenWidth, int screenHeight) const;
};
