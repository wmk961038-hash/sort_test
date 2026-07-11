#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "file_io.h"
namespace stability {
    inline int count_swapped(std::vector<FileIO::student_score> sorted_scores) {
        //需要实现
        return 0;
    };
    inline bool is_stable(int swapped_number) {
        if (swapped_number != 0) {
            return false;
        }
        return true;
    }
}