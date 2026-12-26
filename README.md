# Simple H-Shifter Overlay

Plugin overlay tampilan H-Shifter yang ringan (*display-only*) untuk **Euro Truck Simulator 2 (ETS2)** berbasis **SPF-Framework**.

![Versi](https://img.shields.io/badge/versi-1.1-blue)
![ETS2](https://img.shields.io/badge/ETS2-Windows%20x64-orange)
![SPF](https://img.shields.io/badge/SPF--Framework-1.2.8%2B-green)
![Lisensi](https://img.shields.io/badge/lisensi-MIT-lightgrey)

<!-- Opsional: upload screenshot ke screenshots/preview.png lalu hapus tanda komentar di bawah -->
<!-- ![Preview Simple H-Shifter Overlay](screenshots/preview.png) -->

## Daftar Isi

- [Tentang](#tentang)
- [Fitur Utama](#fitur-utama)
- [Persyaratan](#persyaratan)
- [Cara Pemasangan](#cara-pemasangan)
- [Penggunaan & Pengaturan](#penggunaan--pengaturan)
- [Daftar Layout yang Didukung](#daftar-layout-yang-didukung)
- [Cara Kerja](#cara-kerja)
- [Catatan & Kendala Umum](#catatan--kendala-umum)
- [Keamanan & Transparansi](#keamanan--transparansi)
- [Build dari Source](#build-dari-source)
- [Lisensi & Kredit](#lisensi--kredit)

## Tentang

**Simple H-Shifter Overlay** menampilkan pola tuas transmisi H-Shifter di layar yang bergerak mengikuti gigi aktif truk atau bus secara *real-time*.

Karena membaca data telemetri langsung dari game, plugin ini tetap berjalan apa pun kontrol yang digunakan—baik **keyboard**, **mouse**, **gamepad**, **setir (sequential / automatic)**, maupun **H-Shifter fisik**. Plugin ini murni bersifat **tampilan saja (*display-only*)** dan tidak mengubah atau mengambil alih kontrol mengemudi.

## Fitur Utama

- **15 pilihan layout bawaan:** Mencakup pola *single-gate* 5-speed, 6-speed, dan 7-speed (termasuk transmisi bus dan truk yang umum di Indonesia) serta pola Range 8S, 9S (`C` + 8), 12S, dan 16S.
- **Respons instan:** Memprioritaskan `displayed_gear` sehingga titik langsung bergerak saat naik atau turun gigi tanpa menunggu pedal gas/kopling.
- **Animasi halus di jalur H:** Menggunakan animasi `EaseOutCubic` yang menempel pada garis H-Shifter, dengan posisi netral (`N`) selalu kembali ke tengah di dalam lingkaran abu-abu.
- **Skala & padding proporsional:** Ukuran font, ketebalan garis, lingkaran penunjuk, dan kotak Range ikut menyesuaikan skala utama serta otomatis berubah proporsional saat mengganti layout.
- **Otomatis sembunyi di menu:** Otomatis hilang di menu awal (*profile/career launchpad*) maupun menu dalam game (*desktop*, peta, dealer, bursa kerja, *pause*), dan hanya muncul saat berkendara.
- **Non-interaktif:** Tidak menangkap klik mouse sehingga tidak memunculkan masalah cursor ganda saat bermain.
- **Ringan:** Tanpa alokasi memori *heap* per frame dan menggunakan *static MSVC runtime* (`/MT`)—tidak memerlukan instalasi tambahan *Visual C++ Redistributable*.

## Persyaratan

- **OS:** Windows (64-bit)
- **Game:** Euro Truck Simulator 2 (ETS2)
- **Framework:** [SPF-Framework](https://github.com/TrackAndTruckDevs) **v1.2.8** atau versi lebih baru yang kompatibel

## Cara Pemasangan

### Untuk Pemain (Disarankan)

1. Unduh arsip rilis terbaru (`SimpleHShifterOverlay-v1.1.zip`) dari halaman **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)**.
   *(Jangan unduh dari tombol **Code → Download ZIP**, karena itu hanya berisi source code.)*
2. Ekstrak folder `SimpleHShifterOverlay` ke dalam folder plugin SPF ETS2:
   ```text
   <Folder ETS2>\bin\win_x64\plugins\spfPlugins\
   ```
3. Pastikan lokasi akhir file seperti berikut:
   ```text
   <Folder ETS2>\bin\win_x64\plugins\spfPlugins\SimpleHShifterOverlay\SimpleHShifterOverlay.dll
   ```
4. Jalankan ETS2, masuk ke dalam truk/bus, dan pastikan plugin aktif di menu SPF-Framework (tombol **`Delete`**).

### Memperbarui (Update)

Timpa file `SimpleHShifterOverlay.dll` di folder yang sama dengan versi terbaru dari halaman Releases. *(Jika sebelumnya menggunakan folder lama bernama `HShifterOverlay`, hapus folder `spfPlugins\HShifterOverlay\` agar overlay tidak tampil ganda.)*

### Menghapus (Uninstall)

Hapus folder `spfPlugins\SimpleHShifterOverlay\` dari direktori ETS2.

## Penggunaan & Pengaturan

Tekan tombol **`Delete`** saat sedang berkendara untuk membuka menu **SPF-Framework**, lalu pilih **`SimpleHShifterOverlay`**.

### Tab Settings

> **Tips:** Tahan **`Ctrl + Klik`** pada slider mana pun untuk mengetik angka secara langsung lewat keyboard.

| Pengaturan | Default | Rentang | Keterangan |
| :--- | :---: | :---: | :--- |
| **Horizontal Position (X)** | `40 px` | `0 – 3840 px` | Jarak dari tepi kiri layar (otomatis tertahan di dalam batas layar). |
| **Vertical Position (Y)** | `400 px` | `0 – 2160 px` | Jarak dari tepi atas layar (otomatis tertahan di dalam batas layar). |
| **Width** | `220 px` | `100 – 600 px` | Lebar overlay dalam pixel (otomatis menyesuaikan saat ganti layout). |
| **Height** | `160 px` | `80 – 500 px` | Tinggi overlay dalam pixel (otomatis menyesuaikan saat ganti layout). |
| **Shifter Layout** | `6s_1` | 15 preset | Memilih pola gigi H-Shifter. Sesuaikan dengan transmisi kendaraan. |
| **Background Opacity** | `0.80` | `0.00 – 1.00` | Tingkat transparansi latar (`0.00` = transparan, `1.00` = solid). |
| **Border Radius** | `12 px` | `0 – 40 px` | Kelengkungan sudut latar overlay dalam pixel. |
| **Default** | Tidak dicentang | Checkbox | Mengembalikan seluruh pengaturan ke nilai awal. |

### Tab Keybinds

| Aksi | Shortcut Default | Keterangan |
| :--- | :---: | :--- |
| **Toggle Overlay** | `Ctrl + H` | Menampilkan atau menyembunyikan overlay saat bermain. Bisa diubah bebas. |

## Daftar Layout yang Didukung

### Layout Single-Gate (5S / 6S / 7S)

Label gigi tetap dengan pemetaan 1-to-1 per slot.

| Label | Pola (Atas / Bawah) |
| :--- | :--- |
| `6S \| MB G60-6 / G85-6 / GO 210-6` *(Default)* | `1-3-5 / R-2-4-6` |
| `6S \| ZF 6S-850 / QJS6 / FS-6306` | `R-1-3-5 / 2-4-6` |
| `6S \| M036S6 / MYY6S / RE61` | `1-3-5 / 2-4-6-R` |
| `6S \| Hino MX06 / LJ06S / ZF S6-85` | `R-2-4-6 / 1-3-5` |
| `5S \| M035S5 / MYY5T / RE50` | `1-3-5 / 2-4-R` |
| `5S \| MB G3-50 / G3-60` | `1-3-5 / R-2-4` |
| `5S \| ZF S5-36 / S5-42` | `R-1-3-5 / 2-4` |
| `5S \| Dog-Leg 5-Speed` | `R-2-4 / 1-3-5` |
| `7S \| Hino MX07` | `R-2-4-6 / 1-3-5-7` |
| `7S \| Inline R-Top` | `R-1-3-5-7 / 2-4-6` |
| `7S \| Inline R-Bottom` | `1-3-5-7 / R-2-4-6` |

### Layout Range (8S / 9S / 12S / 16S)

Kotak gigi bertumpuk dengan sudut membulat (`High` di atas, `Low` di bawah). Range yang aktif tampil terang (100%), Range nonaktif redup (30%), dan gigi yang sedang masuk berwarna oranye *invert*—sinkron 1-to-1 dengan nomor gigi game tanpa indikator `H/L` terpisah.

| Label | Pola |
| :--- | :--- |
| `8S \| Fast 8JS` | `R1-R2 / 1-4 / 5-8` |
| `9S \| Hino M009 / ZF 9S` | `R1-R2, C, 1-8` |
| `12S \| Range 12-Speed` | `R1-R2 / 1-6 / 7-12` |
| `16S \| Range 16-Speed` | `R1-R2 / 1-8 / 9-16` |

## Cara Kerja

1. **Deteksi Data:** Membaca status game secara *real-time* melalui `SPF_Telemetry_API` (`displayed_gear`, `gear`, `hshifter_slot`, `game_state.paused`, `timestamps.simulation`, `forward_gear_count`, dan konstanta gearbox), `SPF_GameWorld_API` (`GW_IsGamePaused`), serta `SPF_Vehicle_API` (`Veh_GetPlayerVehicle`, `Veh_AreAllOffsetsFound`).
2. **Pemrosesan Gigi & Layout:** Memprioritaskan `displayed_gear` (dengan *fallback* ke `gear`, lalu `slot_gear[slot]` saat menahan kopling di H-Shifter fisik) dan memetakannya ke definisi layout yang dipilih. Saat target berpindah, jalur segmen dihitung dan dianimasikan dengan kurva `EaseOutCubic`.
3. **Output Tampilan:** Menggambar latar, garis H-gate, lingkaran netral, kotak Range, label, dan indikator bergerak menggunakan ImGui DrawList dari `SPF_UI_API` dengan skala seragam dan font tebal proporsional (`UI_DrawList_AddTextWithFont`). Saat tersembunyi atau berada di menu, fungsi gambar langsung berhenti di baris awal.
4. **Yang Tidak Dilakukan Plugin Ini:** Tidak mengubah kontrol mengemudi, tidak mengirim input virtual, tidak melakukan *hook/patch* fungsi game, tidak mengedit file game atau save data, dan tidak terhubung ke internet.

## Catatan & Kendala Umum

- **Selalu sesuaikan `Shifter Layout` dengan transmisi kendaraan:** Pada layout *single-gate* (5S/6S/7S), gigi yang melebihi jumlah layout akan tertahan di slot tertinggi (misalnya gigi `7–12` tetap di `6` saat memakai layout `6S`). Jika transmisi memiliki gigi **Crawler (`C`)**, gunakan layout **`9S`**—karena SCS Telemetry SDK mengirim gigi Crawler sebagai gigi maju `1` dan tidak mengirimkan nilai `crawls` ke plugin, sehingga layout non-Crawler akan bergeser satu gigi.
- **Overlay hilang saat menekan `Esc` lalu `Delete`:** Karena overlay otomatis tersembunyi saat game di-*pause*, tekan **`Delete` langsung saat berkendara** (tanpa membuka menu `Esc`) agar perubahan posisi/ukuran bisa terlihat langsung.
- **Tidak tertangkap screenshot `F10` bawaan ETS2:** Fitur `F10` ETS2 mengambil gambar *sebelum* SPF-Framework menggambar lapisan overlay ImGui. Gunakan **`Win + PrtScn`**, **`Win + Shift + S`**, overlay GPU (NVIDIA/AMD), atau **OBS** jika ingin menyertakan overlay di dalam tangkapan layar.
- **Shortcut tidak merespons:** Pastikan `Ctrl + H` tidak bentrok dengan plugin atau aplikasi lain. Tombol **Toggle Overlay** dapat diganti ke satu tombol lain di tab **Keybinds** SPF.

## Keamanan & Transparansi

- **Open Source:** Seluruh source code (`MyPlugin.cpp`, `CMakeLists.txt`, dan konfigurasi build) tersedia terbuka di repository ini—siapa pun bebas memeriksanya atau meng-compile DLL sendiri dari source.
- **Verifikasi VirusTotal:** Arsip rilis resmi menyertakan tautan hasil scan VirusTotal dan hash SHA-256 pada halaman **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)**.
- **Tanpa Aktivitas Eksternal:** Plugin ini tidak membuat koneksi internet, tidak mengunduh file tambahan, tidak mengakses data pribadi, dan tidak memodifikasi executable maupun save game ETS2.
- **Peringatan Windows SmartScreen / Browser:** Karena file DLL dirilis tanpa *code-signing certificate* berbayar, browser atau Windows SmartScreen dapat menampilkan peringatan *"Unknown Publisher"* atau *"jarang diunduh"*. Hal tersebut normal untuk plugin indie tanpa sertifikat dan bukan indikasi malware.
- **Sumber Unduhan Resmi:** Unduh versi siap pakai hanya dari halaman **[Releases](https://github.com/iskandeni/SimpleHShifterOverlay/releases)** resmi repository ini.

## Build dari Source

### Kebutuhan Build

- Windows 64-bit
- **Build Tools for Visual Studio** (centang komponen **C++ CMake tools for Windows**)
- CMake 3.21+ dan Ninja (sudah termasuk di paket CMake Visual Studio)

### Langkah Build (Windows MSVC + Ninja)

1. Clone repository ini ke folder dengan path pendek:
   ```bat
   git clone https://github.com/iskandeni/SimpleHShifterOverlay.git
   cd SimpleHShifterOverlay
   ```
2. Buka **Visual Studio Developer Command Prompt (x64)** (atau jalankan `VsDevCmd.bat -arch=x64`).
3. Konfigurasi dan build dalam mode **Release**:
   ```bat
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ```
4. File DLL hasil build akan berada di:
   ```text
   build\plugins\SimpleHShifterOverlay\SimpleHShifterOverlay.dll
   ```

*(Static MSVC runtime `/MT` aktif secara default di `CMakeLists.txt`. Konfigurasi preset untuk Visual Studio, Ninja, dan cross-compile MinGW juga tersedia di `CMakePresets.json`.)*

## Lisensi & Kredit

- **Lisensi Plugin:** Dirilis di bawah **[MIT License](LICENSE)** — Copyright (c) 2026 Deni Iskandar.
- **Header SPF-Framework:** File header di dalam folder `SPF_API/` disediakan oleh **SPF-Framework (Track'n'Truck Devs)** dan tetap mengikuti lisensinya masing-masing.
- **Laporan Bug & Masukan:** Silakan buat laporan baru di tab **[Issues](https://github.com/iskandeni/SimpleHShifterOverlay/issues)**.
