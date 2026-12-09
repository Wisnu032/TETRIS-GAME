// Khusus macOS/Linux. Mamakai ncurses.
// Kompilasi: g++ -std=c++11 tetris.cpp -lncurses -o tetris
// Jalankan: ./tetris
// Kontrol: panahkanan/kiri atau A/D bergerak, W/panah atas memutar, S/panah bawah turun, Spasi langsung jatuh cepat, P jeda, Q keluar.


#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>

const int ROWS = 20;
const int BOARD_COLS = 10;
const int MAX_SCORES = 100;

// 0 berarti kotak kosong. Angka 1 sampai 7 menunjukkan jenis balok.
int board[ROWS][BOARD_COLS];

// Bentuk balok ditulis dalam kotak 4 x 4. Angka 1 berarti ada bagian balok.
int shapes[7][4][4] = {
    { {0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0} }, // I
    { {0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0} }, // O
    { {0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0} }, // T
    { {0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0} }, // S
    { {1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0} }, // Z
    { {1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0} }, // J
    { {0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0} }  // L
};

int pieceType;
int nextPiece;
int pieceX;
int pieceY;
int rotation;
int score;
int lines;
int level;
int startingLevel;
int gameOver;
int paused;
int colorsEnabled = 0;
int highScores[MAX_SCORES];
std::string highScoreNames[MAX_SCORES];
std::string playerName = "Pemain";
int scoreCount = 0;
int scoreSaved = 0;

// Mengurutkan skor dari yang paling besar ke yang paling kecil.
void urutkanSkor() {
    for (int i = 0; i < scoreCount - 1; i++) {
        for (int j = 0; j < scoreCount - i - 1; j++) {
            if (highScores[j] < highScores[j + 1]) {
                int temp = highScores[j];
                highScores[j] = highScores[j + 1];
                highScores[j + 1] = temp;

                std::string tempName = highScoreNames[j];
                highScoreNames[j] = highScoreNames[j + 1];
                highScoreNames[j + 1] = tempName;
            }
        }
    }
}

// Membaca baris dengan format peringkat|nama|skor dari file.txt.
void bacaSkorDariFile() {
    std::ifstream file("file.txt");
    scoreCount = 0;

    if (!file.is_open()) return;

    std::string line;
    while (scoreCount < MAX_SCORES && std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::string::size_type firstSeparator = line.find('|');
        if (firstSeparator == std::string::npos) continue;
        std::string::size_type secondSeparator = line.find('|', firstSeparator + 1);
        if (secondSeparator == std::string::npos) continue;

        std::string name = line.substr(firstSeparator + 1,
                                       secondSeparator - firstSeparator - 1);
        std::string scoreText = line.substr(secondSeparator + 1);
        char *end = 0;
        long parsedScore = std::strtol(scoreText.c_str(), &end, 10);
        if (end == scoreText.c_str() || *end != '\0') continue;

        highScores[scoreCount] = static_cast<int>(parsedScore);
        highScoreNames[scoreCount] = name.empty() ? "Pemain" : name;
        scoreCount++;
    }

    file.close();
    urutkanSkor();
}

// Mencari posisi nama dan skor pemain di daftar peringkat.
int cariPosisiSkor(int target, const std::string &name) {
    for (int i = 0; i < scoreCount; i++) {
        if (highScores[i] == target && highScoreNames[i] == name) return i;
    }
    return -1;
}

// Menyimpan nama dan skor, lalu menulis ulang peringkat ke file.txt.
void simpanSkorKeFile() {
    if (scoreCount < MAX_SCORES) {
        highScores[scoreCount] = score;
        highScoreNames[scoreCount] = playerName;
        scoreCount++;
    } else if (score > highScores[scoreCount - 1]) {
        highScores[scoreCount - 1] = score;
        highScoreNames[scoreCount - 1] = playerName;
    }

    urutkanSkor();

    std::ofstream file("file.txt");
    if (!file.is_open()) return;

    file <<"peringkat|nama pemain|skor\n";
    for (int i = 0; i < scoreCount; i++)
        file << i + 1 << "|" << highScoreNames[i] << "|" << highScores[i] << "\n";

    file.close();
}
