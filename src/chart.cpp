#include "../include/chart.h"
#include <fstream>
#include <sstream>

std::vector<Note> loadChart(const std::string& filePath) {
    std::vector<Note> notes;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return notes;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream iss(line);
        float time;
        int lane;

        if (iss >> time >> lane) {
            if (lane >= 0 && lane < 4) {
                Note note;
                note.timestamp = time;
                note.lane = lane;
                note.hit = false;
                note.missed = false;
                notes.push_back(note);
            }
        }
    }

    file.close();
    return notes;
}

bool saveChart(const std::string& filePath, const std::vector<Note>& notes) {
    std::ofstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    file << "# Format: waktu(detik) jalur(0-3)\n";
    for (const Note& note : notes) {
        file << note.timestamp << " " << note.lane << "\n";
    }

    file.close();
    return true;
}