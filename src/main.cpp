#include "audio.h"
#include "chart.h"
#include "renderer.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <ncurses.h>
#include <string>
#include <thread>
#include <vector>

namespace {
enum class GameState {
    MAIN_MENU,
    DIFFICULTY_MENU,
    PLAYING,
    RESULT_SCREEN
};

int laneFromKey(int ch) {
    switch (ch) {
        case 'd':
        case 'D':
            return 0;
        case 'f':
        case 'F':
            return 1;
        case 'j':
        case 'J':
            return 2;
        case 'k':
        case 'K':
            return 3;
        default:
            return -1;
    }
}

bool isEnterKey(int ch) {
    return ch == '\n' || ch == '\r' || ch == KEY_ENTER;
}

std::string calculateRank(float accuracy) {
    if (accuracy >= 100.0f) return "SS";
    if (accuracy >= 95.0f) return "S";
    if (accuracy >= 90.0f) return "A";
    if (accuracy >= 80.0f) return "B";
    if (accuracy >= 70.0f) return "C";
    if (accuracy >= 60.0f) return "D";
    if (accuracy >= 50.0f) return "E";
    return "F";
}

float getApproachTimeByDifficulty(int difficultyIndex) {
    return (difficultyIndex == 1) ? 0.6f : 1.0f;
}

std::string getDifficultyLabel(int difficultyIndex) {
    return (difficultyIndex == 1) ? "Sulit" : "Medium";
}
}

