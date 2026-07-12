#pragma once
#include <variant>

namespace test {
    template <typename T>
    using SortFunc = void(*)(std::vector<T>& arr, size_t n, SortStats::SortCounters* counters);
    struct SortingResult {
        SortStats::SortCounters sortCounters;
        double total_time;
        size_t PeakWorkingSetSize;
    };
    struct SortMethod {
        test::SortFunc<int> sorter_int;
        test::SortFunc<FileIO::StudentScore> sorter_student_score;
    };

    struct SortInfo {
        SortMethod* method;
        std::string path;
        SortingResult* result;
    };

    struct DatasInt {
        FileIO::DataConfig config;
        int index;
        size_t size;
        std::vector<int> elements;
    };
    struct DatasStudentScore {
        FileIO::DataConfig config;
        int index;
        size_t size;
        std::vector<FileIO::StudentScore> elements;
    };
}
