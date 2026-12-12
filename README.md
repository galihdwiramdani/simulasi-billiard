# Simulasi Billiard (8-Ball Mode Solo)

![C++](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-2.4.2-8CC445)
![Dev-C++](https://img.shields.io/badge/Dev--C%2B%2B-5.11-orange)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)

Simulasi permainan biliar 2D untuk satu pemain, dibuat dengan **C++** dan **SFML 2.4.2** sebagai proyek mata kuliah **Desain dan Pemrograman Berorientasi Objek (DPBO)**. Pemain membidik dengan mouse, mengatur tenaga pukulan, lalu memasukkan 15 bola warna ke enam lubang dan menutup permainan dengan bola 8.

## Daftar Isi
- [Fitur](#fitur)
- [Cara Bermain](#cara-bermain)
- [Kontrol](#kontrol)
- [Persyaratan](#persyaratan)
- [Cara Menjalankan](#cara-menjalankan)
- [Struktur Repository](#struktur-repository)
- [Rancangan Class](#rancangan-class)
- [Pemecahan Masalah](#pemecahan-masalah)
- [Batasan](#batasan)
- [Tim Pengembang](#tim-pengembang)

## Fitur
- **Fisika bola:** gerak dengan gesekan, pantulan pada bantalan, dan tumbukan antarbola.
- **Kontrol mouse:** arah bidik mengikuti kursor, tenaga diatur dengan menahan dan menarik klik kiri.
- **Panduan bidik:** garis merah (arah bidik), titik pink (titik kontak), dan garis kuning (lintasan bola sasaran).
- **Enam lubang:** bola yang masuk hilang dari meja dan menghitung sisa target.
- **Aturan 8-ball mode solo:** penilaian setiap tembakan, pelanggaran, serta hasil menang atau kalah.
- **Tampilan:** menu utama, halaman Cara Bermain, panel info (pemain, sisa bola target, tembakan, waktu), pesan hasil tembakan, dan layar akhir.
- **Layar penuh:** tombol F11 atau tombol FULL, dengan perbandingan tampilan tetap terjaga.

## Cara Bermain
Permainan dimainkan oleh **satu pemain** tanpa lawan atau bot. Tujuannya memasukkan seluruh 15 bola warna ke enam lubang.

| Kejadian pada satu tembakan | Hasil |
|---|---|
| Bola warna masuk | Permainan lanjut; sisa target berkurang |
| Tidak ada bola masuk | Permainan lanjut |
| Bola putih tidak mengenai bola apa pun | Pelanggaran |
| Bola putih masuk lubang | Pelanggaran; bola putih dikembalikan ke meja |
| Semua bola warna habis, lalu bola 8 masuk | **Menang** |
| Bola 8 masuk, masih ada target, bola putih mengenai bola lain lebih dulu (tumbukan berantai) | **Menang** |
| Bola 8 masuk, masih ada target, bola putih mengenai bola 8 lebih dulu (sengaja) | **Kalah** |
| Bola putih dan bola 8 masuk bersamaan | **Kalah** |

## Kontrol
| Aksi | Fungsi |
|---|---|
| Gerakkan mouse | Mengatur arah bidik |
| Tahan klik kiri, tarik menjauhi arah bidik | Mengatur tenaga pukulan |
| Lepas klik kiri | Memukul bola putih |
| `R` atau tombol **Susun Ulang** | Memulai permainan baru |
| `Esc` atau tombol **<** | Kembali ke menu |
| `F11` atau tombol **FULL** | Layar penuh / jendela |
| Tombol **GARIS BIDIK** | Menampilkan atau menyembunyikan panduan bidik |

## Persyaratan
- Windows
- [Dev-C++ 5.11](https://sourceforge.net/projects/orwelldevcpp/) dengan compiler **TDM-GCC 4.9.2 64-bit**
- [SFML 2.4.2](https://www.sfml-dev.org/download/sfml/2.4.2/) versi **GCC 4.9.2 TDM (64-bit)**

## Cara Menjalankan
1. Unduh repository ini (**Code > Download ZIP**) lalu ekstrak, atau jalankan `git clone <url-repository>`.
2. Ekstrak SFML 2.4.2, misalnya ke `C:\SFML-2.4.2\SFML-2.4.2`.
3. Buka `Source_Code/Simulasi_Billiard_Solo.dev` dengan Dev-C++.
4. Buka **Project > Project Options > Directories** dan pastikan:
   - **Include Directories** berisi folder `include` SFML **dan** folder `include` milik proyek ini,
   - **Library Directories** berisi folder `lib` SFML.
5. Pada tab **Parameters**, pastikan opsi compiler `-std=c++11` dan linker `-lsfml-graphics -lsfml-window -lsfml-system -lopengl32 -lwinmm -lgdi32` terpasang.
6. Jalankan **Execute > Rebuild All**, lalu **Execute > Run**.
7. Tiga DLL SFML (`sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`) sudah disediakan di folder `Source_Code`. Jika memakai SFML versi lain, salin DLL dari folder `bin` SFML Anda.

> Setelah mengubah file `.hpp`, selalu pakai **Rebuild All**. Dev-C++ tidak mengompilasi ulang file lain secara otomatis, dan hal ini dapat membuat program menampilkan jendela putih lalu menutup sendiri.

## Struktur Repository
```
simulasi-billiard/
├── docs/
│   ├── images/                                 Dokumentasi tangkapan layar aplikasi
│   │   ├── Cara Bermain.png
│   │   ├── Menu Utama.png
│   │   ├── Pengaktifan Fitur Tertentu.png
│   │   ├── Tampilan Arena.jpeg
│   │   ├── Tampilan kalah.jpeg
│   │   └── Tampilan Menang.jpeg
│   └── CATATAN_Billiard.txt                    Catatan konsep, aturan, dan konfigurasi
├── Source_Code/
│   ├── include/                                Berkas header (.hpp)
│   ├── src/                                    Berkas sumber (.cpp)
│   ├── sfml-graphics-2.dll                     DLL SFML Graphics
│   ├── sfml-system-2.dll                       DLL SFML System
│   ├── sfml-window-2.dll                       DLL SFML Window
│   └── Simulasi_Billiard_Solo.dev              Berkas proyek Dev-C++
├── .gitignore
└── README.md
```

## Rancangan Class
| Class / modul | Tanggung jawab |
|---|---|
| `PoolBall` | Posisi, kecepatan, status aktif, gerak, pantulan, tumbukan, dan tampilan bola berputar |
| `Cushion` | Bantalan meja |
| `Pocket` | Lubang dan pengujian apakah bola masuk |
| `TableArena` | Menyusun meja, bantalan, dan enam lubang |
| `Rack` | Menyusun 15 bola dalam bentuk segitiga |
| `ShotCue` | Tongkat pemukul |
| `MouseController` | Input mouse: arah bidik dan tenaga |
| `AimGuide` | Garis bidik, titik kontak, dan lintasan bola sasaran |
| `SimulationController` | Pukulan, langkah fisika, deteksi lubang, dan catatan tembakan (`ShotReport`) |
| `GameRules` | Penilaian tembakan, pelanggaran, serta menang atau kalah |
| `GameHud` | Panel info, pesan, tombol, dan layar akhir |
| `MenuScreen` | Menu utama dan halaman Cara Bermain |
| `Ui`, `Theme` | Fungsi gambar bersama dan palet warna |
| `Constants` | Seluruh konstanta ukuran dan fisika |
| `main.cpp` | Game loop dan penghubung seluruh class |

Alur satu tembakan: pemain memukul, `SimulationController` menjalankan fisika dan mencatat bola yang masuk pada `ShotReport`, lalu setelah semua bola berhenti `GameRules` menilai hasilnya.

## Pemecahan Masalah
| Masalah | Penyebab dan solusi |
|---|---|
| `Constants.hpp: No such file or directory` | Folder `include` proyek belum ada di Include Directories (langkah 4) |
| `SFML/Graphics.hpp: No such file or directory` | Folder `include` SFML belum diatur di Project Options |
| Jendela putih lalu menutup sendiri | Jalankan **Rebuild All** |
| `sfml-graphics-2.dll was not found` | Salin tiga DLL SFML ke folder yang sama dengan file `.exe` |
| Program tidak mau terbuka atau gagal dilink | Pastikan SFML dan compiler sama-sama 64-bit (TDM-GCC 4.9.2) |

## Batasan
- Hanya satu pemain; tidak ada bot dan tidak ada multiplayer.
- Pembagian bola solid dan stripes serta giliran antarpemain tidak diterapkan.
- Tidak ada efek putaran pada bola putih dan tidak ada suara.
- Pelanggaran hanya menghasilkan pesan dan pengembalian bola putih, tanpa penalti.

## Tim Pengembang
| Nama | NIM |
|---|---|
| Galih Dwi Ramdani | 1313625061 |
| Kaysa Az-zahra Putri | 1313625056 |
| Alya Naurah Fahria | 1313625066 |

Dosen pengampu: Ir. Samudra Adi Guna, M.T.
Program Studi Ilmu Komputer, FMIPA, Universitas Negeri Jakarta, 2026.
