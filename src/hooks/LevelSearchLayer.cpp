#include "../IntegratedMRBanane415List.hpp"
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

class $modify(MRBanane415LevelSearchLayer, LevelSearchLayer) {
    bool init(int searchType) {
        if (!LevelSearchLayer::init(searchType)) return false;

        auto icon = CCSprite::create("logo.png"_spr);
        if (!icon) icon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        if (!icon) return true;
        icon->setScale(0.85f);

        auto button = CCMenuItemSpriteExtra::create(icon, this, menu_selector(MRBanane415LevelSearchLayer::onOpenIntegratedList));
        button->setID("mrbanane415-integrated-list-button");

        if (auto menu = getChildByID("other-filter-menu")) {
            menu->addChild(button);
            menu->updateLayout();
        }

        return true;
    }

    void onOpenIntegratedList(CCObject*) {
        IntegratedMRBanane415List::openList();
    }
};
