#pragma once
namespace SortStats {
    struct SortCounters {
        size_t comparisons_times = 0;
        size_t assignments_times = 0;
        void reset() { comparisons_times = 0; assignments_times = 0 ;}
        SortCounters operator+(const SortCounters& other) const {
            return { comparisons_times + other.comparisons_times, assignments_times + other.assignments_times };
        }

        SortCounters& operator+=(const SortCounters& other) {
            comparisons_times += other.comparisons_times;
            assignments_times += other.assignments_times;
            return *this;
        }
    };
}