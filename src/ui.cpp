#include "ui.h"
#include <rlgl.h>
#include <cmath>

namespace {

const Color COL_BG_TOP        = {245, 247, 250, 255};
const Color COL_BG_BOTTOM     = {255, 255, 255, 255};
const Color COL_INK           = {30, 35, 45, 255};
const Color COL_MUTED         = {110, 118, 132, 255};
const Color COL_BORDER        = {34, 40, 49, 255};
const Color COL_BORDER_SOFT   = {205, 212, 222, 255};
const Color COL_BAR_TRACK     = {226, 232, 240, 255};

const Color COL_FINANCE       = {16, 163, 127, 255};
const Color COL_HEALTH        = {46, 184, 92, 255};
const Color COL_HAPPY         = {245, 166, 35, 255};
const Color COL_ACADEMIC      = {52, 120, 246, 255};
const Color COL_DANGER        = {220, 53, 69, 255};
const Color COL_WARNING       = {217, 119, 6, 255};

const Color COL_CARD_BG       = {250, 251, 253, 255};
const Color COL_CARD_HOVER    = {235, 243, 255, 255};
const Color COL_CARD_DISABLED = {243, 245, 248, 255};

float Clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

float ClampRange(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

float LerpFloat(float a, float b, float t) {
    return a + (b - a) * Clamp01(t);
}

void DrawRotatedSkyGradient(Vector2 center, float halfExtent, float sunAngleDeg) {
    float rad = DEG2RAD * sunAngleDeg;
    Vector2 sunDir = {cosf(rad), sinf(rad)};
    Vector2 perpDir = {-sinf(rad), cosf(rad)};

    struct SkyStop {
        float pos;
        Color col;
    };

    const SkyStop stops[5] = {
        {-halfExtent, {22, 26, 40, 255}},       // Deep night
        {-24.0f,      {74, 54, 112, 255}},      // Twilight purple
        {  4.0f,      {246, 168, 104, 255}},    // Dawn / dusk golden peach
        { 46.0f,      {104, 168, 245, 255}},    // Horizon sky blue
        { halfExtent, {59, 114, 232, 255}}      // Midday blue
    };

    rlBegin(RL_TRIANGLES);
        for (int i = 0; i < 4; i++) {
            float s0 = stops[i].pos;
            float s1 = stops[i + 1].pos;
            Color c0 = stops[i].col;
            Color c1 = stops[i + 1].col;

            Vector2 p00 = {center.x + sunDir.x * s0 - perpDir.x * halfExtent,
                           center.y + sunDir.y * s0 - perpDir.y * halfExtent};
            Vector2 p01 = {center.x + sunDir.x * s0 + perpDir.x * halfExtent,
                           center.y + sunDir.y * s0 + perpDir.y * halfExtent};
            Vector2 p10 = {center.x + sunDir.x * s1 - perpDir.x * halfExtent,
                           center.y + sunDir.y * s1 - perpDir.y * halfExtent};
            Vector2 p11 = {center.x + sunDir.x * s1 + perpDir.x * halfExtent,
                           center.y + sunDir.y * s1 + perpDir.y * halfExtent};

            // Triangle 1: p00 -> p01 -> p11
            rlColor4ub(c0.r, c0.g, c0.b, c0.a);
            rlVertex2f(p00.x, p00.y);
            rlVertex2f(p01.x, p01.y);
            rlColor4ub(c1.r, c1.g, c1.b, c1.a);
            rlVertex2f(p11.x, p11.y);

            // Triangle 2: p00 -> p11 -> p10
            rlColor4ub(c0.r, c0.g, c0.b, c0.a);
            rlVertex2f(p00.x, p00.y);
            rlColor4ub(c1.r, c1.g, c1.b, c1.a);
            rlVertex2f(p11.x, p11.y);
            rlVertex2f(p10.x, p10.y);
        }
    rlEnd();
}

const char* FindExistingPath(const char* primary, const char* fallback) {
    if (FileExists(primary)) return primary;
    if (FileExists(fallback)) return fallback;
    return nullptr;
}

} // namespace

SimulatorUI::SimulatorUI()
    : dispHealthRatio(1.0f)
    , dispHappyRatio(1.0f)
    , dispAcadRatio(1.0f)
    , dispDialHour(6.0f)
    , lastDay(1)
    , fontRegular{}
    , fontBold{}
    , hasCustomFonts(false)
    , meowlTextures{}
    , hasMeowlTextures{} {
}

void SimulatorUI::LoadResources() {
    const char* regPath = FindExistingPath(
        "font/26.2-Minecraft-Regular.otf",
        "../font/26.2-Minecraft-Regular.otf"
    );
    const char* boldPath = FindExistingPath(
        "font/26.2-Minecraft-Bold.otf",
        "../font/26.2-Minecraft-Bold.otf"
    );

    if (regPath != nullptr) {
        fontRegular = LoadFontEx(regPath, 48, nullptr, 0);
        if (fontRegular.texture.id != 0) {
            SetTextureFilter(fontRegular.texture, TEXTURE_FILTER_BILINEAR);
            hasCustomFonts = true;
        }
    }
    if (boldPath != nullptr) {
        fontBold = LoadFontEx(boldPath, 48, nullptr, 0);
        if (fontBold.texture.id != 0) {
            SetTextureFilter(fontBold.texture, TEXTURE_FILTER_BILINEAR);
        }
    }

    if (!hasCustomFonts) {
        fontRegular = GetFontDefault();
        fontBold = GetFontDefault();
    } else if (fontBold.texture.id == 0) {
        fontBold = fontRegular;
    }

    for (int i = 0; i < 5; i++) {
        std::string primary = "assets/meowl_" + std::to_string(i + 1) + ".png";
        std::string fallback = "../assets/meowl_" + std::to_string(i + 1) + ".png";
        const char* texPath = FindExistingPath(primary.c_str(), fallback.c_str());
        if (texPath != nullptr) {
            meowlTextures[i] = LoadTexture(texPath);
            if (meowlTextures[i].id != 0) {
                SetTextureFilter(meowlTextures[i], TEXTURE_FILTER_POINT);
                hasMeowlTextures[i] = true;
            }
        }
    }
}

void SimulatorUI::UnloadResources() {
    for (int i = 0; i < 5; i++) {
        if (hasMeowlTextures[i] && meowlTextures[i].id != 0) {
            UnloadTexture(meowlTextures[i]);
            hasMeowlTextures[i] = false;
        }
    }
    if (hasCustomFonts) {
        if (fontBold.texture.id != 0 && fontBold.texture.id != fontRegular.texture.id) {
            UnloadFont(fontBold);
        }
        if (fontRegular.texture.id != 0) {
            UnloadFont(fontRegular);
        }
        hasCustomFonts = false;
    }
}

void SimulatorUI::DrawUiText(bool bold, const std::string& text, int x, int y, float fontSize, Color color) const {
    const Font& f = bold ? fontBold : fontRegular;
    DrawTextEx(f, text.c_str(), Vector2{static_cast<float>(x), static_cast<float>(y)}, fontSize, 1.0f, color);
}

int SimulatorUI::MeasureUiText(bool bold, const std::string& text, float fontSize) const {
    const Font& f = bold ? fontBold : fontRegular;
    Vector2 sz = MeasureTextEx(f, text.c_str(), fontSize, 1.0f);
    return static_cast<int>(ceilf(sz.x));
}

float SimulatorUI::GetSplitY() const {
    float h = static_cast<float>(GetScreenHeight());
    return h * 0.56f;
}

Rectangle SimulatorUI::GetBackRect() const {
    float splitY = GetSplitY();
    return Rectangle{32.0f, splitY + 14.0f, 114.0f, 36.0f};
}

Rectangle SimulatorUI::GetFullscreenBtnRect() const {
    float w = static_cast<float>(GetScreenWidth());
    const float clockW = 216.0f;
    const float clockX = w - clockW - 32.0f;
    const float clockBottom = 24.0f + 160.0f;
    return Rectangle{clockX + 12.0f, clockBottom + 8.0f, clockW - 24.0f, 26.0f};
}

Rectangle SimulatorUI::GetChoiceRect(int index) const {
    float w = static_cast<float>(GetScreenWidth());
    float h = static_cast<float>(GetScreenHeight());
    float splitY = GetSplitY();

    const float marginX = 32.0f;
    const float gapX = 24.0f;
    const float gapY = 16.0f;
    const float gridTop = splitY + 64.0f;
    const float gridBottom = h - 22.0f;

    float cardW = (w - marginX * 2.0f - gapX) * 0.5f;
    float cardH = (gridBottom - gridTop - gapY) * 0.5f;
    if (cardH < 72.0f) cardH = 72.0f;

    int col = index / 2;
    int row = index % 2;
    float x = marginX + static_cast<float>(col) * (cardW + gapX);
    float y = gridTop + static_cast<float>(row) * (cardH + gapY);
    return Rectangle{x, y, cardW, cardH};
}

void SimulatorUI::BuildChoiceCards(const LifeSimulator& game, ChoiceCardData cards[4]) const {
    for (int i = 0; i < 4; i++) {
        cards[i] = {false, "", "", "", false};
    }

    GamePhase phase = game.GetPhase();
    if (phase == GamePhase::SLOT_CHOICE) {
        const Activity* choices = game.GetCurrentChoices();
        for (int i = 0; i < 4; i++) {
            cards[i].enabled = true;
            cards[i].title = std::to_string(i + 1) + ". " + choices[i].name;
            cards[i].subtitle = choices[i].infoPoin;

            int freq = game.GetFreqForActivity(choices[i].idOriginal);
            int limit = (choices[i].idOriginal == 13) ? 4 : 3;
            if (freq + 1 >= limit) {
                cards[i].tag = "Sudah " + std::to_string(freq) + "x hari ini: efek +50% berkurang";
                cards[i].warningTag = true;
            } else if (choices[i].idOriginal == 5 && game.IsWeekend()) {
                cards[i].tag = "Akhir Pekan: Bayaran lebih besar!";
                cards[i].warningTag = false;
            }
        }
    } else if (phase == GamePhase::SUBMENU_FOOD) {
        cards[0] = {true, "1. Murah", "Uang: -Rp 8.000 | Health: +8 | Happy: +2 | Acad: -2", "Menu Makan", false};
        cards[1] = {true, "2. Normal", "Uang: -Rp 15.000 | Health: +15 | Happy: +6 | Acad: 0", "Menu Makan", false};
        cards[2] = {true, "3. Mahal", "Uang: -Rp 35.000 | Health: +18 | Happy: +20 | Acad: -3", "Menu Makan", false};
        cards[3] = {false, "-", "Tidak ada pilihan", "", false};
    } else if (phase == GamePhase::SUBMENU_DRINK) {
        cards[0] = {true, "1. Tidak pakai minuman tambahan", "Uang: Rp 0 | Tanpa efek tambahan", "Minuman (Opsional)", false};
        cards[1] = {true, "2. Air Putih", "Uang: -Rp 2.000 | Health: +6", "Minuman (Opsional)", false};
        cards[2] = {true, "3. Es Teh / Kopi", "Uang: -Rp 6.000 | Health: -2 | Happy: +8 | Acad: +3", "Minuman (Opsional)", false};
        cards[3] = {true, "4. Minuman Premium", "Uang: -Rp 18.000 | Health: -5 | Happy: +15", "Minuman (Opsional)", false};
    } else if (phase == GamePhase::GAME_OVER || phase == GamePhase::GAME_WIN) {
        cards[0] = {true, "1. Main Lagi", "Mulai simulasi baru dari Hari Ke-1", "Restart", false};
    }
}

void SimulatorUI::Update(LifeSimulator& game) {
    const Player& p = game.GetPlayer();
    float dt = GetFrameTime();
    float speed = dt * 8.0f;

    float targetHealth = Clamp01(static_cast<float>(p.health) / 100.0f);
    float targetHappy = Clamp01(static_cast<float>(p.happiness) / 100.0f);
    float targetAcad = Clamp01(static_cast<float>(p.academic) / 100.0f);

    dispHealthRatio = LerpFloat(dispHealthRatio, targetHealth, speed);
    dispHappyRatio = LerpFloat(dispHappyRatio, targetHappy, speed);
    dispAcadRatio = LerpFloat(dispAcadRatio, targetAcad, speed);

    int currentDay = game.GetDay();
    float targetHour = 6.0f + static_cast<float>(game.GetSlot() - 1) * 3.0f;
    if (currentDay < lastDay) {
        dispDialHour = targetHour;
    } else if (currentDay > lastDay) {
        dispDialHour -= 24.0f * static_cast<float>(currentDay - lastDay);
    }
    lastDay = currentDay;
    dispDialHour = LerpFloat(dispDialHour, targetHour, dt * 6.0f);

    Vector2 mouse = GetMousePosition();
    bool leftClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    bool altEnter = (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)) && IsKeyPressed(KEY_ENTER);
    if (IsKeyPressed(KEY_F11) || altEnter || (leftClicked && CheckCollisionPointRec(mouse, GetFullscreenBtnRect()))) {
        ToggleBorderlessWindowed();
        return;
    }

