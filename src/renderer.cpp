#include "renderer.h"
#include <ncurses.h>

Renderer::Renderer() : initialized(false) {}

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
        init_pair(1, COLOR_CYAN, COLOR_BLACK);   // Border & rel
        init_pair(2, COLOR_GREEN, COLOR_BLACK);  // Not aktif
        init_pair(3, COLOR_YELLOW, COLOR_BLACK); // Feedback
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
    mvprintw(8, 4, "Tekan F, G, H, J | Q untuk keluar");

    for (int i = 10; i <= 20; i++) {
        mvprintw(i, 15, "|");
        mvprintw(i, 20, "|");
        mvprintw(i, 25, "|");
        mvprintw(i, 30, "|");
        mvprintw(i, 35, "|");
    }

    mvprintw(21, 16, "  F    G    H    J");
    attroff(COLOR_PAIR(1));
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

void Renderer::refreshScreen() {
    if (!initialized) {
        return;
    }
    refresh();
}