#include "Menu.hpp"
#include <string>

namespace {
    constexpr float kFontSpacing = 1.0f;

    float MeasureTextWidth(Font font, const char* text, int fontSize) {
        if (font.texture.id != 0) {
            return MeasureTextEx(font, text, (float)fontSize, kFontSpacing).x;
        }
        return (float)MeasureText(text, fontSize);
    }

    void DrawTextLine(Font font, const char* text, int x, int y, int fontSize, Color color) {
        if (font.texture.id != 0) {
            DrawTextEx(font, text, {(float)x, (float)y}, (float)fontSize, kFontSpacing, color);
        } else {
            DrawText(text, x, y, fontSize, color);
        }
    }

    void DrawWrappedText(Font font, const char* text, int x, int y, int maxWidth, int fontSize, Color color) {
        std::string str(text);
        std::string line;
        std::string word;
        int curY = y;

        for (size_t i = 0; i <= str.size(); ++i) {
            if (i == str.size() || str[i] == ' ') {
                std::string candidate = line.empty() ? word : (line + " " + word);
                if (MeasureTextWidth(font, candidate.c_str(), fontSize) > (float)maxWidth && !line.empty()) {
                    DrawTextLine(font, line.c_str(), x, curY, fontSize, color);
                    curY += fontSize + 4;
                    line = word;
                } else {
                    line = candidate;
                }
                word.clear();
            } else {
                word += str[i];
            }
        }
        if (!line.empty()) {
            DrawTextLine(font, line.c_str(), x, curY, fontSize, color);
        }
    }

    void DrawPlayerCard(Font font, const FighterProfile& profile, Rectangle card, int playerNum, bool isReady, Color accentColor) {
        DrawRectangleRec(card, Color{28, 32, 44, 255});
        DrawRectangleLinesEx(card, isReady ? 4.0f : 2.0f, isReady ? GREEN : accentColor);

        int pad = 20;
        int innerW = (int)card.width - pad * 2;
        int x = (int)card.x + pad;
        int y = (int)card.y + pad;

        const char* header = (playerNum == 1) ? "PLAYER 1  [A / D]" : "PLAYER 2  [LEFT / RIGHT]";
        DrawTextLine(font, header, x, y, 18, accentColor);
        y += 30;

        // Character portrait box
        Rectangle portraitBox = {(float)x, (float)y, 120.0f, 120.0f};
        DrawRectangleRec(portraitBox, Color{18, 20, 28, 255});
        DrawRectangleLinesEx(portraitBox, 2.0f, GRAY);

        if (profile.previewTexture.id != 0) { //draw standalone 32x32 preview instead of animated moveSheet
                    float srcW = (playerNum == 2) ? -(float)profile.previewTexture.width : (float)profile.previewTexture.width; //flip P2 portrait to face center
                    Rectangle src = {0.0f, 0.0f, srcW, (float)profile.previewTexture.height}; //full 32x32 frame
                    Rectangle dst = {portraitBox.x + 12.0f, portraitBox.y + 12.0f, 96.0f, 96.0f};
                    DrawTexturePro(profile.previewTexture, src, dst, {0.0f, 0.0f}, 0.0f, RAYWHITE); // draw static preview
                } else {
                    DrawRectangle((int)portraitBox.x + 35, (int)portraitBox.y + 20, 50, 85, profile.fallbackColor);
                }//for single frame

        // Name & title beside portrait
        int infoX = x + 138;
        DrawTextLine(font, profile.name.c_str(), infoX, y + 8, 30, RAYWHITE);
        DrawWrappedText(font, profile.title.c_str(), infoX, y + 44, innerW - 138, 17, LIGHTGRAY);
        DrawTextLine(font, isReady ? "STATUS: READY" : "STATUS: SELECTING...", infoX, y + 90, 17, isReady ? GREEN : YELLOW);

        const char* statLine = TextFormat("HP: %d   |   SPD: %.0f   |   JMP: %.0f", profile.maxHealth, profile.baseMoveSpeed, profile.jumpSpeed);
        DrawTextLine(font, statLine, infoX, y + 104, 16, SKYBLUE);

        y += 132;
        DrawLine(x, y, x + innerW, y, DARKGRAY);
        y += 10;

        // Bio + move & passive descriptions
        DrawWrappedText(font, profile.bioDesc.c_str(),     x, y, innerW, 16, LIGHTGRAY);
        y += 100;
        DrawWrappedText(font, profile.passiveDesc.c_str(), x, y, innerW, 16, SKYBLUE);
        y += 20;
        DrawWrappedText(font, profile.lightDesc.c_str(),   x, y, innerW, 16, RAYWHITE);
        y += 20;
        DrawWrappedText(font, profile.heavyDesc.c_str(),   x, y, innerW, 16, RAYWHITE);
        y += 20;
        DrawWrappedText(font, profile.specialDesc.c_str(), x, y, innerW, 16, GOLD);

        // Lock-in controls footer
        const char* lockHint = (playerNum == 1)
            ? (isReady ? "Press [S] to Change" : "Press [F] to Lock In")
            : (isReady ? "Press [DOWN] to Change" : "Press [J] to Lock In");
        DrawTextLine(font, lockHint, x, (int)(card.y + card.height - 32), 18, isReady ? GREEN : LIGHTGRAY);
    }
}

