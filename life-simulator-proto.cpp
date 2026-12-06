#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// Struktur untuk menyimpan status pemain
struct Player {
    int financial;
    int health;
    int happiness;
    int academic;
};

// Struktur untuk merepresentasikan sebuah pilihan aktivitas beserta teks info poinnya
struct Activity {
    int idOriginal; 
    string name;
    string infoPoin; // Teks preview efek poin
    int dFin;
    int dHealth;
    int dHappy;
    int dAcad;
    bool isMakan;
};

// Fungsi untuk menampilkan status pemain saat ini
void displayStatus(int day, int slot, const string& waktuJam, const Player& p) {
    cout << "\n==================================================\n";
    cout << " HARI KE-" << day << " | SLOT " << slot << "/6 (" << waktuJam << ")\n";
    cout << "==================================================\n";
    cout << " [1] Keuangan    : Rp " << p.financial << "\n";
    cout << " [2] Kesehatan   : " << p.health << "/100\n";
    cout << " [3] Kebahagiaan : " << p.happiness << "/100\n";
    cout << " [4] Akademik    : " << p.academic << "/100\n";
    cout << "--------------------------------------------------\n";
}

// Fungsi untuk mengecek kondisi Game Over
bool checkGameOver(const Player& p) {
    if (p.financial <= 0) {
        cout << "\n[GAME OVER] Anda kehabisan uang dan dinyatakan BANGKRUT!\n";
        return true;
    }
    if (p.health <= 0) {
        cout << "\n[GAME OVER] Kesehatan Anda habis! Anda jatuh sakit berat.\n";
        return true;
    }
    if (p.happiness <= 0) {
        cout << "\n[GAME OVER] Kebahagiaan Anda habis! Anda mengalami BURNOUT parah.\n";
        return true;
    }
    if (p.academic <= 0) {
        cout << "\n[GAME OVER] Nilai Akademik Anda habis! Anda dinyatakan DROP OUT (DO).\n";
        return true;
    }
    return false;
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    Player player = {1500000, 100, 100, 100};
    int totalDays = 30;

    cout << "==================================================\n";
    cout << "   STUDENT SURVIVAL: 30-DAY COLLEGE LIFE SIMULATION\n";
    cout << "==================================================\n";
    cout << "Pilih 1 dari 4 aktivitas acak yang muncul di tiap slot waktu!\n";

    for (int day = 1; day <= totalDays; day++) {
        int countMakan = 0;
        int freqCount[14] = {0}; 

        string daftarWaktu[6] = {
            "Pagi (06:00)", 
            "Pagi Menjelang Siang (09:00)", 
            "Siang (12:00)", 
            "Sore (15:00)", 
            "Malam (18:00)", 
            "Malam Larut (21:00)"
        };

        for (int slot = 1; slot <= 6; slot++) {
            displayStatus(day, slot, daftarWaktu[slot - 1], player);

            // Gaji part-time menyesuaikan hari weekend/weekday
            int partTimePay = (day % 7 == 0 || day % 7 == 6) ? 70000 : 50000;

            Activity pool[13] = {
                {1, "Kuliah", "[Uang: Rp0 | Health: -8 | Happy: -5 | Acad: +15]", 0, -8, -5, 15, false},
                {2, "Belajar Mandiri", "[Uang: Rp0 | Health: -10 | Happy: -5 | Acad: +18]", 0, -10, -5, 18, false},
                {3, "Mengerjakan Tugas", "[Uang: Rp0 | Health: -15 | Happy: -10 | Acad: +25]", 0, -15, -10, 25, false},
                {4, "Kegiatan Organisasi", "[Uang: -Rp5.000 | Health: -8 | Happy: +8 | Acad: +6]", -5000, -8, 8, 6, false},
                {5, "Kerja Part-time", "[Uang: +Rp" + to_string(partTimePay) + " | Health: -15 | Happy: -10]", partTimePay, -15, -10, 0, false},
                {6, "Olahraga", "[Uang: -Rp5.000 | Health: +12 | Happy: +8]", -5000, 12, 8, 0, false},
                {7, "Tidur / Istirahat", "[Health: +20 | Happy: +8 | Acad: -8]", 0, 20, 8, -8, false},
                {8, "Rebahan", "[Health: +6 | Happy: +10 | Acad: -5]", 0, 6, 10, -5, false},
                {9, "Bersih-bersih Kos", "[Health: -5 | Happy: +8 | Acad: +3]", 0, -5, 8, 3, false},
                {10, "Belanja Kebutuhan", "[Uang: -Rp25.000 | Health: +3 | Happy: +12]", -25000, 3, 12, 0, false},
                {11, "Nongkrong Bareng Teman", "[Uang: -Rp15.000 | Health: -3 | Happy: +15]", -15000, -3, 15, 0, false},
                {12, "Hiburan / Refreshing", "[Uang: -Rp15.000 | Health: -8 | Happy: +18 | Acad: -8]", -15000, -8, 18, -8, false},
                {13, "Makan (Pilih Menu & Minum)", "[Bervariasi tergantung pilihan menu]", 0, 0, 0, 0, true}
            };

            // Acak array pool dengan Fisher-Yates
            for (int i = 12; i > 0; i--) {
                int j = rand() % (i + 1);
                Activity temp = pool[i];
                pool[i] = pool[j];
                pool[j] = temp;
            }

            Activity pilihanSlot[4];
            for (int i = 0; i < 4; i++) {
                pilihanSlot[i] = pool[i];
            }

            // Tampilkan 4 pilihan beserta preview poinnya
            cout << "Pilihan Aktivitas Saat Ini:\n";
            for (int i = 0; i < 4; i++) {
                cout << " " << (i + 1) << ". " << pilihanSlot[i].name << "  " << pilihanSlot[i].infoPoin << "\n";
            }
            cout << "--------------------------------------------------\n";
            cout << "Pilih nomor aktivitas (1-4): ";

            int userChoice;
            cin >> userChoice;

            if (userChoice < 1 || userChoice > 4) {
                cout << "Pilihan tidak valid! Slot waktu terbuang sia-sia.\n";
                continue;
            }

            Activity selected = pilihanSlot[userChoice - 1];
            int idAsli = selected.idOriginal;
            
            freqCount[idAsli]++;
            int freq = freqCount[idAsli];

            int dFin = selected.dFin;
            int dHealth = selected.dHealth;
            int dHappy = selected.dHappy;
            int dAcad = selected.dAcad;

            if (selected.isMakan) {
                countMakan++;
                cout << "\n--- SUB-MENU MAKAN ---\n";
                cout << "1. Murah (-Rp8.000, Health +8, Happy +2, Acad -2)\n";
                cout << "2. Normal (-Rp15.000, Health +15, Happy +6, Acad 0)\n";
                cout << "3. Mahal (-Rp35.000, Health +18, Happy +20, Acad -3)\n";
                cout << "Pilih jenis makanan (1-3): ";
                int mChoice;
                cin >> mChoice;

                if (mChoice == 1) {
                    dFin -= 8000; dHealth += 8; dHappy += 2; dAcad -= 2;
                } else if (mChoice == 2) {
                    dFin -= 15000; dHealth += 15; dHappy += 6; dAcad += 0;
                } else {
                    dFin -= 35000; dHealth += 18; dHappy += 20; dAcad -= 3;
                }

                cout << "\n--- SUB-MENU MINUMAN TAMBAHAN (Opsional) ---\n";
                cout << "1. Tidak pakai minuman tambahan\n";
                cout << "2. Air Putih (-Rp2.000, Health +6)\n";
                cout << "3. Es Teh/Kopi (-Rp6.000, Health -2, Happy +8, Acad +3)\n";
                cout << "4. Minuman Premium (-Rp18.000, Health -5, Happy +15)\n";
                cout << "Pilih minuman (1-4): ";
                int dChoice;
                cin >> dChoice;

                if (dChoice == 2) {
                    dFin -= 2000; dHealth += 6;
                } else if (dChoice == 3) {
                    dFin -= 6000; dHealth -= 2; dHappy += 8; dAcad += 3;
                } else if (dChoice == 4) {
                    dFin -= 18000; dHealth -= 5; dHappy += 15;
                }
            }

            int limitFreq = (idAsli == 13) ? 4 : 3;
            if (freq >= limitFreq) {
                cout << "\n[Info] Anda melakukan aktivitas '" << selected.name << "' terlalu sering hari ini! Efek positif dikurangi 50%.\n";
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

            cout << "-> Anda memilih: " << selected.name << "\n";

            if (checkGameOver(player)) {
                return 0;
            }
        }

        // --- AKHIR HARI (End of Day Processing) ---
        cout << "\n--------------------------------------------------\n";
        cout << " HARI KE-" << day << " BERAKHIR. Evaluasi harian...\n";
        cout << "--------------------------------------------------\n";

        if (countMakan < 2) {
            int kurangPorsi = 2 - countMakan;
            int penaltiKelaparan = kurangPorsi * 20;
            player.health -= penaltiKelaparan;
            cout << "[Penalti Kelaparan] Anda hanya makan " << countMakan << " kali hari ini. Kesehatan - " << penaltiKelaparan << "\n";
        }

        player.financial -= 25000;   
        player.health -= 18;        
        player.happiness -= 12;     
        player.academic -= 15;      

        cout << " - Biaya Rutin Harian (Finansial) : -Rp 25.000\n";
        cout << " - Penurunan Alami Kesehatan     : -18\n";
        cout << " - Penurunan Alami Kebahagiaan   : -12\n";
        cout << " - Penurunan Alami Akademik      : -15\n";

        if (checkGameOver(player)) {
            return 0;
        }
    }

    cout << "\n==================================================\n";
    cout << "       SELAMAT! ANDA MENANG (GAME WIN)\n";
    cout << "==================================================\n";
    cout << "Anda berhasil bertahan hidup selama 30 hari sebagai mahasiswa!\n";

    return 0;
}