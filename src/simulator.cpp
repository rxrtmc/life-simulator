#include "simulator.h"
#include <cstdlib>
#include <sstream>

namespace {

const std::string SLOT_CLOCK_LABELS[6] = {
    "06:00",
    "09:00",
    "12:00",
    "15:00",
    "18:00",
    "21:00"
};

std::string FormatDelta(const std::string& label, int value, bool isMoney = false) {
    if (value == 0) return "";
    std::string prefix = (value > 0) ? "+" : "";
    if (isMoney) {
        if (value > 0) return label + ": +" + LifeSimulator::FormatRupiah(value);
        return label + ": " + LifeSimulator::FormatRupiah(value);
    }
    return label + ": " + prefix + std::to_string(value);
}

} // namespace

LifeSimulator::LifeSimulator() {
    Reset();
}

void LifeSimulator::Reset() {
    player = {INITIAL_FINANCIAL, 100, 100, 100};
    day = 1;
    slot = 1;
    countMakan = 0;
    for (int i = 0; i < 14; i++) {
        freqCount[i] = 0;
    }
    pendingFoodChoice = 0;
    gameOverReason.clear();
    phase = GamePhase::SLOT_CHOICE;

    feedbackLines.clear();
    feedbackLines.push_back("Selamat Datang di Student Survival!");
    feedbackLines.push_back("Bertahanlah selama 30 hari sebagai mahasiswa dengan menjaga");
    feedbackLines.push_back("Keuangan, Kesehatan, Kebahagiaan, dan Akademik agar tidak habis.");

    SetupSlotChoices();
}

bool LifeSimulator::IsWeekend() const {
    return (day % 7 == 0 || day % 7 == 6);
}

int LifeSimulator::GetPartTimePay() const {
    return IsWeekend() ? 70000 : 50000;
}

int LifeSimulator::GetFreqForActivity(int idOriginal) const {
    if (idOriginal < 0 || idOriginal >= 14) return 0;
    return freqCount[idOriginal];
}


const std::string& LifeSimulator::GetSlotClockText() const {
    int idx = (slot >= 1 && slot <= 6) ? (slot - 1) : 0;
    return SLOT_CLOCK_LABELS[idx];
}

std::string LifeSimulator::FormatRupiah(int amount) {
    bool negative = amount < 0;
    long long absVal = negative ? -static_cast<long long>(amount) : static_cast<long long>(amount);
    std::string raw = std::to_string(absVal);
    std::string grouped;
    int count = 0;
    for (int i = static_cast<int>(raw.size()) - 1; i >= 0; i--) {
        grouped.insert(grouped.begin(), raw[i]);
        count++;
        if (count % 3 == 0 && i > 0) {
            grouped.insert(grouped.begin(), '.');
        }
    }
    return std::string(negative ? "-Rp " : "Rp ") + grouped;
}

void LifeSimulator::SetupSlotChoices() {
    int partTimePay = GetPartTimePay();
    std::string partTimeInfo = "Uang: +" + FormatRupiah(partTimePay) + " | Health: -15 | Happy: -10";

    Activity pool[13] = {
        {1, "Kuliah", "Uang: Rp 0 | Health: -8 | Happy: -5 | Acad: +15", 0, -8, -5, 15, false},
        {2, "Belajar Mandiri", "Uang: Rp 0 | Health: -10 | Happy: -5 | Acad: +18", 0, -10, -5, 18, false},
        {3, "Mengerjakan Tugas", "Uang: Rp 0 | Health: -15 | Happy: -10 | Acad: +25", 0, -15, -10, 25, false},
        {4, "Kegiatan Organisasi", "Uang: -Rp 5.000 | Health: -8 | Happy: +8 | Acad: +6", -5000, -8, 8, 6, false},
        {5, "Kerja Part-time", partTimeInfo, partTimePay, -15, -10, 0, false},
        {6, "Olahraga", "Uang: -Rp 5.000 | Health: +12 | Happy: +8", -5000, 12, 8, 0, false},
        {7, "Tidur / Istirahat", "Health: +20 | Happy: +8 | Acad: -8", 0, 20, 8, -8, false},
        {8, "Rebahan", "Health: +6 | Happy: +10 | Acad: -5", 0, 6, 10, -5, false},
        {9, "Bersih-bersih Kos", "Health: -5 | Happy: +8 | Acad: +3", 0, -5, 8, 3, false},
        {10, "Belanja Kebutuhan", "Uang: -Rp 25.000 | Health: +3 | Happy: +12", -25000, 3, 12, 0, false},
        {11, "Nongkrong Bareng Teman", "Uang: -Rp 15.000 | Health: -3 | Happy: +15", -15000, -3, 15, 0, false},
        {12, "Hiburan / Refreshing", "Uang: -Rp 15.000 | Health: -8 | Happy: +18 | Acad: -8", -15000, -8, 18, -8, false},
        {13, "Makan (Pilih Menu & Minum)", "Bervariasi tergantung pilihan menu & minuman", 0, 0, 0, 0, true}
    };

    // Jam makan (06:00, 12:00, 18:00 -> slot 1, 3, 5) selalu menyertakan opsi Makan
    bool isMealSlot = (slot == 1 || slot == 3 || slot == 5);
    int shuffleLimit = isMealSlot ? 11 : 12;
    int randomCount = isMealSlot ? 3 : 4;

    // Acak array pool dengan Fisher-Yates
    for (int i = shuffleLimit; i > 0; i--) {
        int j = rand() % (i + 1);
        Activity temp = pool[i];
        pool[i] = pool[j];
        pool[j] = temp;
    }

    for (int i = 0; i < randomCount; i++) {
        currentChoices[i] = pool[i];
    }
    if (isMealSlot) {
        currentChoices[3] = pool[12];
    }
}

