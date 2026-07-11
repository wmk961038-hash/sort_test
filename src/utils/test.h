#pragma once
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
        test::SortFunc<FileIO::student_score> sorter_student_score;
    };

    struct SortInfo {
        SortMethod* method;
        std::string path;
        SortingResult* result;
    };

}