    GamePhase phase = game.GetPhase();

    bool canGoBack = (phase == GamePhase::SUBMENU_FOOD || phase == GamePhase::SUBMENU_DRINK);
    if (canGoBack) {
        if ((leftClicked && CheckCollisionPointRec(mouse, GetBackRect())) || IsKeyPressed(KEY_BACKSPACE)) {
            game.GoBack();
            return;
        }
    }

    int picked = -1;
    ChoiceCardData cards[4];
    BuildChoiceCards(game, cards);

    for (int i = 0; i < 4; i++) {
        if (!cards[i].enabled) continue;
        if (leftClicked && CheckCollisionPointRec(mouse, GetChoiceRect(i))) {
            picked = i;
            break;
        }
    }

    if (picked == -1) {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) picked = 0;
        else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) picked = 1;
        else if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) picked = 2;
        else if (IsKeyPressed(KEY_FOUR) || IsKeyPressed(KEY_KP_4)) picked = 3;
        else if ((phase == GamePhase::GAME_OVER || phase == GamePhase::GAME_WIN) &&
                 (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))) {
            picked = 0;
        }
    }

    if (picked < 0 || picked >= 4 || !cards[picked].enabled) return;

    if (phase == GamePhase::SLOT_CHOICE) {
        game.SelectSlotChoice(picked);
    } else if (phase == GamePhase::SUBMENU_FOOD) {
        game.SelectFoodChoice(picked);
    } else if (phase == GamePhase::SUBMENU_DRINK) {
        game.SelectDrinkChoice(picked);
    } else if (phase == GamePhase::GAME_OVER || phase == GamePhase::GAME_WIN) {
        if (picked == 0) game.Reset();
    }
}

