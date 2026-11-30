#define MINIAUDIO_IMPLEMENTATION
#include "../include/miniaudio.h"
#include "../include/audio.h"

namespace {
ma_engine engine;
ma_sound music;
bool isAudioInitialized = false;
}

bool initAndPlayMusic(const char* filePath) {
    if (isAudioInitialized) {
        closeAudio();
    }

    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        return false;
    }

    if (ma_sound_init_from_file(&engine, filePath, 0, NULL, NULL, &music) != MA_SUCCESS) {
        ma_engine_uninit(&engine);
        return false;
    }

    ma_sound_start(&music);
    isAudioInitialized = true;
    return true;
}

bool isMusicPlaying() {
    if (!isAudioInitialized) {
        return false;
    }
    return ma_sound_is_playing(&music) == MA_TRUE;
}

float getMusicTimeSeconds() {
    if (!isAudioInitialized) {
        return 0.0f;
    }

    float cursorSeconds = 0.0f;
    if (ma_sound_get_cursor_in_seconds(&music, &cursorSeconds) == MA_SUCCESS) {
        return cursorSeconds;
    }
    return 0.0f;
}

void closeAudio() {
    if (isAudioInitialized) {
        ma_sound_uninit(&music);
        ma_engine_uninit(&engine);
        isAudioInitialized = false;
    }
}