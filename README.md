# Student Survival: 30-Day College Life Simulation

Proyek UAS Pemrograman Dasar — game simulasi kehidupan mahasiswa selama 30 hari yang dibangun menggunakan **C++** dan **raylib**.

Repository ini menyertakan **raylib** sebagai **Git Submodule** di dalam folder `lib/raylib` dan menggunakan **CMake** untuk proses build, sehingga siapa pun dapat meng-compile proyek ini tanpa perlu menginstal raylib secara global.

---

## Prasyarat (Prerequisites)

Pastikan sudah terpasang di komputer:
- **Git**
- **CMake** (minimal versi 3.16)
- **Compiler C++**:
  - **Windows**: MinGW-w64 / `w64devkit` (termasuk `g++`, `mingw32-make`, `gdb`, dan `cmake` jika menggunakan bawaan raylib di `C:\raylib\w64devkit\bin`)
  - **Linux**: `g++`, `make`, dan dependensi grafis raylib (`libx11-dev`, `libxrandr-dev`, `libxi-dev`, `libgl1-mesa-dev`, dll.)
  - **macOS**: Xcode Command Line Tools (`clang++`)

---

## 1. Clone Repository

Karena `raylib` disimpan sebagai Git submodule, gunakan flag `--recursive` saat melakukan `git clone`:

```bash
git clone --recursive <URL_REPOSITORY_GITHUB_ANDA>
cd UAS_life-simulator
```

Jika sudah terlanjur melakukan `git clone` tanpa `--recursive` (folder `lib/raylib` kosong), jalankan perintah berikut untuk mengambil submodule:

```bash
git submodule update --init --recursive
```

---

## 2. Cara Build (Terminal / CLI)

### A. Build Release (Membuat Binary Siap Jalan)

**Windows (PowerShell dengan MinGW / w64devkit):**
> Jika `cmake` belum ada di `PATH` global, tambahkan sementara ke `PATH` sesi terminal:
> ```powershell
> $env:PATH = "C:\raylib\w64devkit\bin;" + $env:PATH
> ```

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

**Linux / macOS:**
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Setelah selesai, jalankan program dari **root folder proyek** (agar aset di `assets/` dan `font/` terbaca):

- Windows: `.\release\StudentSurvival.exe`
- Linux / macOS: `./release/StudentSurvival`

---

### B. Build Debug (Untuk Debugging)

Jika ingin melakukan debugging (menyertakan simbol debug `-g` tanpa optimasi agresif):

**Windows (PowerShell dengan MinGW / w64devkit):**
```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

**Linux / macOS:**
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

---

## 3. Build & Debug Menggunakan VS Code

Konfigurasi di folder `.vscode/` sudah diatur agar langsung membaca header raylib dari `lib/raylib/src/**` dan `build/compile_commands.json` (tidak bergantung pada instalasi raylib global).

1. Buka folder proyek `UAS_life-simulator` di VS Code (atau buka `main.code-workspace`).
2. Pastikan ekstensi **C/C++ (`ms-vscode.cpptools`)** terpasang.
3. **Build saja**: tekan `Ctrl + Shift + B` (akan menjalankan task `build debug`).
4. **Build & Debug / Run**: tekan `F5` (pilih konfigurasi `Debug` atau `Run (Release)` di panel Run and Debug).

---

## Struktur Utama Proyek

```text
UAS_life-simulator/
├── .vscode/            # Konfigurasi IntelliSense, Build Task, dan Debugger VS Code
├── assets/             # Aset gambar
├── font/               # Aset font
├── lib/
│   └── raylib/         # Submodule Git untuk library raylib
├── src/                # Source code utama (main.cpp, simulator.*, ui.*)
├── CMakeLists.txt      # Konfigurasi build CMake
└── README.md           # Panduan build dan penggunaan
```