void LifeSimulator::SelectSlotChoice(int index) {
    if (phase != GamePhase::SLOT_CHOICE || index < 0 || index >= 4) return;

    const Activity& selected = currentChoices[index];
    if (selected.isMakan) {
        pendingMakanActivity = selected;
        pendingFoodChoice = 0;
        phase = GamePhase::SUBMENU_FOOD;
        return;
    }

    ApplySelectedActivity(selected.dFin, selected.dHealth, selected.dHappy, selected.dAcad, selected, selected.name);
}

void LifeSimulator::SelectFoodChoice(int index) {
    if (phase != GamePhase::SUBMENU_FOOD || index < 0 || index >= 3) return;
    pendingFoodChoice = index + 1; // 1=Murah, 2=Normal, 3=Mahal
    phase = GamePhase::SUBMENU_DRINK;
}

void LifeSimulator::SelectDrinkChoice(int index) {
    if (phase != GamePhase::SUBMENU_DRINK || index < 0 || index >= 4) return;

    int dFin = pendingMakanActivity.dFin;
    int dHealth = pendingMakanActivity.dHealth;
    int dHappy = pendingMakanActivity.dHappy;
    int dAcad = pendingMakanActivity.dAcad;

    std::string foodLabel;
    if (pendingFoodChoice == 1) {
        dFin -= 8000; dHealth += 8; dHappy += 2; dAcad -= 2;
        foodLabel = "Murah";
    } else if (pendingFoodChoice == 2) {
        dFin -= 15000; dHealth += 15; dHappy += 6;
        foodLabel = "Normal";
    } else {
        dFin -= 35000; dHealth += 18; dHappy += 20; dAcad -= 3;
        foodLabel = "Mahal";
    }

    std::string drinkLabel;
    int dChoice = index + 1;
    if (dChoice == 1) {
        drinkLabel = "Tanpa Minuman";
    } else if (dChoice == 2) {
        dFin -= 2000; dHealth += 6;
        drinkLabel = "Air Putih";
    } else if (dChoice == 3) {
        dFin -= 6000; dHealth -= 2; dHappy += 8; dAcad += 3;
        drinkLabel = "Es Teh/Kopi";
    } else {
        dFin -= 18000; dHealth -= 5; dHappy += 15;
        drinkLabel = "Minuman Premium";
    }

    countMakan++;
    std::string detail = "Makan (" + foodLabel + " + " + drinkLabel + ")";
    ApplySelectedActivity(dFin, dHealth, dHappy, dAcad, pendingMakanActivity, detail);
}

void LifeSimulator::GoBack() {
    if (phase == GamePhase::SUBMENU_FOOD) {
        phase = GamePhase::SLOT_CHOICE;
    } else if (phase == GamePhase::SUBMENU_DRINK) {
        phase = GamePhase::SUBMENU_FOOD;
    }
}

