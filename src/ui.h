#pragma once

#include "simulator.h"
#include <raylib.h>

class SimulatorUI {
public:
    static constexpr int DEFAULT_SCREEN_WIDTH = 1280;
    static constexpr int DEFAULT_SCREEN_HEIGHT = 760;
    static constexpr int MIN_SCREEN_WIDTH = 960;
    static constexpr int MIN_SCREEN_HEIGHT = 600;

    SimulatorUI();
    void LoadResources();
    void UnloadResources();
    void Update(LifeSimulator& game);
    void Draw(const LifeSimulator& game) const;

private:
    struct ChoiceCardData {
        bool enabled;
        std::string title;
        std::string subtitle;
        std::string tag;
        bool warningTag;
    };

    void DrawUiText(bool bold, const std::string& text, int x, int y, float fontSize, Color color) const;
    int MeasureUiText(bool bold, const std::string& text, float fontSize) const;

    float GetSplitY() const;
    Rectangle GetChoiceRect(int index) const;
    Rectangle GetBackRect() const;
    Rectangle GetFullscreenBtnRect() const;
    void BuildChoiceCards(const LifeSimulator& game, ChoiceCardData cards[4]) const;

    void DrawTopStatusBars(const LifeSimulator& game) const;
    void DrawTimeWidget(const LifeSimulator& game) const;
    void DrawMeowlCharacter(const LifeSimulator& game) const;
    int GetMeowlEmotionIndex(const LifeSimulator& game) const;
    void DrawCenterStatusText(const LifeSimulator& game) const;
    void DrawBottomPanel(const LifeSimulator& game) const;

    void DrawSingleBar(int x, int y, int w, int h, float ratio, Color fillColor,
                       const std::string& label, const std::string& valueText) const;

    // Smoothed bar & dial display values
    float dispHealthRatio;
    float dispHappyRatio;
    float dispAcadRatio;
    float dispDialHour;
    int lastDay;

    // Pixelify Sans fonts
    Font fontRegular;
    Font fontBold;
    bool hasCustomFonts;

    // Pixel-art Meowl character sprites (5 emotion levels)
    Texture2D meowlTextures[5];
    bool hasMeowlTextures[5];
};
