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
const std::string DATA_DIR = "D:/Projects/STU/SUMMER_2026/Sort_Summer/code/sort_test/data";//需要修改
vector<size_t> SizeOfData={1024,2048,4096,8192,16384,32768,65536};
int main() {
    vector<test::DatasInt> DatasetsInt;
    vector<test::DatasStudentScore> DatasetsStudentScore;
    unordered_map<FileIO::DataConfig,int> config_max_index={{FileIO::DataConfig::ASCENDING,1},{FileIO::DataConfig::DESCENDING,1},{FileIO::DataConfig::NORMAL,8},{FileIO::DataConfig::UNIFORM,1},{FileIO::DataConfig::SCORE,1}};
    for (const auto& pair : config_max_index) {
        FileIO::DataConfig CurrentConfig=pair.first;
        int CurrentMaxIndex=pair.second;
        for (int i=0;i<SizeOfData.size();i++) {
            for (int j=1;j<=CurrentMaxIndex;j++) {
                string Path = FileIO::buildDataPath(DATA_DIR,CurrentConfig,SizeOfData[i],j);
                if (CurrentConfig==FileIO::DataConfig::SCORE) {
                    vector<FileIO::StudentScore> CurrentDatas= FileIO::ReadStudentScoresFromFile(Path);
                    test::DatasStudentScore CurrentDatasStudentScore={FileIO::DataConfig::SCORE,j,SizeOfData[i],CurrentDatas};
                    DatasetsStudentScore.push_back(CurrentDatasStudentScore);
                }
                else {
                    vector<int> CurrentDatas= FileIO::ReadIntsFromFile(Path);
                    test::DatasInt CurrentDatasInt={CurrentConfig,j,SizeOfData[i],CurrentDatas};
                    DatasetsInt.push_back(CurrentDatasInt);
                }

            }
        }
    }
    return 0;
}
