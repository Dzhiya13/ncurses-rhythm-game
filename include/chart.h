#ifndef CHART_H
#define CHART_H
#include <vector>
#include <string>

struct Note {
    float timestamp; 
    int lane;        
    bool hit;        
};

std::vector<Note> loadChart(const std::string& filePath);

bool saveChart(const std::string& filePath, const std::vector<Note>& notes);

#endif