#include "renderer.h"
#include <ncurses.h>

Renderer::Renderer() : initialized(false) {
    for (int i = 0; i < 4; ++i) {
        lanePulseTimer[i] = 0.0f;
    }
}

Renderer::~Renderer() {
    close();
}

void Renderer::init() {
    if (initialized) {
        return;
    }

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_CYAN, COLOR_BLACK);   
        init_pair(2, COLOR_GREEN, COLOR_BLACK); 
        init_pair(3, COLOR_YELLOW, COLOR_BLACK); 
        init_pair(4, COLOR_RED, COLOR_BLACK);    
    }

    initialized = true;
}

void Renderer::close() {
    if (initialized) {
        endwin();
        initialized = false;
    }
}

void Renderer::clearScreen() {
    if (!initialized) {
        return;
    }
    erase();
}

void Renderer::triggerLanePress(int lane) {
    if (lane >= 0 && lane < 4) {
        lanePulseTimer[lane] = 0.12f;
    }
}

void Renderer::updateAnimations(float deltaTime) {
    for (int i = 0; i < 4; ++i) {
        if (lanePulseTimer[i] > 0.0f) {
            lanePulseTimer[i] -= deltaTime;
            if (lanePulseTimer[i] < 0.0f) {
                lanePulseTimer[i] = 0.0f;
            }
        }
    }
}

void Renderer::drawMainMenu(const std::vector<SongEntry>& songs, int selectedIndex) {
    if (!initialized) {
        return;
    }

    attron(COLOR_PAIR(1));
    box(stdscr, 0, 0);
    mvprintw(2, 4, "=== SALAM BUUYAH RHYTHM GAME ===");
    mvprintw(4, 4, "Pilih Lagu:");
    attroff(COLOR_PAIR(1));

    int exitIndex = static_cast<int>(songs.size());
    for (size_t i = 0; i < songs.size(); ++i) {
        int row = 6 + static_cast<int>(i);
        if (static_cast<int>(i) == selectedIndex) {
            attron(COLOR_PAIR(2) | A_BOLD);
            mvprintw(row, 6, "> %s", songs[i].title.c_str());
            attroff(COLOR_PAIR(2) | A_BOLD);
        } else {
            mvprintw(row, 6, "  %s", songs[i].title.c_str());
        }
    }

    int exitRow = 6 + exitIndex + 1;
    if (selectedIndex == exitIndex) {
        attron(COLOR_PAIR(4) | A_BOLD);
        mvprintw(exitRow, 6, "> Keluar");
        attroff(COLOR_PAIR(4) | A_BOLD);
    } else {
        mvprintw(exitRow, 6, "  Keluar");
    }

    attron(COLOR_PAIR(1));
    mvprintw(exitRow + 3, 4, "[W/S] Navigasi | [Enter] Pilih");
    attroff(COLOR_PAIR(1));
}

void Renderer::drawDifficultyMenu(const std::string& songTitle, int selectedDifficulty) {
    if (!initialized) {
        return;
    }

    const char* difficulties[] = {
        "Medium",
        "Sulit"
    };

    attron(COLOR_PAIR(1));
    box(stdscr, 0, 0);
    mvprintw(2, 4, "=== PILIH TINGKAT KESULITAN ===");
    mvprintw(4, 4, "Lagu terpilih: %s", songTitle.c_str());
    attroff(COLOR_PAIR(1));

    for (int i = 0; i < 2; ++i) {
        int row = 7 + (i * 2);
        if (i == selectedDifficulty) {
            attron(COLOR_PAIR(2) | A_BOLD);
            mvprintw(row, 6, "> %s", difficulties[i]);
            attroff(COLOR_PAIR(2) | A_BOLD);
        } else {
            mvprintw(row, 6, "  %s", difficulties[i]);
        }
    }

    attron(COLOR_PAIR(1));
    mvprintw(13, 4, "[W/S] Pilih | [Enter] Mulai | [B] Kembali");
    attroff(COLOR_PAIR(1));
}

