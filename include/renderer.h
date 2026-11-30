#ifndef RENDERER_H
#define RENDERER_H

class Renderer {
public:
    Renderer();
    ~Renderer();

    void init();
    void close();
    void clearScreen();
    void drawUI(int score, int combo, float currentTime);
    void drawNote(int lane, int y);
    void showFeedback(const char* text);
    void refreshScreen();

private:
    bool initialized;
};

#endif