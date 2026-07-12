#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include "file_io.h"

namespace FileIO {
    struct StudentScore {
        int number;
        int total_score;
        int Chinese_score;
        int Math_score;
        int English_score;
        int Physics_score;
        int Chemistry_score;
    };
    enum class DataConfig {
        ASCENDING,
        DESCENDING,
        UNIFORM,
        NORMAL,
        SCORE
    };
    inline std::vector<int> ReadIntsFromFile(const std::string& filePath) {
        std::vector<int> result;
        std::ifstream file(filePath);
        int val;
        while (file >> val) {
            result.push_back(val);
        }
        return result;
    }

    inline std::vector<StudentScore> ReadStudentScoresFromFile(const std::string& filePath) {
        std::vector<StudentScore> result;
        std::ifstream file(filePath);
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            StudentScore s;
            std::istringstream iss(line);
            iss >> s.number >> s.Chinese_score >> s.Math_score
                >> s.English_score >> s.Physics_score >> s.Chemistry_score
                >> s.total_score;
            result.push_back(s);
        }
        return result;
    }

    inline const char* configName(DataConfig c) {
        switch (c) {
            case DataConfig::ASCENDING:  return "ascending";
            case DataConfig::DESCENDING: return "descending";
            case DataConfig::UNIFORM:    return "uniform";
            case DataConfig::NORMAL:     return "normal";
            case DataConfig::SCORE:      return "score";
        }
        return "unknown";
    }

    const size_t SCALES[] = { 1024, 2048, 4096, 8192, 16384, 32768, 65536 };
    const size_t SCALE_COUNT = sizeof(SCALES) / sizeof(SCALES[0]);

    inline std::string buildDataPath(const std::string& baseDir,DataConfig config,size_t scale,int index) {
        return baseDir + "/"+ configName(config)+ "/"+ std::to_string(scale) +"_"+ std::to_string(index)+ ".txt";
    }
}
