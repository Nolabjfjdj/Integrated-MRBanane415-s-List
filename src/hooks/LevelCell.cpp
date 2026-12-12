#include "../IntegratedListProgress.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/binding/GJGameLevel.hpp>

using namespace geode::prelude;

class $modify(IntegratedListLevelCell, LevelCell) {
    void loadCustomLevelCell() {
        LevelCell::loadCustomLevelCell();

        if (!IntegratedListProgress::active || !m_level || !m_mainLayer) return;

        if (auto oldLabel = m_mainLayer->getChildByID("integrated-list-progress")) {
            oldLabel->removeFromParentAndCleanup(true);
        }

        auto id = m_level->m_levelID.value();
        auto found = IntegratedListProgress::ranks.find(id);
        if (found == IntegratedListProgress::ranks.end()) return;

        auto websiteProgress = IntegratedListProgress::progress.find(id);
        auto labelText = websiteProgress != IntegratedListProgress::progress.end()
            ? fmt::format("#{}  {:g}%", found->second, websiteProgress->second)
            : fmt::format("#{}", found->second);

        auto label = CCLabelBMFont::create(labelText.c_str(), "bigFont.fnt");
        label->setID("integrated-list-progress");
        label->setAnchorPoint({ 1.0f, 0.5f });
        label->setScale(0.36f);
        label->setPosition({
            m_mainLayer->getContentSize().width - 8.0f,
            m_mainLayer->getContentSize().height - 13.0f
        });
        m_mainLayer->addChild(label, 100);
    }
};
