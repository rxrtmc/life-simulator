#pragma once

#include <string>
#include <vector>

struct Player {
    int financial;
    int health;
    int happiness;
    int academic;
};

struct Activity {
    int idOriginal;
    std::string name;
    std::string infoPoin;
    int dFin;
    int dHealth;
    int dHappy;
    int dAcad;
    bool isMakan;
};

enum class GamePhase {
    SLOT_CHOICE,
    SUBMENU_FOOD,
    SUBMENU_DRINK,
    GAME_OVER,
    GAME_WIN
};

class LifeSimulator {
public:
    static constexpr int TOTAL_DAYS = 30;
    static constexpr int SLOTS_PER_DAY = 6;
    static constexpr int INITIAL_FINANCIAL = 1200000;

    LifeSimulator();
    void Reset();

    // Actions triggered by UI
    void SelectSlotChoice(int index);   // 0..3
    void SelectFoodChoice(int index);   // 0..2
    void SelectDrinkChoice(int index);  // 0..3
    void GoBack();

    // Getters for UI
    GamePhase GetPhase() const { return phase; }
    const Player& GetPlayer() const { return player; }
    int GetDay() const { return day; }
    int GetSlot() const { return slot; }
    int GetCountMakan() const { return countMakan; }
    const Activity* GetCurrentChoices() const { return currentChoices; }
    int GetFreqForActivity(int idOriginal) const;
    bool IsWeekend() const;
    int GetPartTimePay() const;

    const std::string& GetSlotClockText() const;
    const std::vector<std::string>& GetFeedbackLines() const { return feedbackLines; }
    const std::string& GetGameOverReason() const { return gameOverReason; }

    static std::string FormatRupiah(int amount);

private:
    void SetupSlotChoices();
    void ApplySelectedActivity(int dFin, int dHealth, int dHappy, int dAcad, const Activity& act, const std::string& detailLabel);
    void ProcessEndOfDay();
    bool CheckGameOver();

    Player player;
    int day;
    int slot;
    int countMakan;
    int freqCount[14];
    Activity currentChoices[4];
    GamePhase phase;

    // Pending food selection before drink selection
    Activity pendingMakanActivity;
    int pendingFoodChoice; // 1=Murah, 2=Normal, 3=Mahal

    std::vector<std::string> feedbackLines;
    std::string gameOverReason;
};
