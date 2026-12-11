#pragma once

#include <Geode/utils/web.hpp>
#include <string>
#include <vector>

namespace IntegratedMRBanane415List {
    inline constexpr char API_URL[] = "https://mrbanane415slist.vercel.app/api/integrated-list";

    enum class Tab {
        Objectives,
        Hardest,
        HardestAll
    };

    struct LevelEntry {
        std::string id;
    };

    void openList();
}
