#pragma once
#include <vector>
#include <cstddef>
#include "../utils/sort_stats.h"
#include "../utils/file_io.h"

void sort_wmk(std::vector<int> arr, size_t n, SortStats::SortCounters* counters);
void sort_wmk_optimized(std::vector<int> arr, size_t n, SortStats::SortCounters* counters);
void sort_wmk_struct(std::vector<FileIO::student_score> arr, size_t n, SortStats::SortCounters* counters);
void sort_wmk_struct_optimized(std::vector<FileIO::student_score> arr, size_t n, SortStats::SortCounters* counters);

inline void sort_wmk(std::vector<int> arr, size_t n, SortStats::SortCounters* counters) {
    counters->reset();
    for (size_t i = 0; i + 1 < n; ++i) {
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times + 3;
            }
        }
    }
}

inline void sort_wmk_optimized(std::vector<int> arr, size_t n, SortStats::SortCounters* counters) {
    counters->reset();
    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times += 3;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

inline void sort_wmk_struct(std::vector<FileIO::student_score> arr, size_t n,
                            SortStats::SortCounters* counters) {
    counters->reset();
    for (size_t i = 0; i + 1 < n; ++i) {
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j].total_score > arr[j + 1].total_score) {
                FileIO::student_score temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times += 3;
            }
        }
    }
}

inline void sort_wmk_struct_optimized(std::vector<FileIO::student_score> arr, size_t n,
                                      SortStats::SortCounters* counters) {
    counters->reset();
    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j].total_score > arr[j + 1].total_score) {
                FileIO::student_score temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times += 3;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}
