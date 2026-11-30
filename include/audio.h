#ifndef AUDIO_H
#define AUDIO_H

bool initAndPlayMusic(const char* filePath);
bool isMusicPlaying();
float getMusicTimeSeconds();
void closeAudio();

#endif