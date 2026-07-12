#pragma once
#include <vector>
#include "file_io.h"

namespace stability {
    inline void stableMergeSort(std::vector<FileIO::StudentScore>& arr) {
        size_t n = arr.size();
        if (n <= 1) return;
        std::vector<FileIO::StudentScore> temp(n);
        for (size_t width = 1; width < n; width *= 2) {
            for (size_t left = 0; left < n; left += 2 * width) {
                size_t mid = (left + width < n) ? left + width : n;
                size_t right = (left + 2 * width < n) ? left + 2 * width : n;
                size_t i = left, j = mid, k = left;
                while (i < mid && j < right) {
                    if (arr[i].total_score <= arr[j].total_score)
                        temp[k++] = arr[i++];
                    else
                        temp[k++] = arr[j++];
                }
                while (i < mid) temp[k++] = arr[i++];
                while (j < right) temp[k++] = arr[j++];
                for (size_t t = left; t < right; ++t) arr[t] = temp[t];
            }
        }
    }

    struct StabilityResult {
        bool stable;
        size_t mismatches;
    };
    inline StabilityResult CheckStability(const std::vector<FileIO::StudentScore>& original,
                                          const std::vector<FileIO::StudentScore>& sorted) {
        std::vector<FileIO::StudentScore> reference = original;
        stableMergeSort(reference);

        size_t mismatches = 0;
        for (size_t i = 0; i < reference.size(); ++i) {
            if (reference[i].number != sorted[i].number) {
                ++mismatches;
            }
        }
        return { mismatches == 0, mismatches };
    }
}