void SimulatorUI::DrawSingleBar(int x, int y, int w, int h, float ratio, Color fillColor,
                                const std::string& label, const std::string& valueText) const {
    DrawRectangle(x, y, w, h, COL_BAR_TRACK);
    int fillW = static_cast<int>(static_cast<float>(w) * Clamp01(ratio));
    if (fillW > 0) {
        DrawRectangle(x, y, fillW, h, fillColor);
    }
    DrawRectangleLinesEx(Rectangle{static_cast<float>(x), static_cast<float>(y),
                                   static_cast<float>(w), static_cast<float>(h)},
                         2.0f, COL_BORDER);

    int labelX = x + w + 16;
    int textY = y + (h - 17) / 2;
    DrawUiText(true, label, labelX, textY, 17.0f, COL_INK);

    int maxLabelW = MeasureUiText(true, "Kebahagiaan", 17.0f);
    int valX = labelX + maxLabelW + 16;
    DrawUiText(false, valueText, valX, textY, 17.0f, COL_MUTED);
}

void SimulatorUI::DrawTopStatusBars(const LifeSimulator& game) const {
    const Player& p = game.GetPlayer();
    float screenW = static_cast<float>(GetScreenWidth());

    const int barX = 32;
    const int barW = static_cast<int>(ClampRange(screenW * 0.28f, 260.0f, 420.0f));
    const int barH = 20;
    const int stepY = 32;
    const int startY = 28;

    Color hpCol = (p.health <= 25) ? COL_DANGER : COL_HEALTH;
    Color hapCol = (p.happiness <= 25) ? COL_DANGER : COL_HAPPY;
    Color acaCol = (p.academic <= 25) ? COL_DANGER : COL_ACADEMIC;
    Color finCol = (p.financial <= 250000) ? COL_DANGER : COL_FINANCE;

    DrawSingleBar(barX, startY + stepY * 0, barW, barH, dispHealthRatio, hpCol,
                  "Kesehatan", std::to_string(p.health) + "/100");
    DrawSingleBar(barX, startY + stepY * 1, barW, barH, dispHappyRatio, hapCol,
                  "Kebahagiaan", std::to_string(p.happiness) + "/100");
    DrawSingleBar(barX, startY + stepY * 2, barW, barH, dispAcadRatio, acaCol,
                  "Akademik", std::to_string(p.academic) + "/100");

    // Keuangan ditampilkan sebagai teks saja di akhir daftar stats
    int finY = startY + stepY * 3 + 4;
    std::string finText = "Keuangan : " + LifeSimulator::FormatRupiah(p.financial);
    DrawUiText(true, finText, barX, finY, 19.0f, finCol);
}

