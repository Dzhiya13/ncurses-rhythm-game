#include "../include/renderer.h"
#include <ncurses.h>

Renderer::Renderer() {
    // Konstruktor kosong
}

Renderer::~Renderer() {
    close();
}

void Renderer::init() {
    initscr();            // Inisialisasi layar ncurses
    cbreak();             // Matikan buffering line input
    noecho();             // Jangan tampilkan huruf yang diketik
    curs_set(0);          // Sembunyikan kursor
    start_color();        // Aktifkan warna
    
    // Inisialisasi warna dasar
    init_pair(1, COLOR_CYAN, COLOR_BLACK);   // Warna rel / border
    init_pair(2, COLOR_GREEN, COLOR_BLACK);  // Warna not / Perfect
    init_pair(3, COLOR_YELLOW, COLOR_BLACK); // Warna Good
}

void Renderer::close() {
    endwin(); // Mengembalikan terminal ke mode normal
}

void Renderer::clearScreen() {
    clear();
}

void Renderer::drawUI(int score, int combo) {
    // Buat bingkai/border game di layar
    attron(COLOR_PAIR(1));
    box(stdscr, 0, 0);
    
    // Tulis judul game & informasi skor
    mvprintw(2, 4, "=== SALAM BUUYAH RHYTHM GAME ===");
    mvprintw(4, 4, "Score : %d", score);
    mvprintw(5, 4, "Combo : %d", combo);
    
    // Gambar 4 jalur rel tempat not turun (menggunakan garis vertikal)
    for (int i = 10; i <= 20; i++) {
        mvprintw(i, 15, "|");
        mvprintw(i, 20, "|");
        mvprintw(i, 25, "|");
        mvprintw(i, 30, "|");
        mvprintw(i, 35, "|");
    }
    
    // Garis penanda tombol hit di bagian bawah
    mvprintw(21, 16, "  F   G    H    J");
    attroff(COLOR_PAIR(1));
}

void Renderer::drawNote(int lane, int y) {
    // Tentukan posisi X berdasarkan jalur (lane 0 sampai 3)
    int startX = 16 + (lane * 5);
    
    // Pastikan posisi y berada di dalam area rel (antara 10 sampai 20)
    if (y >= 10 && y <= 20) {
        attron(COLOR_PAIR(2));
        mvprintw(y, startX, "[O]"); // Simbol bentuk not yang turun
        attroff(COLOR_PAIR(2));
    }
}

void Renderer::showFeedback(const char* text) {
    // Menampilkan teks feedback (misal: "PERFECT!") di dekat area hit
    mvprintw(23, 16, "%-10s", text);
}

void Renderer::refreshScreen() {
    refresh(); // Refresh buffer ncurses agar tampil di layar terminal
}