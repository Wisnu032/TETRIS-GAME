# Tetris Terminal (C++ + ncurses)

Game Tetris klasik yang dijalankan di terminal menggunakan library **ncurses**.

## Fitur

- 7 jenis balok (I, O, T, S, Z, J, L)
- Rotasi, gerakan kiri/kanan, soft drop, hard drop
- Level (Mudah / Sedang / Sulit) dengan kecepatan jatuh berbeda
- Sistem skor berdasarkan jumlah baris yang dihapus
- High score disimpan di `file.txt`
- Preview balok berikutnya
- Mode jeda (Pause)
- Warna berbeda untuk setiap jenis balok

## Cara Kompilasi & Menjalankan

**Persyaratan:**
- Compiler C++ (g++)
- Library ncurses

```bash
# Kompilasi
g++ -std=c++11 tetris.cpp -lncurses -o tetris

# Jalankan
./tetris
```

**Catatan:** Terminal minimal 48 kolom × 24 baris.

## Kontrol

| Tombol | Fungsi |
|--------|--------|
| ← / A | Gerak ke kiri |
| → / D | Gerak ke kanan |
| ↑ / W | Putar balok |
| ↓ / S | Soft drop (turun cepat) |
| Spasi | Hard drop (langsung jatuh) |
| P | Jeda / lanjutkan |
| Q / Esc | Keluar |
| R | Main lagi (setelah Game Over) |

## Alur Permainan

1. Masukkan nama pemain (maks. 20 karakter)
2. Pilih level awal (1 = Mudah, 2 = Sedang, 3 = Sulit)
3. Mainkan Tetris
4. Setelah Game Over, skor otomatis disimpan ke `file.txt`
5. Tekan **R** untuk bermain lagi atau **Q** untuk keluar

## Sistem Skor

- 1 baris: 100 × level
- 2 baris: 300 × level
- 3 baris: 500 × level
- 4 baris (Tetris): 800 × level
- Soft drop: +1 per baris
- Hard drop: +2 per baris

Level naik otomatis setiap 5 baris berhasil dihapus (maksimal level 3).

## Pembagian Tugas Anggota

| Nama | NIM | Tugas |
|------|-----|-------|
| **Riska Puspitasari** | 2617053002 | Data & Sistem Skor (baris 1–133)<br>• Konstanta, array papan, bentuk balok<br>• `urutkanDaftarSkor()`, `bacaDaftarSkor()`, `cariPeringkatSkor()`, `simpanDaftarSkor()` |
| **Rizki Wisnu Perdana** | 2617053008 | Logika Inti (baris 135–262)<br>• Warna balok, rotasi, deteksi tabrakan<br>• Munculkan balok, hapus baris, tempel balok, reset permainan |
| **Aryandika Saragi** | 2617053014 | Tampilan (baris 264–395)<br>• Menu pilih level<br>• Fungsi menggambar balok & papan<br>• Tampilan skor, next piece, game over, high score |
| **Dimas Prastiyo** | 2617053007 | Kontrol & Program Utama (baris 397–507)<br>• `prosesTombol()` (input pemain)<br>• Game loop (`mainkanTetris`)<br>• Fungsi `main()` (inisialisasi ncurses & alur program) |

## Struktur File

```
.
├── tetris.cpp      # Kode sumber utama
├── file.txt        # File high score (dibuat otomatis)
└── README.md       # Dokumentasi ini
```

## Anggota Kelompok

- Rizki Wisnu Perdana (2617053008)
- Dimas Prastiyo (2617053007)
- Riska Puspitasari (2617053002)
- Aryandika Saragi (2617053014)
