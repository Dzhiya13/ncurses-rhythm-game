#ifndef CHART_H
#define CHART_H

#include <string>
#include <vector>

struct Note {
    float timestamp;
    int lane;
    bool hit = false;
    bool missed = false;
};

std::vector<Note> loadChart(const std::string& filePath);
bool saveChart(const std::string& filePath, const std::vector<Note>& notes);

#endif