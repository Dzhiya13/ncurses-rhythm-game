#ifndef RENDERER_H
#define RENDERER_H

#include <string>
#include <vector>

struct SongEntry {
    std::string title;
    std::string chartPath;
    std::string musicPath;
};

struct GameResult {
    std::string songTitle;
    std::string difficultyName;
    int score;
    int maxCombo;
    int totalHits;
    int totalNotes;
    float accuracy;
    std::string rank;
};

class Renderer {
public:
    Renderer();
    ~Renderer();

    void init();
    void close();
    void clearScreen();
    void drawMainMenu(const std::vector<SongEntry>& songs, int selectedIndex);
    void drawDifficultyMenu(const std::string& songTitle, int selectedDifficulty);
    void drawUI(int score, int combo, float currentTime);
    void drawNote(int lane, int y);
    void triggerLanePress(int lane);
    void updateAnimations(float deltaTime);
    void showFeedback(const char* text);
    void drawResultScreen(const GameResult& result);
    void refreshScreen();

private:
    bool initialized;
    float lanePulseTimer[4];
};

#endif