void SimulatorUI::DrawTimeWidget(const LifeSimulator& game) const {
    const int boxW = 216;
    const int boxH = 160;
    const int boxX = GetScreenWidth() - boxW - 32;
    const int boxY = 24;

    const Vector2 dialCenter = {static_cast<float>(boxX) + boxW / 2.0f, static_cast<float>(boxY) + 70.0f};
    const float skyRadius = 160.0f;
    const float orbitRadius = 46.0f;

    float sunAngleDeg = 180.0f + (dispDialHour - 6.0f) * 15.0f;
    float moonAngleDeg = sunAngleDeg + 180.0f;

    const Color nightSkyCol = {22, 26, 40, 255};
    const Color sunCol = {255, 224, 32, 255};
    const Color sunGlowCol = {255, 242, 140, 120};
    const Color moonCol = {226, 232, 245, 255};

    BeginScissorMode(boxX, boxY, boxW, boxH);
        DrawRotatedSkyGradient(dialCenter, skyRadius, sunAngleDeg);

        const float starOffsetsDeg[4] = {-42.0f, -18.0f, 22.0f, 48.0f};
        const float starRadii[4] = {44.0f, 30.0f, 36.0f, 50.0f};
        for (int i = 0; i < 4; i++) {
            float rad = DEG2RAD * (moonAngleDeg + starOffsetsDeg[i]);
            float sx = dialCenter.x + cosf(rad) * starRadii[i];
            float sy = dialCenter.y + sinf(rad) * starRadii[i];
            DrawCircle(static_cast<int>(sx), static_cast<int>(sy), 1.5f, Color{240, 244, 255, 220});
        }

        float sunRad = DEG2RAD * sunAngleDeg;
        float sunX = dialCenter.x + cosf(sunRad) * orbitRadius;
        float sunY = dialCenter.y + sinf(sunRad) * orbitRadius;
        DrawCircle(static_cast<int>(sunX), static_cast<int>(sunY), 14.5f, sunGlowCol);
        DrawCircle(static_cast<int>(sunX), static_cast<int>(sunY), 11.0f, sunCol);
        DrawCircleLines(static_cast<int>(sunX), static_cast<int>(sunY), 11.0f, Color{204, 154, 0, 255});

        float moonRad = DEG2RAD * moonAngleDeg;
        float moonX = dialCenter.x + cosf(moonRad) * orbitRadius;
        float moonY = dialCenter.y + sinf(moonRad) * orbitRadius;
        DrawCircle(static_cast<int>(moonX), static_cast<int>(moonY), 9.5f, moonCol);
        DrawCircle(static_cast<int>(moonX + 3.5f), static_cast<int>(moonY - 2.0f), 7.8f, nightSkyCol);

        const float archR = 200.0f;
        const Vector2 archCenter = {dialCenter.x, static_cast<float>(boxY + 66) + archR};
        DrawCircleV(archCenter, archR, COL_BG_BOTTOM);
        DrawRectangle(boxX, boxY + 98, boxW, boxH - 98, COL_BG_BOTTOM);
        DrawRing(archCenter, archR - 1.5f, archR + 0.5f, 225.0f, 315.0f, 48, COL_BORDER);
    EndScissorMode();

    DrawRectangleLinesEx(Rectangle{static_cast<float>(boxX), static_cast<float>(boxY),
                                   static_cast<float>(boxW), static_cast<float>(boxH)},
                         2.0f, COL_BORDER);

    const std::string& clockText = game.GetSlotClockText();
    int clockTextW = MeasureUiText(true, clockText, 15.0f);
    DrawUiText(true, clockText, boxX + (boxW - clockTextW) / 2, boxY + 88, 15.0f, COL_INK);

    std::string dayLine = "Hari " + std::to_string(game.GetDay()) + " / " +
                          std::to_string(LifeSimulator::TOTAL_DAYS);
    int dayW = MeasureUiText(true, dayLine, 15.0f);
    DrawUiText(false, dayLine, boxX + (boxW - dayW) / 2, boxY + 116, 15.0f, COL_INK);

    Rectangle fsRect = GetFullscreenBtnRect();
    bool fsActive = IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE) || IsWindowFullscreen();
    bool fsHover = CheckCollisionPointRec(GetMousePosition(), fsRect);
    std::string fsLabel = fsActive ? "Windowed [F11]" : "Fullscreen [F11]";

    DrawRectangleRec(fsRect, fsHover ? COL_CARD_HOVER : COL_BG_BOTTOM);
    DrawRectangleLinesEx(fsRect, 1.5f, fsHover ? COL_ACADEMIC : COL_BORDER_SOFT);
    int fsW = MeasureUiText(false, fsLabel, 13.0f);
    DrawUiText(false, fsLabel,
               static_cast<int>(fsRect.x + (fsRect.width - fsW) / 2.0f),
               static_cast<int>(fsRect.y + 6.0f),
               13.0f, fsHover ? COL_ACADEMIC : COL_MUTED);
}

