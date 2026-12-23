#include "Roster.hpp"
#include "Fighters.hpp"

//TODO: - animation ideas
//          cena needs a crown

std::vector<FighterProfile> BuildCharacterRoster() {
    std::vector<FighterProfile> roster;

    // 1. Cena, knife, flag, double jump
    roster.push_back({
        "CENA",
        "King Johnty III",
        "About: Johnty/Cena (King Johnty III, call him this in person or be executed) is a super nimble, fast english muffin who carries a knife(for cultrural and religous reasons), and is a concernanly pround citezen of the UK",
        "Passive: Double Jump",
        "Light [F/J]: Quick Jab (7 DMG)",
        "Heavy [G/K]: Right Hook (15 DMG)",
        "Special [H/L]: Shank (40 DMG)",
        110,
        430.0f,
        720.0f,
        "assets/audio/cenaSpecial.wav",
        "assets/audio/cenaSpecial.wav",
        "assets/sprites/cenaMovement.png",
        "assets/sprites/cenaAttacks.png",
        "assets/sprites/previewCena.png",
        SKYBLUE,
        {}, {}, {}, {}, {},
        []() { return std::make_unique<CenaFighter>(); }
    });

    // 2 Hugo Heavy Brawler / Giga Impact
    roster.push_back({
        "HUGO",
        "OUTPUT >> TANK",
        "About: HUGO(all caps) may not be the fastest nor the most intrestingly animated nor the easiest to play nor the best at doging nor blocking nor jump very high but he hits like a fucking truck",
        "Passive: Heavy Hitter",
        "Light [F/J]: Iron golem thing (18 DMG)",
        "Heavy [G/K]: Head Butt (35 DMG)",
        "Special [H/L]: Giga Impact (70DMG)",
        200,
        160.0f,
        550.0f,
        "assets/audio/hugoSpecial.wav",
        "assets/audio/cenaSpecial.wav",
        "assets/sprites/hugoMovement.png",
        "assets/sprites/hugoAttacks.png",
        "assets/sprites/hugoPreview.png",
        GREEN,
        {}, {}, {}, {}, {},
        []() { return std::make_unique<HugoFighter>(); }
    });

    // 3. yiayia granny, low health and speed insane special with long stick
    roster.push_back({
        "Γιαγιά",
        "Θα φας ξύλο mf",
        "About: An aggresive greek lady who takes discipline (of Σκατόπαιδο) very very seriously, she is a bit more fragile than the others with less , well alot less dps, but dont get on her bad side trust me...",
        "Passive: Sleeper Build",
        "Light [F/J]: Poke (3 DMG)",
        "Heavy [G/K]: Nut Cracker (20 DMG)",
        "Special [H/L]: Σκατόπαιδο (? DMG)",
        75,
        220.0f,
        595.0f,
        "assets/audio/giagiaSpecial.wav",
        "assets/audio/cenaSpecial.wav",
        "assets/sprites/giagiaMovement.png",
        "assets/sprites/giagiaAttacks.png",
        "assets/sprites/giagiaPreview.png",

        PURPLE,
        {}, {}, {}, {}, {},
        []() { return std::make_unique<GiagiaFighter>(); }
    });

    // 4.russie fish slap == poison/hex
    roster.push_back({
        "Nkoma Russie",
        "Laka Oan",
        "About: A very serious fisherman that enjoys showing off his best catch of the day as a 50kg poisson progned bassball bat.",
        "Passive: Can buff himself",
        "Light [F/J]: Jab (7 DMG)",
        "Heavy [G/K]: Cross (12 DMG)",
        "Special [H/L]: Fish Slap (+10 DMG Buff, -10% Foe Speed, -10% Foe Damage and 40DMG)",
        110,
        300.0f,
        620.0f,
        "assets/audio/russieSpecial.wav",
        "assets/audio/cenaSpecial.wav",
        "assets/sprites/russieMovement.png",
        "assets/sprites/russieAttacks.png",
        "assets/sprites/russiePreview.png",
        MAROON,
        {}, {}, {}, {}, {},
        []() { return std::make_unique<RussieFighter>(); }
    });

    // 6. emma, spell caster buffs and debufs
    roster.push_back({
        "Emma",
        "Mage Type",
        "About: I mean look at that sprite, disney needs to hire me, Emma takes me for nice Yo Chi so she gets nice sprite. Um ya shes def the most op prbly cause of the long tiger nails and stuff im kinda getting lazy with the desciptions its like 00:00 or at least feels like it",
        "Passive: got the best sprite",
        "Light [F/J]: Jab (10 DMG)",
        "Heavy [G/K]: Upper Cut (25 DMG)",
        "Special [H/L]: Inductive ADHD(+10DMG, +50%Sped, +50Health, gains abiolity to double jump, ++jumpspeed, -50% Foe Damage, -30% Foe Speed, move itself does no (immediate) damage)",
        100,
        300.0f,
        620.0f,
        "assets/audio/emmaSpecial.wav",
        "assets/audio/cenaSpecial.wav",
        "assets/sprites/emmaMovement.png",
        "assets/sprites/emmaAttacks.png",
        "assets/sprites/emmaPreview.png",
        GOLD,
        {}, {}, {}, {}, {},
        []() { return std::make_unique<EmmaFighter>(); }
    });

    return roster;
}

