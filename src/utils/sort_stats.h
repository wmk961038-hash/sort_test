#pragma once
namespace SortStats {
    struct SortCounters {
        size_t comparisons_times = 0;
        size_t assignments_times = 0;
        size_t peak_memory_bytes = 0;
        void reset() { comparisons_times = 0; assignments_times = 0; peak_memory_bytes = 0; }
        SortCounters operator+(const SortCounters& other) const {
            return { comparisons_times + other.comparisons_times,
                     assignments_times + other.assignments_times,
                     (peak_memory_bytes > other.peak_memory_bytes ? peak_memory_bytes : other.peak_memory_bytes) };
        }

        SortCounters& operator+=(const SortCounters& other) {
            comparisons_times += other.comparisons_times;
            assignments_times += other.assignments_times;
            if (other.peak_memory_bytes > peak_memory_bytes) peak_memory_bytes = other.peak_memory_bytes;
            return *this;
        }
    };
}