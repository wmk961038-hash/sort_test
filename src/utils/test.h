#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <chrono>
#include "sort_stats.h"
#include "file_io.h"
#include "stability.h"

namespace test {

    template <typename T>
    using SortFunc = void(*)(std::vector<T>& arr, size_t n, SortStats::SortCounters* counters);

    struct SortSuite {
        const char* name;
        SortFunc<int> int_sort;
        SortFunc<int> int_optimized;
        SortFunc<FileIO::StudentScore> struct_sort;
        SortFunc<FileIO::StudentScore> struct_optimized;
    };

    struct IntSortResult {
        size_t comparisons;
        size_t assignments;
        double time_ms;
        size_t peak_memory_bytes;
    };

    struct StructSortResult {
        size_t comparisons;
        size_t assignments;
        double time_ms;
        bool stable;
        size_t mismatches;
        size_t peak_memory_bytes;
    };

    struct Dataset {
        FileIO::DataConfig config;
        size_t size;
        int index;
    };

    struct DatasetInt : Dataset {
        std::vector<int> data;
    };

    struct DatasetScore : Dataset {
        std::vector<FileIO::StudentScore> data;
    };

    // ---- print ----

    inline void PrintIntArray(const std::vector<int>& arr, size_t limit = 20) {
        size_t n = arr.size();
        std::cout << "[int] n=" << n;
        if (n == 0) { std::cout << std::endl; return; }
        std::cout << "  [";
        size_t show = n < limit ? n : limit;
        for (size_t i = 0; i < show; ++i) {
            std::cout << arr[i];
            if (i + 1 < show) std::cout << ", ";
        }
        if (n > limit) std::cout << ", ...";
        std::cout << "]" << std::endl;
    }

    inline void PrintStudentScoreArray(const std::vector<FileIO::StudentScore>& arr, size_t limit = 20) {
        size_t n = arr.size();
        std::cout << "[struct] n=" << n << std::endl;
        std::cout << std::setw(10) << "number"
                  << std::setw(14) << "total_score"
                  << std::setw(10) << "Chinese"
                  << std::setw(10) << "Math"
                  << std::setw(10) << "English"
                  << std::setw(10) << "Physics"
                  << std::setw(10) << "Chemistry" << std::endl;
        std::cout << std::string(74, '-') << std::endl;
        size_t show = n < limit ? n : limit;
        for (size_t i = 0; i < show; ++i) {
            const auto& s = arr[i];
            std::cout << std::setw(10) << s.number
                      << std::setw(14) << s.total_score
                      << std::setw(10) << s.Chinese_score
                      << std::setw(10) << s.Math_score
                      << std::setw(10) << s.English_score
                      << std::setw(10) << s.Physics_score
                      << std::setw(10) << s.Chemistry_score << std::endl;
        }
        if (n > limit) std::cout << "  ... (" << (n - limit) << " more)" << std::endl;
    }

    // ---- run single sort ----

    inline IntSortResult RunIntSort(SortFunc<int> sorter,
                                    std::vector<int> data,
                                    size_t n) {
        SortStats::SortCounters counters;
        auto start = std::chrono::high_resolution_clock::now();
        sorter(data, n, &counters);
        auto end = std::chrono::high_resolution_clock::now();
        return {
            counters.comparisons_times,
            counters.assignments_times,
            std::chrono::duration<double, std::milli>(end - start).count(),
            counters.peak_memory_bytes
        };
    }

    inline StructSortResult RunStructSort(SortFunc<FileIO::StudentScore> sorter,
                                          std::vector<FileIO::StudentScore> data,
                                          size_t n) {
        std::vector<FileIO::StudentScore> original = data;
        SortStats::SortCounters counters;
        auto start = std::chrono::high_resolution_clock::now();
        sorter(data, n, &counters);
        auto end = std::chrono::high_resolution_clock::now();
        stability::StabilityResult sr = stability::CheckStability(original, data);
        return {
            counters.comparisons_times,
            counters.assignments_times,
            std::chrono::duration<double, std::milli>(end - start).count(),
            sr.stable,
            sr.mismatches,
            counters.peak_memory_bytes
        };

    }