void SimulatorUI::DrawCenterStatusText(const LifeSimulator& game) const {
    const int leftX = 32;
    float splitY = GetSplitY();
    float bottomAnchorY = splitY - 18.0f;

    GamePhase phase = game.GetPhase();
    const auto& lines = game.GetFeedbackLines();

    if (phase == GamePhase::GAME_OVER) {
        int lineCount = lines.empty() ? 2 : 3;
        int startY = static_cast<int>(bottomAnchorY) - (lineCount * 30);
        DrawUiText(true, "GAME OVER - SIMULASI BERAKHIR", leftX, startY, 22.0f, COL_DANGER);
        DrawUiText(true, game.GetGameOverReason(), leftX, startY + 34, 18.0f, COL_INK);
        if (!lines.empty()) {
            DrawUiText(false, lines[0], leftX, startY + 64, 15.0f, COL_MUTED);
        }
        return;
    }

    if (phase == GamePhase::GAME_WIN) {
        int startY = static_cast<int>(bottomAnchorY) - 56;
        DrawUiText(true, "SELAMAT! ANDA MENANG!", leftX, startY, 24.0f, COL_FINANCE);
        DrawUiText(false, "Anda berhasil bertahan hidup selama 30 hari sebagai mahasiswa!",
                   leftX, startY + 36, 17.0f, COL_INK);
        return;
    }

    // Deskripsi ditampilkan hanya di awal hari (slot == 1), rata kiri bawah (left-bottom align):
    // Hari ke-1 menampilkan sambutan, Hari ke-2+ mendeskripsikan hari kemarin.
    if (game.GetSlot() != 1 || lines.empty()) return;

    int count = static_cast<int>(lines.size());
    if (count > 3) count = 3;

    const int lineStep = 24;
    const int boldBottomMargin = 10;
    int totalTextH = (count > 1 ? boldBottomMargin : 0) + (count - 1) * lineStep + 18;
    int startY = static_cast<int>(bottomAnchorY) - totalTextH;

    for (int i = 0; i < count; i++) {
        bool bold = (i == 0);
        float fontSize = (i == 0) ? 20.0f : 15.5f;
        Color col = (i == 0) ? COL_INK : COL_MUTED;

        if (lines[i].find("[Penalti") != std::string::npos) {
            col = COL_DANGER;
        } else if (lines[i].find("[Info]") != std::string::npos) {
            col = COL_WARNING;
        } else if (lines[i].find("[Makan Terpenuhi]") != std::string::npos) {
            col = COL_HEALTH;
        } else if (game.GetDay() > 1 && i == 0) {
            col = COL_INK;
        }

        int lineY = startY + i * lineStep + (i > 0 ? boldBottomMargin : 0);
        DrawUiText(bold, lines[i], leftX, lineY, fontSize, col);
    }
}

