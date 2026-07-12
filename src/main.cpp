#include <iostream>
#include <unordered_map>
#include "utils/sort_stats.h"
#include "utils/file_io.h"
#include "utils/stability.h"
#include "utils/test.h"
#include "sorts/sort_wmk.h"
#include "sorts/sort_lzy.h"
#include "sorts/sort_tzy.h"
#include "sorts/sort_ltc.h"

using namespace std;

const string DATA_DIR = "D:/Projects/STU/SUMMER_2026/Sort_Summer/code/sort_test/data";

const vector<size_t> SIZES = { 1024, 2048, 4096, 8192, 16384, 32768, 65536 };

int main() {
    vector<test::DatasetInt> intDatasets;
    vector<test::DatasetScore> scoreDatasets;

    unordered_map<FileIO::DataConfig, int> configMaxIndex = {
        { FileIO::DataConfig::ASCENDING,  1 },
        { FileIO::DataConfig::DESCENDING, 1 },
        { FileIO::DataConfig::UNIFORM,    1 },
        { FileIO::DataConfig::NORMAL,     7 },
        { FileIO::DataConfig::SCORE,      1 }
    };

    for (const auto& pair : configMaxIndex) {
        FileIO::DataConfig cfg = pair.first;
        int maxIdx = pair.second;
        for (size_t s : SIZES) {
            for (int idx = 1; idx <= maxIdx; ++idx) {
                string path = FileIO::buildDataPath(DATA_DIR, cfg, s, idx);
                if (cfg == FileIO::DataConfig::SCORE) {
                    auto data = FileIO::ReadStudentScoresFromFile(path);
                    if (!data.empty()) {
                        scoreDatasets.push_back({ cfg, s, idx, data });
                    }
                } else {
                    auto data = FileIO::ReadIntsFromFile(path);
                    if (!data.empty()) {
                        intDatasets.push_back({ cfg, s, idx, data });
                    }
                }
            }
        }
    }

    cout << "Loaded " << intDatasets.size() << " int datasets, "
         << scoreDatasets.size() << " score datasets." << endl;

    test::SortSuite suites[] = {
        { "wmk", sort_wmk, sort_wmk_optimized, sort_wmk_struct, sort_wmk_struct_optimized },
        { "lzy", sort_lzy, sort_lzy_optimized, sort_lzy_struct, sort_lzy_struct_optimized },
        { "tzy", sort_tzy, sort_tzy_optimized, sort_tzy_struct, sort_tzy_struct_optimized },
        { "ltc", sort_ltc, sort_ltc_optimized, sort_ltc_struct, sort_ltc_struct_optimized },
    };

    test::RunAllSuites(suites, 4, intDatasets, scoreDatasets);

    return 0;
}
