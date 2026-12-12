#include "../IntegratedListProgress.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/binding/GJGameLevel.hpp>

using namespace geode::prelude;

class $modify(IntegratedListLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);

        if (!IntegratedListProgress::active || !level) return;

        if (auto oldLabel = getChildByID("integrated-list-progress")) {
            oldLabel->removeFromParentAndCleanup(true);
        }

        auto id = level->m_levelID.random - level->m_levelID.seed;
        auto found = IntegratedListProgress::ranks.find(id);
        if (found == IntegratedListProgress::ranks.end()) return;

        auto websiteProgress = IntegratedListProgress::progress.find(id);
        auto labelText = websiteProgress != IntegratedListProgress::progress.end()
            ? fmt::format("#{}  {}%", found->second, websiteProgress->second)
            : fmt::format("#{}", found->second);
        auto label = CCLabelBMFont::create(labelText.c_str(), "bigFont.fnt");
        label->setID("integrated-list-progress");
        label->setAnchorPoint({ 1.0f, 0.5f });
        label->setScale(0.36f);
        label->setPosition({ getContentSize().width - 8.0f, getContentSize().height / 2.0f });
        addChild(label, 100);
    }
};
