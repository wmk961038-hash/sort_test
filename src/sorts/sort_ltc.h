#pragma once
#include "../utils/sort_stats.h"
#include "../utils/stability.h"
#include "../utils/test.h"
using namespace SortStats;
void sort_ltc(int* arr, size_t n, SortCounters* counters);
void sort_ltc_optimized(int* arr, size_t n, SortCounters* counters);
void sort_ltc_struct(FileIO::student_score* arr, size_t n, SortCounters* counters);
void sort_ltc_struct_optimized(IndexedScore* arr, size_t n, SortCounters* counters);

inline void sort_ltc(int* arr, size_t n, SortCounters* counters) {
    for (size_t i = 0; i + 1 < n; ++i) {
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times += 3;
            }
        }
    }
}

inline void sort_ltc_optimized(int* arr, size_t n, SortCounters* counters) {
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

inline void sort_ltc_struct(IndexedScore* arr, size_t n, SortCounters* counters) {
    for (size_t i = 0; i + 1 < n; ++i) {
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j].data.total_score > arr[j + 1].data.total_score) {
                IndexedScore temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times += 3;
            }
        }
    }
}

inline void sort_ltc_struct_optimized(IndexedScore* arr, size_t n, SortCounters* counters) {
    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 + i < n; ++j) {
            counters->comparisons_times++;
            if (arr[j].data.total_score > arr[j + 1].data.total_score) {
                IndexedScore temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                counters->assignments_times += 3;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}