void LoadRosterTextures(std::vector<FighterProfile>& roster) {
    for (auto& entry : roster) {
        if (!entry.moveSheetPath.empty() && FileExists(entry.moveSheetPath.c_str())) {
            entry.moveSheet = LoadTexture(entry.moveSheetPath.c_str());
            SetTextureFilter(entry.moveSheet, TEXTURE_FILTER_POINT);
        }
        if (!entry.attackSheetPath.empty() && FileExists(entry.attackSheetPath.c_str())) {
            entry.attackSheet = LoadTexture(entry.attackSheetPath.c_str());
            SetTextureFilter(entry.attackSheet, TEXTURE_FILTER_POINT);
        }
        if (!entry.specialSfxPath.empty() && FileExists(entry.specialSfxPath.c_str())) { //Load special SFX if file exists
                    entry.specialSfx = LoadSound(entry.specialSfxPath.c_str());
        }
        if (!entry.previewSheetPath.empty() && FileExists(entry.previewSheetPath.c_str())) { // ADDED: load static preview
                    entry.previewTexture = LoadTexture(entry.previewSheetPath.c_str());
                    SetTextureFilter(entry.previewTexture, TEXTURE_FILTER_POINT);       //keep 32x32 crisp
        }
        if (!entry.victorySfxPath.empty() && FileExists(entry.victorySfxPath.c_str())) {
            entry.victorySfx = LoadSound(entry.victorySfxPath.c_str());
        }
    }
}

void UnloadRosterTextures(std::vector<FighterProfile>& roster) {
    for (auto& entry : roster) {
        if (entry.moveSheet.id != 0) {
            UnloadTexture(entry.moveSheet);
            entry.moveSheet = {};
        }
        if (entry.attackSheet.id != 0) {
            UnloadTexture(entry.attackSheet);
            entry.attackSheet = {};
        }
        if (entry.specialSfx.frameCount > 0) { // Free loaded special SFX on exit
                    UnloadSound(entry.specialSfx);
                    entry.specialSfx = {};
        }
        if (entry.previewTexture.id != 0) { // ADDED: free preview texture on exit
                    UnloadTexture(entry.previewTexture);
                    entry.previewTexture = {};
        }
        if(entry.victorySfx.frameCount > 0){
            UnloadSound(entry.victorySfx);
            entry.victorySfx = {};
        }
    }
}

void ApplyProfileVisuals(Fighter& fighter, const FighterProfile& profile) {
    fighter.visuals.moveSheet = profile.moveSheet;
    fighter.visuals.attackSheet = profile.attackSheet;

    fighter.maxHealth = profile.maxHealth;
    fighter.health = profile.maxHealth;
    fighter.baseMoveSpeed = profile.baseMoveSpeed;
    fighter.moveSpeed = profile.baseMoveSpeed;
    fighter.specialSfx = profile.specialSfx; //Wire roster special SFX to the fighter instance
    fighter.victorySfx = profile.victorySfx;

    ConfigureStandardClips(fighter);

    fighter.tint = (profile.moveSheet.id != 0) ? RAYWHITE : profile.fallbackColor;
}
