#pragma once

#include <unordered_map>

namespace IntegratedListProgress {
    inline bool active = false;
    inline std::unordered_map<int, int> ranks;
    inline std::unordered_map<int, double> progress;
}