int main() {
    std::vector<SongEntry> songs = {
        {"Track 01 - Sample Song", "assets/chart_lagu.txt", "assets/lagu.mp3"},
        {"Track 02 - Second Song", "assets/chart_lagu2.txt", "assets/lagu2.mp3"}
    };

    Renderer renderer;
    renderer.init();

    GameState state = GameState::MAIN_MENU;
    int selectedSong = 0;
    int selectedDifficulty = 0;
    bool appRunning = true;

    GameResult lastResult{};

    while (appRunning) {
        if (state == GameState::MAIN_MENU) {
            int maxIndex = static_cast<int>(songs.size());
            int ch = getch();
            while (ch != ERR) {
                if (ch == 'w' || ch == 'W' || ch == KEY_UP) {
                    selectedSong = (selectedSong - 1 + (maxIndex + 1)) % (maxIndex + 1);
                } else if (ch == 's' || ch == 'S' || ch == KEY_DOWN) {
                    selectedSong = (selectedSong + 1) % (maxIndex + 1);
                } else if (isEnterKey(ch)) {
                    if (selectedSong == maxIndex) {
                        appRunning = false;
                    } else {
                        selectedDifficulty = 0;
                        state = GameState::DIFFICULTY_MENU;
                    }
                    break;
                }
                ch = getch();
            }

            renderer.clearScreen();
            renderer.drawMainMenu(songs, selectedSong);
            renderer.refreshScreen();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        } else if (state == GameState::DIFFICULTY_MENU) {
            int ch = getch();
            while (ch != ERR) {
                if (ch == 'w' || ch == 'W' || ch == KEY_UP || ch == 's' || ch == 'S' || ch == KEY_DOWN) {
                    selectedDifficulty = (selectedDifficulty == 0) ? 1 : 0;
                } else if (ch == 'b' || ch == 'B' || ch == 27) {
                    state = GameState::MAIN_MENU;
                    break;
                } else if (isEnterKey(ch)) {
                    state = GameState::PLAYING;
                    break;
                }
                ch = getch();
            }

            renderer.clearScreen();
            renderer.drawDifficultyMenu(songs[selectedSong].title, selectedDifficulty);
            renderer.refreshScreen();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        } else if (state == GameState::PLAYING) {
            const SongEntry& currentSong = songs[selectedSong];
            std::vector<Note> notes = loadChart(currentSong.chartPath);

            if (notes.empty()) {
                renderer.close();
                std::printf("Gagal memuat chart dari '%s' atau chart kosong.\n", currentSong.chartPath.c_str());
                return 1;
            }

            bool audioOk = initAndPlayMusic(currentSong.musicPath.c_str());

            const float approachTime = getApproachTimeByDifficulty(selectedDifficulty);
            const int spawnY = 10;
            const int hitY = 20;
            const float hitWindowSec = 0.18f;
            const float missWindowSec = 0.22f;

            int score = 0;
            int combo = 0;
            int maxCombo = 0;
            int totalHits = 0;
            int totalNotes = static_cast<int>(notes.size());
            int perfectCount = 0;
            int goodCount = 0;
            int missCount = 0;
            std::string feedback = audioOk ? "READY!" : "NO AUDIO (TIMER)";

            auto fallbackStart = std::chrono::steady_clock::now();
            bool playing = true;

            auto prevFrame = std::chrono::steady_clock::now();

            while (playing && appRunning) {
                auto frameStart = std::chrono::steady_clock::now();
                float deltaTime = std::chrono::duration<float>(frameStart - prevFrame).count();
                prevFrame = frameStart;

                renderer.updateAnimations(deltaTime);

                float currentTime = 0.0f;
                if (audioOk) {
                    currentTime = getMusicTimeSeconds();
                    if (!isMusicPlaying() && currentTime > 1.0f) {
                        playing = false;
                    }
                } else {
                    std::chrono::duration<float> elapsed = frameStart - fallbackStart;
                    currentTime = elapsed.count();
                }

                int ch = getch();
                while (ch != ERR) {
                    if (ch == 'q' || ch == 'Q') {
                        playing = false;
                        break;
                    }

                    int pressedLane = laneFromKey(ch);
                    if (pressedLane != -1) {
                        int bestIdx = -1;
                        float bestDiff = hitWindowSec;

                        renderer.triggerLanePress(pressedLane);

                        for (size_t i = 0; i < notes.size(); ++i) {
                            if (!notes[i].hit && !notes[i].missed && notes[i].lane == pressedLane) {
                                float diff = std::fabs(notes[i].timestamp - currentTime);
                                if (diff <= bestDiff) {
                                    bestDiff = diff;
                                    bestIdx = static_cast<int>(i);
                                }
                            }
                        }

                        if (bestIdx != -1) {
                            notes[bestIdx].hit = true;
                            totalHits++;
                            combo++;
                            if (combo > maxCombo) {
                                maxCombo = combo;
                            }

                            if (bestDiff <= 0.8f) {
                                perfectCount++;
                                score += 100 + (combo * 5);
                                feedback = "PERFECT!";
                            } else {
                                goodCount++;
                                score += 50 + (combo * 2);
                                feedback = "GOOD!";
                            }
                        }
                    }
                    ch = getch();
                }

                renderer.clearScreen();
                renderer.drawUI(score, combo, currentTime);

                for (Note& note : notes) {
                    if (note.hit || note.missed) {
                        continue;
                    }

                    if (currentTime > note.timestamp + missWindowSec) {
                        note.missed = true;
                        missCount++;
                        combo = 0;
                        feedback = "MISS!";
                        continue;
                    }

                    float timeUntilHit = note.timestamp - currentTime;
                    if (timeUntilHit <= approachTime && timeUntilHit >= -missWindowSec) {
                        float progress = 1.0f - (timeUntilHit / approachTime);
                        progress = std::clamp(progress, 0.0f, 1.2f);
                        int noteY = spawnY + static_cast<int>(progress * (hitY - spawnY));
                        renderer.drawNote(note.lane, noteY);
                    }
                }

                renderer.showFeedback(feedback.c_str());
                renderer.refreshScreen();

                std::this_thread::sleep_for(std::chrono::milliseconds(16));
            }

            closeAudio();
            
            int judgedNotes = perfectCount + goodCount + missCount;
            float weightedHits = static_cast<float>(perfectCount) + (static_cast<float>(goodCount) * 0.5f);
            float accuracy = (judgedNotes > 0)
                ? (weightedHits / static_cast<float>(judgedNotes)) * 100.0f
                : 0.0f;

            lastResult = GameResult{
                currentSong.title,
                getDifficultyLabel(selectedDifficulty),
                score,
                maxCombo,
                totalHits,
                totalNotes,
                accuracy,
                calculateRank(accuracy)
            };

            state = GameState::RESULT_SCREEN;
        } else if (state == GameState::RESULT_SCREEN) {
            int ch = getch();
            while (ch != ERR) {
                if (isEnterKey(ch) || ch == ' ') {
                    state = GameState::MAIN_MENU;
                    break;
                }
                ch = getch();
            }

            renderer.clearScreen();
            renderer.drawResultScreen(lastResult);
            renderer.refreshScreen();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    }

    renderer.close();
    return 0;
}