    // ---- lookup dataset ----

    inline std::vector<const std::vector<int>*> FindAllIntData(const std::vector<DatasetInt>& datasets,
                                                                FileIO::DataConfig config, size_t size) {
        std::vector<const std::vector<int>*> result;
        for (auto& ds : datasets) {
            if (ds.config == config && ds.size == size) result.push_back(&ds.data);
        }
        return result;
    }

    inline std::vector<const std::vector<FileIO::StudentScore>*> FindAllScoreData(
            const std::vector<DatasetScore>& datasets, size_t size) {
        std::vector<const std::vector<FileIO::StudentScore>*> result;
        for (auto& ds : datasets) {
            if (ds.config == FileIO::DataConfig::SCORE && ds.size == size) result.push_back(&ds.data);
        }
        return result;
    }

    // ---- print headers ----

    inline void PrintIntHeader() {
        std::cout << std::setw(8)  << "scale"
                  << std::setw(12) << "config"
                  << std::setw(14) << "comparisons"
                  << std::setw(14) << "assignments"
                  << std::setw(12) << "time(ms)"
                  << std::setw(14) << "peak_mem(B)" << std::endl;
        std::cout << std::string(74, '-') << std::endl;
    }

    inline void PrintStructHeader() {
        std::cout << std::setw(8)  << "scale"
                  << std::setw(12) << "config"
                  << std::setw(14) << "comparisons"
                  << std::setw(14) << "assignments"
                  << std::setw(12) << "time(ms)"
                  << std::setw(10) << "stability"
                  << std::setw(12) << "mismatches"
                  << std::setw(14) << "peak_mem(B)" << std::endl;
        std::cout << std::string(96, '-') << std::endl;
    }

    inline void PrintIntResult(size_t scale, FileIO::DataConfig config, const IntSortResult& r) {
        std::cout << std::setw(8)  << scale
                  << std::setw(12) << FileIO::configName(config)
                  << std::setw(14) << r.comparisons
                  << std::setw(14) << r.assignments
                  << std::setw(12) << std::fixed << std::setprecision(3) << r.time_ms
                  << std::setw(14) << r.peak_memory_bytes
                  << std::endl;
    }

    inline void PrintStructResult(size_t scale, const StructSortResult& r) {
        std::cout << std::setw(8)  << scale
                  << std::setw(12) << "score"
                  << std::setw(14) << r.comparisons
                  << std::setw(14) << r.assignments
                  << std::setw(12) << std::fixed << std::setprecision(3) << r.time_ms
                  << std::setw(10) << (r.stable ? "stable" : "unstable")
                  << std::setw(12) << r.mismatches
                  << std::setw(14) << r.peak_memory_bytes
                  << std::endl;
    }

    // ---- scale list ----

    const size_t SCALES[] = { 1024, 2048, 4096, 8192, 16384, 32768, 65536 };
    const size_t SCALE_COUNT = 7;
    const FileIO::DataConfig INT_CONFIGS[] = {
        FileIO::DataConfig::ASCENDING, FileIO::DataConfig::DESCENDING,
        FileIO::DataConfig::UNIFORM, FileIO::DataConfig::NORMAL
    };
    const size_t INT_CONFIG_COUNT = 4;

    // ---- applicability ----

    inline void RunApplicabilityTest(SortFunc<int> sorter,
                                     const std::vector<DatasetInt>& datasets,
                                     size_t scale) {
        std::cout << "\n=== Applicability at n=" << scale << " ===\n";
        PrintIntHeader();
        for (FileIO::DataConfig cfg : { FileIO::DataConfig::UNIFORM, FileIO::DataConfig::NORMAL }) {
            auto allData = FindAllIntData(datasets, cfg, scale);
            if (allData.empty()) continue;
            size_t total_comparisons = 0;
            size_t total_assignments = 0;
            double total_time = 0.0;
            size_t total_peak_mem = 0;
            for (auto* data : allData) {
                auto r = RunIntSort(sorter, *data, scale);
                total_comparisons += r.comparisons;
                total_assignments += r.assignments;
                total_time += r.time_ms;
                total_peak_mem += r.peak_memory_bytes;
            }
            size_t cnt = allData.size();
            IntSortResult avg = { total_comparisons / cnt, total_assignments / cnt, total_time / cnt, total_peak_mem / cnt };
            PrintIntResult(scale, cfg, avg);
        }
    }