void SimulatorUI::DrawBottomPanel(const LifeSimulator& game) const {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();
    float splitY = GetSplitY();

    DrawRectangle(0, static_cast<int>(splitY), screenW, screenH - static_cast<int>(splitY), COL_BG_BOTTOM);
    DrawLineEx(Vector2{0.0f, splitY}, Vector2{static_cast<float>(screenW), splitY}, 3.0f, COL_BORDER);

    Vector2 mouse = GetMousePosition();
    GamePhase phase = game.GetPhase();

    // Tombol Back hanya muncul jika masuk ke sub pilihan (SUBMENU_FOOD / SUBMENU_DRINK)
    bool showBack = (phase == GamePhase::SUBMENU_FOOD || phase == GamePhase::SUBMENU_DRINK);
    Rectangle backRect = GetBackRect();
    int hintX = 32;

    if (showBack) {
        bool backHover = CheckCollisionPointRec(mouse, backRect);
        DrawRectangleRec(backRect, backHover ? COL_CARD_HOVER : COL_CARD_BG);
        DrawRectangleLinesEx(backRect, 2.0f, COL_BORDER);
        int backW = MeasureUiText(true, "Back", 16.0f);
        DrawUiText(true, "Back",
                   static_cast<int>(backRect.x + (backRect.width - backW) / 2.0f),
                   static_cast<int>(backRect.y + 10.0f),
                   16.0f, COL_INK);
        hintX = static_cast<int>(backRect.x + backRect.width + 16.0f);
    }

    std::string hintText = "Pilih salah satu aktivitas (klik atau tekan 1-4)";
    if (phase == GamePhase::SUBMENU_FOOD) {
        hintText = "Sub-Menu Makan: Pilih porsi (Back / Backspace)";
    } else if (phase == GamePhase::SUBMENU_DRINK) {
        hintText = "Sub-Menu Minuman: Pilih minuman (Back / Backspace)";
    } else if (phase == GamePhase::GAME_OVER || phase == GamePhase::GAME_WIN) {
        hintText = "Permainan selesai. Klik Choice 1 untuk bermain lagi.";
    }
    DrawUiText(true, hintText, hintX, static_cast<int>(splitY + 24.0f), 15.0f, BLACK);

    // Indikator minimal makan di kanan atas prompt pilihan
    int makan = game.GetCountMakan();
    bool makanAman = (makan >= 2);
    std::string makanLabel = "Minimal Makan: " + std::to_string(makan) + "/2";
    int makanW = MeasureUiText(true, makanLabel, 15.0f);
    float makanBoxW = static_cast<float>(makanW + 28);
    if (makanBoxW < 184.0f) makanBoxW = 184.0f;
    const Rectangle makanRect = {static_cast<float>(screenW) - 32.0f - makanBoxW, splitY + 14.0f, makanBoxW, 36.0f};
    Color makanBg = makanAman ? Color{236, 253, 245, 255} : Color{255, 247, 230, 255};
    Color makanCol = makanAman ? COL_HEALTH : COL_WARNING;
    DrawRectangleRec(makanRect, makanBg);
    DrawRectangleLinesEx(makanRect, 2.0f, makanCol);
    DrawUiText(false, makanLabel,
               static_cast<int>(makanRect.x + (makanRect.width - makanW) / 2.0f),
               static_cast<int>(makanRect.y + 10.0f),
               15.0f, makanCol);

    ChoiceCardData cards[4];
    BuildChoiceCards(game, cards);

    for (int i = 0; i < 4; i++) {
        Rectangle r = GetChoiceRect(i);
        bool hover = cards[i].enabled && CheckCollisionPointRec(mouse, r);

        Color cardBg = cards[i].enabled ? (hover ? COL_CARD_HOVER : COL_CARD_BG) : COL_CARD_DISABLED;
        Color cardBorder = cards[i].enabled ? (hover ? COL_ACADEMIC : COL_BORDER) : COL_BORDER_SOFT;

        DrawRectangleRec(r, cardBg);
        DrawRectangleLinesEx(r, 2.0f, cardBorder);

        if (!cards[i].enabled) {
            int dashW = MeasureUiText(false, "-", 18.0f);
            DrawUiText(false, "-",
                       static_cast<int>(r.x + (r.width - dashW) / 2.0f),
                       static_cast<int>(r.y + (r.height - 18.0f) * 0.5f),
                       18.0f, COL_MUTED);
            continue;
        }

        DrawUiText(true, cards[i].title,
                   static_cast<int>(r.x + 22.0f),
                   static_cast<int>(r.y + 15.0f),
                   18.0f, COL_INK);

        float subFont = (r.width < 520.0f) ? 13.5f : 14.5f;
        DrawUiText(false, cards[i].subtitle,
                   static_cast<int>(r.x + 22.0f),
                   static_cast<int>(r.y + 48.0f),
                   subFont, COL_MUTED);

        if (!cards[i].tag.empty()) {
            Color tagCol = cards[i].warningTag ? COL_WARNING : COL_ACADEMIC;
            DrawUiText(false, cards[i].tag,
                       static_cast<int>(r.x + 22.0f),
                       static_cast<int>(r.y + 74.0f),
                       13.0f, tagCol);
        }
    }
}

