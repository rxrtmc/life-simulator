# Dokumentasi Fungsi — Student Survival (Life Simulator)

Dokumen ini menjelaskan seluruh fungsi yang ada di dalam folder `src/` pada proyek **Student Survival: 30-Day College Life Simulation** berbasis C++ dan Raylib.

---

## Ringkasan Arsitektur

Program dibagi menjadi tiga bagian utama:
1. **`src/main.cpp`** — Titik masuk program (*entry point*), inisialisasi jendela Raylib, dan *game loop*.
2. **`src/simulator.h` & `src/simulator.cpp`** — Logika inti permainan (*state*, aturan harian, pilihan aktivitas, sub-menu makan/minum, evaluasi akhir hari, dan kondisi menang/kalah).
3. **`src/ui.h` & `src/ui.cpp`** — Antarmuka grafis (*rendering* status bar, widget jam siang-malam, deskripsi, tombol/pilihan, serta *input* mouse & keyboard).

---

## 1. `src/main.cpp`

### `int main()`
Titik masuk utama aplikasi desktop Raylib.
- Menginisialisasi *seed* bilangan acak (`std::srand`) berdasarkan waktu sistem.
- Mengaktifkan mode jendela yang bisa diubah ukurannya (`FLAG_WINDOW_RESIZABLE`), membuat jendela awal berukuran `1280×760`, menetapkan ukuran minimum `960×600`, dan mengatur target frame rate `60 FPS`.
- Membuat objek `LifeSimulator` dan `SimulatorUI`, lalu memanggil `ui.LoadResources()` untuk memuat font.
- Menjalankan *game loop* (`while (!WindowShouldClose())`) yang memanggil `ui.Update(game)` dan `ui.Draw(game)` setiap frame.
- Membebaskan resource font melalui `ui.UnloadResources()` dan menutup jendela dengan `CloseWindow()`.

---

## 2. `src/simulator.h` & `src/simulator.cpp`

### Fungsi Helper Internal (`namespace` anonim)

#### `std::string FormatDelta(const std::string& label, int value, bool isMoney = false)`
Mengubah angka perubahan status menjadi teks ringkas untuk catatan dampak aktivitas (misalnya `Health: -8` atau `Uang: +Rp 50.000`). Jika `value == 0`, mengembalikan string kosong.

---

### Method Publik `LifeSimulator`

#### `LifeSimulator::LifeSimulator()`
Konstruktor kelas `LifeSimulator`. Langsung memanggil `Reset()` untuk menyiapkan permainan baru.

#### `void LifeSimulator::Reset()`
Mengatur ulang seluruh status permainan ke kondisi awal:
- Status pemain: Keuangan `Rp 1.500.000`, Kesehatan `100`, Kebahagiaan `100`, Akademik `100`.
- Memulai dari Hari ke-`1`, Slot ke-`1`, jumlah makan `0`, dan mereset penghitung frekuensi aktivitas (`freqCount`).
- Mengisi `feedbackLines` dengan teks sambutan Hari ke-1 dan memanggil `SetupSlotChoices()`.

#### `void LifeSimulator::SelectSlotChoice(int index)`
Memproses pilihan aktivitas utama pemain (`index` `0`–`3`) saat berada di fase `GamePhase::SLOT_CHOICE`:
- Jika aktivitas yang dipilih adalah Makan (`isMakan == true`), menyimpan data aktivitas ke `pendingMakanActivity` dan memindahkan fase ke `GamePhase::SUBMENU_FOOD`.
- Untuk aktivitas selain Makan, langsung memanggil `ApplySelectedActivity(...)`.

#### `void LifeSimulator::SelectFoodChoice(int index)`
Memproses pilihan porsi makanan (`index` `0`–`2`: Murah, Normal, Mahal) saat berada di fase `GamePhase::SUBMENU_FOOD`, menyimpannya ke `pendingFoodChoice` (`1`–`3`), lalu berpindah ke fase `GamePhase::SUBMENU_DRINK`.

#### `void LifeSimulator::SelectDrinkChoice(int index)`
Memproses pilihan minuman tambahan (`index` `0`–`3`: Tanpa Minuman, Air Putih, Es Teh/Kopi, Minuman Premium) saat fase `GamePhase::SUBMENU_DRINK`.
- Menghitung total perubahan status dari gabungan makanan (`pendingFoodChoice`) dan minuman.
- Menambah penghitung `countMakan` dan memanggil `ApplySelectedActivity(...)` untuk menerapkan hasilnya.