Font LoadGameFontWithGreek(const char* ttfPath, int fontSize) {
    std::vector<int> codepoints;
    codepoints.reserve(1024);

    for (int cp = 32; cp <= 126; ++cp) {
        codepoints.push_back(cp);
    }
    for (int cp = 0x0370; cp <= 0x03FF; ++cp) {
        codepoints.push_back(cp);
    }
    for (int cp = 0x1F00; cp <= 0x1FFF; ++cp) {
        codepoints.push_back(cp);
    }

    if (ttfPath != nullptr && ttfPath[0] != '\0' && FileExists(ttfPath)) {
        Font loaded = LoadFontEx(ttfPath, fontSize, codepoints.data(), (int)codepoints.size());
        SetTextureFilter(loaded.texture, TEXTURE_FILTER_BILINEAR);
        return loaded;
    }

    Font fallback = LoadFontEx(nullptr, fontSize, codepoints.data(), (int)codepoints.size());
    SetTextureFilter(fallback.texture, TEXTURE_FILTER_POINT);
    return fallback;
}

void CharacterSelectMenu::Reset() {
    p1Ready = false;
    p2Ready = false;
    previewTick = 0;
}

bool CharacterSelectMenu::Update(const std::vector<FighterProfile>& roster) {
    if (roster.empty()) return false;
    previewTick++;

    int count = (int)roster.size();

    if (!p1Ready) {
        if (IsKeyPressed(KEY_A)) p1Index = (p1Index - 1 + count) % count;
        if (IsKeyPressed(KEY_D)) p1Index = (p1Index + 1) % count;
        if (IsKeyPressed(KEY_F)) p1Ready = true;
    } else if (IsKeyPressed(KEY_S)) {
        p1Ready = false;
    }

    if (!p2Ready) {
        if (IsKeyPressed(KEY_LEFT))  p2Index = (p2Index - 1 + count) % count;
        if (IsKeyPressed(KEY_RIGHT)) p2Index = (p2Index + 1) % count;
        if (IsKeyPressed(KEY_J))     p2Ready = true;
    } else if (IsKeyPressed(KEY_DOWN)) {
        p2Ready = false;
    }

    if (p1Ready && p2Ready && (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER))) {
        return true;
    }
    return false;
}

void CharacterSelectMenu::Draw(const std::vector<FighterProfile>& roster, int screenWidth, int screenHeight) const {
    if (roster.empty()) return;

    const char* title = "Travlos Sim v1.0";
    int titleSize = 40;
    int titleX = (screenWidth - (int)MeasureTextWidth(font, title, titleSize)) / 2;
    DrawTextLine(font, title, titleX, 24, titleSize, RAYWHITE);

    // Top roster strip showing all available slots
    int slotW = 140;
    int slotH = 42;
    int gap = 12;
    int totalW = (int)roster.size() * slotW + ((int)roster.size() - 1) * gap;
    int startX = (screenWidth - totalW) / 2;
    int stripY = 82;

    for (int i = 0; i < (int)roster.size(); ++i) {
        Rectangle box = {(float)(startX + i * (slotW + gap)), (float)stripY, (float)slotW, (float)slotH};
        DrawRectangleRec(box, Color{32, 36, 50, 255});
        DrawRectangleLinesEx(box, 2.0f, GRAY);

        if (i == p1Index) {
            DrawRectangleLinesEx({box.x - 3, box.y - 3, box.width + 6, box.height + 6}, 2.0f, SKYBLUE);
            DrawTextLine(font, "P1", (int)box.x + 6, (int)box.y - 18, 14, SKYBLUE);
        }
        if (i == p2Index) {
            DrawRectangleLinesEx({box.x - 6, box.y - 6, box.width + 12, box.height + 12}, 2.0f, ORANGE);
            DrawTextLine(font, "P2", (int)box.x + slotW - 24, (int)box.y - 18, 14, ORANGE);
        }

        int nameW = (int)MeasureTextWidth(font, roster[i].name.c_str(), 18);
        DrawTextLine(font, roster[i].name.c_str(), (int)box.x + (slotW - nameW) / 2, (int)box.y + 11, 18, RAYWHITE);
    }

    // Side-by-side P1 and P2 detail cards
    float cardW = 460.0f;
    float cardH = 460.0f;
    float cardY = 145.0f;
    Rectangle p1Card = {60.0f, cardY, cardW, cardH};
    Rectangle p2Card = {(float)screenWidth - 60.0f - cardW, cardY, cardW, cardH};

    DrawPlayerCard(font, roster[p1Index], p1Card, 1, p1Ready, SKYBLUE);
    DrawPlayerCard(font, roster[p2Index], p2Card, 2, p2Ready, ORANGE);

    // Bottom prompt
    if (p1Ready && p2Ready) {
        const char* startPrompt = "Oans are ready, press space or enter to begin...";
        int pSize = 26;
        int pX = (screenWidth - (int)MeasureTextWidth(font, startPrompt, pSize)) / 2;
        DrawTextLine(font, startPrompt, pX, screenHeight - 55, pSize, GREEN);
    } else {
        const char* waitPrompt = "Credits: Xander, Raph and Alex stevenson .... Merry Chrismass :)";
        int wSize = 20;
        int wX = (screenWidth - (int)MeasureTextWidth(font, waitPrompt, wSize)) / 2;
        DrawTextLine(font, waitPrompt, wX, screenHeight - 50, wSize, LIGHTGRAY);
    }
}