void Renderer::drawUI(int score, int combo, float currentTime) {
    if (!initialized) {
        return;
    }

    attron(COLOR_PAIR(1));
    box(stdscr, 0, 0);

    mvprintw(2, 4, "=== SALAM BUUYAH RHYTHM GAME ===");
    mvprintw(4, 4, "Score : %d", score);
    mvprintw(5, 4, "Combo : %d", combo);
    mvprintw(6, 4, "Time  : %.2fs", currentTime);
    mvprintw(8, 4, "Tekan D, F, J, K | Q untuk akhiri");

    for (int i = 10; i <= 20; i++) {
        mvprintw(i, 15, "|");
        mvprintw(i, 20, "|");
        mvprintw(i, 25, "|");
        mvprintw(i, 30, "|");
        mvprintw(i, 35, "|");
    }

    mvprintw(21, 16, "  D    F    J    K");
    attroff(COLOR_PAIR(1));
    mvprintw(20, 15, "+----+----+----+----+");
    attroff(COLOR_PAIR(1));

    const char keys[4] = {'D', 'F', 'J', 'K'};
    for (int lane = 0; lane < 4; ++lane) {
        int startX = 16 + (lane * 5);
        if (lanePulseTimer[lane] > 0.0f) {
            attron(COLOR_PAIR(3) | A_BOLD);
            mvprintw(20, startX - 1, "(   )");
            mvprintw(21, startX, " %c ", keys[lane]);
            attroff(COLOR_PAIR(3) | A_BOLD);
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(20, startX, "---");
            mvprintw(21, startX, " %c ", keys[lane]);
            attroff(COLOR_PAIR(1));
        }
    }
}

void Renderer::drawNote(int lane, int y) {
    if (!initialized || lane < 0 || lane > 3) {
        return;
    }

    int startX = 16 + (lane * 5);
    if (y >= 10 && y <= 20) {
        attron(COLOR_PAIR(2));
        mvprintw(y, startX, "[O]");
        attroff(COLOR_PAIR(2));
    }
}

void Renderer::showFeedback(const char* text) {
    if (!initialized) {
        return;
    }

    attron(COLOR_PAIR(3));
    mvprintw(23, 16, "%-12s", text);
    attroff(COLOR_PAIR(3));
}

void Renderer::drawResultScreen(const GameResult& result) {
    if (!initialized) {
        return;
    }

    attron(COLOR_PAIR(1));
    box(stdscr, 0, 0);
    mvprintw(2, 4, "=== HASIL AKHIR PERMAINAN ===");
    mvprintw(4, 4, "Lagu         : %s", result.songTitle.c_str());
    mvprintw(5, 4, "Kesulitan    : %s", result.difficultyName.c_str());
    attroff(COLOR_PAIR(1));

    mvprintw(7, 4, "Skor         : %d", result.score);
    mvprintw(8, 4, "Max Combo    : %d", result.maxCombo);
    mvprintw(9, 4, "Total Hit    : %d / %d", result.totalHits, result.totalNotes);
    mvprintw(10, 4, "Akurasi      : %.2f%%", result.accuracy);
    mvprintw(12, 4, "Perfect Hit   : %d", result.perfectCount);
    mvprintw(13, 4, "Good Hit      : %d", result.goodCount);
    mvprintw(14, 4, "Miss Hit      : %d", result.missCount);

    int rankColor = (result.rank == "F" || result.rank == "E") ? 4 : 3;
    attron(COLOR_PAIR(rankColor) | A_BOLD);
    mvprintw(12, 4, "RANK         : %s", result.rank.c_str());
    attroff(COLOR_PAIR(rankColor) | A_BOLD);

    attron(COLOR_PAIR(1));
    mvprintw(15, 4, "[Enter / Space] Kembali ke Main Menu");
    attroff(COLOR_PAIR(1));
}

void Renderer::refreshScreen() {
    if (!initialized) {
        return;
    }
    refresh();
}