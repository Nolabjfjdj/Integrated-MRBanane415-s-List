#include "../IntegratedMRBanane415List.hpp"
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

class $modify(MRBanane415LevelSearchLayer, LevelSearchLayer) {
    bool init(int searchType) {
        if (!LevelSearchLayer::init(searchType)) return false;

        auto buttonSprite = CircleButtonSprite::createWithSprite("logo.png"_spr);
        if (!buttonSprite) {
            log::error("Unable to create Integrated List button from logo.png.");
            return true;
        }

        buttonSprite->getTopNode()->setScale(0.35f);
        buttonSprite->setScale(0.8f);

        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(MRBanane415LevelSearchLayer::onOpenIntegratedList)
        );
        button->setID("mrbanane415-integrated-list-button");

        if (auto menu = getChildByID("other-filter-menu")) {
            menu->addChild(button);
            menu->updateLayout();
        } else {
            log::warn("Integrated List button was not added: other-filter-menu was not found.");
        }

        return true;
    }

    void onOpenIntegratedList(CCObject*) {
        IntegratedMRBanane415List::openList();
    }
};