int SimulatorUI::GetMeowlEmotionIndex(const LifeSimulator& game) const {
    if (game.GetPhase() == GamePhase::GAME_OVER) {
        return 4; // Tingkat 5: Game Over
    }

    const Player& p = game.GetPlayer();
    float finPct = (static_cast<float>(p.financial) * 100.0f) /
                   static_cast<float>(LifeSimulator::INITIAL_FINANCIAL);
    float healthPct = static_cast<float>(p.health);
    float happyPct = static_cast<float>(p.happiness);
    float acadPct = static_cast<float>(p.academic);

    if (finPct <= 0.0f || healthPct <= 0.0f || happyPct <= 0.0f || acadPct <= 0.0f) {
        return 4; // Tingkat 5: Game Over
    }

    float minPct = finPct;
    if (healthPct < minPct) minPct = healthPct;
    if (happyPct < minPct) minPct = happyPct;
    if (acadPct < minPct) minPct = acadPct;

    if (minPct < 25.0f) return 3; // Tingkat 4: 24-1%
    if (minPct < 50.0f) return 2; // Tingkat 3: 49-25%
    if (minPct < 75.0f) return 1; // Tingkat 2: 74-50%
    return 0;                     // Tingkat 1: >75%
}

void SimulatorUI::DrawMeowlCharacter(const LifeSimulator& game) const {
    int idx = GetMeowlEmotionIndex(game);
    if (idx < 0 || idx >= 5 || !hasMeowlTextures[idx]) return;

    const float boxW = 216.0f;
    const float clockH = 160.0f;
    float boxX = static_cast<float>(GetScreenWidth()) - boxW - 32.0f;

    Rectangle fsRect = GetFullscreenBtnRect();
    float charTop = fsRect.y + fsRect.height + 8.0f;
    float splitY = GetSplitY();
    float availableH = splitY - charTop - 8.0f;
    if (availableH <= 16.0f) return;

    float charSize = ClampRange(availableH, 48.0f, clockH);
    float charX = boxX + (boxW - charSize) * 0.5f;
    float bobAmp = (idx == 4 || availableH < clockH) ? 0.0f : 2.5f;
    float bobY = sinf(static_cast<float>(GetTime()) * 2.5f) * bobAmp;
    float charY = charTop + (availableH - charSize) * 0.5f + bobY;

    // Soft shadow under the branch
    DrawEllipse(static_cast<int>(charX + charSize * 0.5f),
                static_cast<int>(charY + charSize - 3.0f),
                charSize * 0.36f, 5.0f, Color{30, 35, 45, 28});

    const Texture2D& tex = meowlTextures[idx];
    Rectangle src = {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
    Rectangle dst = {charX, charY, charSize, charSize};
    DrawTexturePro(tex, src, dst, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
}

void SimulatorUI::Draw(const LifeSimulator& game) const {
    ClearBackground(COL_BG_TOP);
    DrawTopStatusBars(game);
    DrawTimeWidget(game);
    DrawMeowlCharacter(game);
    DrawCenterStatusText(game);
    DrawBottomPanel(game);
}