void LifeSimulator::ApplySelectedActivity(int dFin, int dHealth, int dHappy, int dAcad, const Activity& act, const std::string& detailLabel) {
    int idAsli = act.idOriginal;
    freqCount[idAsli]++;
    int freq = freqCount[idAsli];

    feedbackLines.clear();
    feedbackLines.push_back("Aktivitas Sebelumnya: " + detailLabel);

    int limitFreq = (idAsli == 13) ? 4 : 3;
    bool penalized = false;
    if (freq >= limitFreq) {
        penalized = true;
        if (dHealth > 0) dHealth /= 2;
        if (dHappy > 0) dHappy /= 2;
        if (dAcad > 0) dAcad /= 2;
        if (dFin > 0) dFin /= 2;
    }

    player.financial += dFin;
    player.health += dHealth;
    player.happiness += dHappy;
    player.academic += dAcad;

    if (player.health > 100) player.health = 100;
    if (player.happiness > 100) player.happiness = 100;
    if (player.academic > 100) player.academic = 100;

    std::string summary = "Dampak: ";
    std::vector<std::string> parts;
    std::string p1 = FormatDelta("Uang", dFin, true);
    std::string p2 = FormatDelta("Health", dHealth);
    std::string p3 = FormatDelta("Happy", dHappy);
    std::string p4 = FormatDelta("Acad", dAcad);
    if (!p1.empty()) parts.push_back(p1);
    if (!p2.empty()) parts.push_back(p2);
    if (!p3.empty()) parts.push_back(p3);
    if (!p4.empty()) parts.push_back(p4);
    for (size_t i = 0; i < parts.size(); i++) {
        if (i > 0) summary += " | ";
        summary += parts[i];
    }
    if (parts.empty()) summary += "Tidak ada perubahan status";
    feedbackLines.push_back(summary);

    if (penalized) {
        feedbackLines.push_back("[Info] Aktivitas '" + act.name + "' terlalu sering hari ini! Efek positif dipotong 50%.");
    }

    if (CheckGameOver()) {
        phase = GamePhase::GAME_OVER;
        return;
    }

    if (slot < SLOTS_PER_DAY) {
        slot++;
        phase = GamePhase::SLOT_CHOICE;
        SetupSlotChoices();
    } else {
        ProcessEndOfDay();
    }
}

void LifeSimulator::ProcessEndOfDay() {
    feedbackLines.clear();
    feedbackLines.push_back("Ringkasan Kemarin (Hari Ke-" + std::to_string(day) + "):");

    if (countMakan < 2) {
        int kurangPorsi = 2 - countMakan;
        int penaltiKelaparan = kurangPorsi * 20;
        player.health -= penaltiKelaparan;
        feedbackLines.push_back(
            "[Penalti Kelaparan] Kemarin hanya makan " + std::to_string(countMakan) +
            " kali (Kesehatan -" + std::to_string(penaltiKelaparan) + ")."
        );
    } else {
        feedbackLines.push_back(
            "[Makan Terpenuhi] Kemarin Anda makan " + std::to_string(countMakan) +
            " kali (Aman dari kelaparan)."
        );
    }

    player.financial -= 25000;
    player.health -= 18;
    player.happiness -= 12;
    player.academic -= 15;

    feedbackLines.push_back("Biaya Rutin: -Rp 25.000 | Penurunan Alami: Health -18, Happy -12, Acad -15");

    if (CheckGameOver()) {
        phase = GamePhase::GAME_OVER;
        return;
    }

    if (day >= TOTAL_DAYS) {
        phase = GamePhase::GAME_WIN;
        feedbackLines.clear();
        feedbackLines.push_back("SELAMAT! Anda berhasil bertahan hidup selama 30 hari sebagai mahasiswa!");
        return;
    }

    day++;
    slot = 1;
    countMakan = 0;
    for (int i = 0; i < 14; i++) {
        freqCount[i] = 0;
    }
    phase = GamePhase::SLOT_CHOICE;
    SetupSlotChoices();
}

bool LifeSimulator::CheckGameOver() {
    if (player.financial <= 0) {
        gameOverReason = "Anda kehabisan uang dan dinyatakan BANGKRUT!";
        return true;
    }
    if (player.health <= 0) {
        gameOverReason = "Kesehatan Anda habis! Anda jatuh sakit berat.";
        return true;
    }
    if (player.happiness <= 0) {
        gameOverReason = "Kebahagiaan Anda habis! Anda mengalami BURNOUT parah.";
        return true;
    }
    if (player.academic <= 0) {
        gameOverReason = "Nilai Akademik Anda habis! Anda dinyatakan DROP OUT (DO).";
        return true;
    }
    return false;
}