    // ---- full suite ----

    inline void RunIntSuite(SortFunc<int> sorter,
                            const std::vector<DatasetInt>& datasets,
                            const char* label) {
        std::cout << "\n--- " << label << " ---\n";
        PrintIntHeader();
        for (size_t si = 0; si < SCALE_COUNT; ++si) {
            size_t scale = SCALES[si];
            for (size_t ci = 0; ci < INT_CONFIG_COUNT; ++ci) {
                FileIO::DataConfig cfg = INT_CONFIGS[ci];
                auto allData = FindAllIntData(datasets, cfg, scale);
                if (allData.empty()) continue;
                size_t total_comparisons = 0;
                size_t total_assignments = 0;
                double total_time = 0.0;
                size_t total_peak_mem = 0;
                for (auto* data : allData) {
                    auto r = RunIntSort(sorter, *data, scale);
                    total_comparisons += r.comparisons;
                    total_assignments += r.assignments;
                    total_time += r.time_ms;
                    total_peak_mem += r.peak_memory_bytes;
                }
                size_t cnt = allData.size();
                IntSortResult avg = { total_comparisons / cnt, total_assignments / cnt, total_time / cnt, total_peak_mem / cnt };
                PrintIntResult(scale, cfg, avg);
            }
        }
    }

    inline void RunStructSuite(SortFunc<FileIO::StudentScore> sorter,
                               const std::vector<DatasetScore>& datasets,
                               const char* label) {
        std::cout << "\n--- " << label << " ---\n";
        PrintStructHeader();
        for (size_t si = 0; si < SCALE_COUNT; ++si) {
            size_t scale = SCALES[si];
            auto allData = FindAllScoreData(datasets, scale);
            if (allData.empty()) continue;
            size_t total_comparisons = 0;
            size_t total_assignments = 0;
            double total_time = 0.0;
            size_t total_mismatches = 0;
            size_t total_peak_mem = 0;
            bool all_stable = true;
            for (auto* data : allData) {
                auto r = RunStructSort(sorter, *data, scale);
                total_comparisons += r.comparisons;
                total_assignments += r.assignments;
                total_time += r.time_ms;
                total_mismatches += r.mismatches;
                total_peak_mem += r.peak_memory_bytes;
                if (!r.stable) all_stable = false;
            }
            size_t cnt = allData.size();
            StructSortResult avg = {
                total_comparisons / cnt,
                total_assignments / cnt,
                total_time / cnt,
                all_stable,
                total_mismatches / cnt,
                total_peak_mem / cnt
            };
            PrintStructResult(scale, avg);
        }
    }

    inline void RunSuite(const SortSuite& suite,
                         const std::vector<DatasetInt>& intData,
                         const std::vector<DatasetScore>& scoreData) {
        std::cout << "\n############################################################\n";
        std::cout << "##  " << suite.name << std::endl;
        std::cout << "############################################################\n";

        RunIntSuite(suite.int_sort, intData, "original int");
        RunIntSuite(suite.int_optimized, intData, "optimized int");
        RunStructSuite(suite.struct_sort, scoreData, "original struct");
        RunStructSuite(suite.struct_optimized, scoreData, "optimized struct");

        RunApplicabilityTest(suite.int_sort, intData, 4096);
        RunApplicabilityTest(suite.int_optimized, intData, 4096);
    }

    inline void RunAllSuites(SortSuite suites[], size_t count,
                             const std::vector<DatasetInt>& intData,
                             const std::vector<DatasetScore>& scoreData) {
        std::cout << "========================================" << std::endl;
        std::cout << "  Sort Algorithm Analysis Framework" << std::endl;
        std::cout << "========================================" << std::endl;

        for (size_t i = 0; i < count; ++i) {
            RunSuite(suites[i], intData, scoreData);
        }

        std::cout << "\n========================================" << std::endl;
        std::cout << "  All tests complete." << std::endl;
        std::cout << "========================================" << std::endl;
    }

}