#### `void LifeSimulator::GoBack()`
Menangani aksi tombol `Back` atau tombol `Backspace` pada sub-menu:
- Dari `GamePhase::SUBMENU_DRINK` kembali ke `GamePhase::SUBMENU_FOOD`.
- Dari `GamePhase::SUBMENU_FOOD` kembali ke `GamePhase::SLOT_CHOICE` tanpa membuang slot waktu.

#### Getter & Utilitas `LifeSimulator`
- **`GamePhase GetPhase() const`**: Mengembalikan fase permainan saat ini (`SLOT_CHOICE`, `SUBMENU_FOOD`, `SUBMENU_DRINK`, `GAME_OVER`, atau `GAME_WIN`).
- **`const Player& GetPlayer() const`**: Mengembalikan referensi konstan ke status pemain (`financial`, `health`, `happiness`, `academic`).
- **`int GetDay() const`**: Mengembalikan nomor hari saat ini (`1`–`30`).
- **`int GetSlot() const`**: Mengembalikan nomor slot waktu saat ini (`1`–`6`).
- **`int GetCountMakan() const`**: Mengembalikan jumlah aktivitas makan yang sudah dilakukan pada hari ini.
- **`const Activity* GetCurrentChoices() const`**: Mengembalikan pointer ke array berisi 4 pilihan aktivitas acak pada slot saat ini.
- **`int GetFreqForActivity(int idOriginal) const`**: Mengembalikan berapa kali suatu aktivitas (`idOriginal` `0`–`13`) sudah dilakukan pada hari ini.
- **`bool IsWeekend() const`**: Mengembalikan `true` jika hari saat ini adalah akhir pekan (`day % 7 == 0` atau `day % 7 == 6`).
- **`int GetPartTimePay() const`**: Mengembalikan gaji kerja *part-time* berdasarkan hari: `70000` di akhir pekan dan `50000` di hari biasa.
- **`const std::string& GetSlotTimeText() const`**: Mengembalikan label waktu lengkap sesuai slot (misalnya `"Pagi (06:00)"`).
- **`const std::string& GetSlotClockText() const`**: Mengembalikan teks jam saja sesuai slot (misalnya `"06:00"` sampai `"21:00"`).
- **`const std::string& GetSlotPeriodName() const`**: Mengembalikan nama periode waktu sesuai slot (misalnya `"Pagi"`, `"Siang"`, `"Malam"`).
- **`const std::vector<std::string>& GetFeedbackLines() const`**: Mengembalikan daftar baris teks deskripsi (sambutan Hari ke-1, ringkasan hari kemarin, atau informasi *Game Over*/*Game Win*).
- **`const std::string& GetGameOverReason() const`**: Mengembalikan pesan penyebab kekalahan (*Bangkrut*, *Sakit berat*, *Burnout parah*, atau *Drop Out*).
- **`static std::string FormatRupiah(int amount)`**: Memformat bilangan bulat menjadi string mata uang Rupiah dengan pemisah ribuan titik (contoh: `1500000` menjadi `"Rp 1.500.000"`, `-25000` menjadi `"-Rp 25.000"`).

---

### Method Privat `LifeSimulator`

#### `void LifeSimulator::SetupSlotChoices()`
Menyiapkan 13 daftar aktivitas lengkap dengan efek statusnya (termasuk gaji *part-time* dinamis), mengacak urutannya menggunakan algoritma **Fisher-Yates**, lalu mengambil 4 aktivitas pertama ke `currentChoices`.

#### `void LifeSimulator::ApplySelectedActivity(int dFin, int dHealth, int dHappy, int dAcad, const Activity& act, const std::string& detailLabel)`
Menerapkan dampak aktivitas yang dipilih ke status pemain:
- Menambah `freqCount[idAsli]`. Jika frekuensi melebihi batas harian (`>= 4` untuk Makan, `>= 3` untuk aktivitas lain), seluruh efek positif dipotong 50%.
- Menambahkan perubahan status ke `player` dan membatasi nilai maksimal `health`, `happiness`, serta `academic` di angka `100`.
- Mencatat ringkasan dampak ke `feedbackLines` dan memanggil `CheckGameOver()`.
- Jika masih ada slot tersisa (`slot < 6`), menaikkan `slot` dan mengacak pilihan baru via `SetupSlotChoices()`. Jika sudah di slot terakhir (`slot == 6`), memanggil `ProcessEndOfDay()`.

#### `void LifeSimulator::ProcessEndOfDay()`
Menjalankan evaluasi harian setelah slot ke-6 selesai:
- Mengecek apakah `countMakan < 2`. Jika kurang, menerapkan penalti kelaparan sebesar `20` poin Kesehatan per porsi yang kurang.
- Mengurangi biaya rutin harian (`financial - 25000`) serta penurunan alami (`health - 18`, `happiness - 12`, `academic - 15`).
- Menyusun ringkasan kondisi hari tersebut ke `feedbackLines` agar ditampilkan di awal hari berikutnya.
- Memanggil `CheckGameOver()`; jika gagal bertahan, fase menjadi `GamePhase::GAME_OVER`.
- Jika `day >= 30` dan masih bertahan, fase menjadi `GamePhase::GAME_WIN`.
- Jika belum hari ke-30, menaikkan `day`, mereset `slot = 1`, `countMakan = 0`, serta `freqCount`, lalu memanggil `SetupSlotChoices()` untuk pagi hari berikutnya.

#### `bool LifeSimulator::CheckGameOver()`
Memeriksa apakah salah satu dari keempat status (`financial`, `health`, `happiness`, `academic`) bernilai `<= 0`. Jika ada yang habis, mengisi `gameOverReason` sesuai penyebabnya dan mengembalikan `true`.

---

## 3. `src/ui.h` & `src/ui.cpp`

### Fungsi Helper Internal (`namespace` anonim)

- **`float Clamp01(float v)`**: Membatasi nilai pecahan agar berada dalam rentang `0.0f` sampai `1.0f`.
- **`float ClampRange(float v, float lo, float hi)`**: Membatasi nilai `v` agar berada di antara `lo` dan `hi`.
- **`float LerpFloat(float a, float b, float t)`**: Melakukan interpolasi linier dari `a` ke `b` dengan faktor `t` (digunakan untuk animasi halus *progress bar* dan rotasi jarum/cakram jam).
- **`void DrawRotatedSkyGradient(Vector2 center, float halfExtent, float sunAngleDeg)`**: Menggambar latar gradien langit siang–fajar/senja–malam yang berputar mengikuti `sunAngleDeg` menggunakan `rlgl.h` (`rlBegin(RL_TRIANGLES)` dan warna per-vertex `rlColor4ub`) agar transisi warna halus.
- **`const char* FindExistingPath(const char* primary, const char* fallback)`**: Mengecek keberadaan file pada path utama atau path cadangan (`../...`) menggunakan `FileExists`.

---

### Siklus Hidup, Update & Draw `SimulatorUI`

#### `SimulatorUI::SimulatorUI()`
Konstruktor UI yang menginisialisasi nilai animasi awal bar status, sudut jam (`dispDialHour = 6.0f`), `lastDay = 1`, dan status font.

#### `void SimulatorUI::LoadResources()`
Memuat font kustom dari folder `font/` (`26.2-Minecraft-Regular.otf` dan `26.2-Minecraft-Bold.otf`) dengan filter bilinear. Jika gagal dimuat, otomatis menggunakan `GetFontDefault()` sebagai cadangan.

#### `void SimulatorUI::UnloadResources()`
Membebaskan memori texture font kustom (`UnloadFont`) jika `hasCustomFonts` bernilai `true`.

#### `void SimulatorUI::Update(LifeSimulator& game)`
Memperbarui animasi dan menangani input pengguna setiap frame:
- Menghaluskan animasi *progress bar* (`dispHealthRatio`, `dispHappyRatio`, `dispAcadRatio`) dan rotasi cakram jam (`dispDialHour`), termasuk membungkus sudut saat pergantian hari melewati tengah malam.
- Menangani pintasan *fullscreen* (*borderless windowed*) lewat `F11`, `Alt+Enter`, atau klik pada tombol `Fullscreen [F11]`.
- Menangani klik tombol `Back` atau tombol keyboard `Backspace` saat berada di sub-menu.
- Menangani pemilihan kartu pilihan (klik mouse pada kartu atau tombol `1`–`4`, serta `Enter`/`Spasi` saat `GAME_OVER`/`GAME_WIN`) dan meneruskannya ke `LifeSimulator`.

#### `void SimulatorUI::Draw(const LifeSimulator& game) const`
Membersihkan latar belakang dan menggambar seluruh lapisan UI secara berurutan:
1. `DrawTopStatusBars(game)`
2. `DrawTimeWidget(game)`
3. `DrawCenterStatusText(game)`
4. `DrawBottomPanel(game)`

---

### Helper Teks & Layout Privat `SimulatorUI`

- **`void DrawUiText(bool bold, const std::string& text, int x, int y, float fontSize, Color color) const`**: Menggambar teks menggunakan `DrawTextEx` dengan pilihan `fontBold` atau `fontRegular`.
- **`int MeasureUiText(bool bold, const std::string& text, float fontSize) const`**: Mengukur lebar teks dalam piksel menggunakan `MeasureTextEx` untuk kebutuhan perataan/penempatan dinamis.
- **`float GetSplitY() const`**: Menghitung koordinat garis pembatas horizontal antara area atas dan panel pilihan bawah (`56%` dari tinggi jendela).
- **`Rectangle GetBackRect() const`**: Menghitung posisi dan ukuran kotak tombol `Back` di pojok kiri atas panel bawah.
- **`Rectangle GetFullscreenBtnRect() const`**: Menghitung posisi dan ukuran tombol `Fullscreen [F11]` tepat di bawah widget jam.
- **`Rectangle GetChoiceRect(int index) const`**: Menghitung persegi panjang untuk masing-masing kartu pilihan (`0`–`3`) dalam grid 2×2 (kolom kiri `Choice 1` & `2`, kolom kanan `Choice 3` & `4`) secara responsif terhadap ukuran jendela.
- **`void BuildChoiceCards(const LifeSimulator& game, ChoiceCardData cards[4]) const`**: Menyusun judul, deskripsi dampak, dan label peringatan/bonus untuk 4 kartu pilihan sesuai `GamePhase` yang sedang aktif.

---

### Fungsi Penggambaran Komponen UI (`private`)

#### `void SimulatorUI::DrawSingleBar(int x, int y, int w, int h, float ratio, Color fillColor, const std::string& label, const std::string& valueText) const`
Menggambar satu buah *progress bar* lengkap dengan bingkai, warna isi sesuai `ratio`, nama status (*bold*), dan nilai angkanya di sebelah kanan bar.

#### `void SimulatorUI::DrawTopStatusBars(const LifeSimulator& game) const`
Menampilkan daftar status pemain di pojok kiri atas: 3 *progress bar* (`Kesehatan`, `Kebahagiaan`, `Akademik`) serta tulisan **Keuangan** di bagian paling bawah daftar tanpa bar.

#### `void SimulatorUI::DrawTimeWidget(const LifeSimulator& game) const`
Menggambar widget jam di pojok kanan atas:
- Bagian langit dengan rotasi gradien siang–malam (`DrawRotatedSkyGradient`), bintang malam, matahari, dan bulan sabit.
- Lengkungan bawah yang menyatu dengan kotak putih sebagai latar belakang angka jam (`06:00`–`21:00`) dan teks hari (`Hari X / 30`).
- Tombol `Fullscreen [F11]` / `Windowed [F11]` di bawah widget jam.

#### `void SimulatorUI::DrawCenterStatusText(const LifeSimulator& game) const`
Menggambar teks informasi tanpa kotak dengan perataan **rata kiri bawah (*left-bottom align*)** di atas garis pemisah panel bawah:
- Menampilkan pesan akhir saat fase `GAME_OVER` atau `GAME_WIN`.
- Saat permainan berlangsung, hanya tampil di awal hari (`slot == 1`) untuk menampilkan sambutan pada Hari ke-1 atau ringkasan hari kemarin pada Hari ke-2 ke atas.

#### `void SimulatorUI::DrawBottomPanel(const LifeSimulator& game) const`
Menggambar panel pilihan di bagian bawah layar:
- Garis pembatas horizontal dan latar putih.
- Tombol `Back` (hanya tampil saat fase `SUBMENU_FOOD` atau `SUBMENU_DRINK`).
- Teks petunjuk berwarna hitam di kiri dan kotak indikator `Minimal Makan: X/2` di kanan atas panel pilihan.
- Empat kartu pilihan interaktif dalam susunan grid 2×2 beserta efek *hover*.
