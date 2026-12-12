#include "../IntegratedMRBanane415List.hpp"
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/cocos/draw_nodes/CCDrawNode.h>
#include <Geode/cocos/misc_nodes/CCClippingNode.h>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

class $modify(MRBanane415LevelSearchLayer, LevelSearchLayer) {
    bool init(int searchType) {
        if (!LevelSearchLayer::init(searchType)) return false;

        auto icon = CCSprite::create("logo.png"_spr);
        if (!icon) icon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        if (!icon) return true;

        constexpr float iconSize = 24.0f;
        auto textureSize = icon->getContentSize();
        auto maxDimension = textureSize.width > textureSize.height ? textureSize.width : textureSize.height;
        if (maxDimension <= 0.0f) return true;
        icon->setScale(iconSize / maxDimension);

        auto stencil = CCDrawNode::create();
        ccColor4F stencilColor = { 1.0f, 1.0f, 1.0f, 1.0f };
        stencil->drawDot({ iconSize / 2.0f, iconSize / 2.0f }, iconSize / 2.0f, stencilColor);

        auto circularIcon = CCClippingNode::create(stencil);
        circularIcon->setContentSize({ iconSize, iconSize });
        circularIcon->setAlphaThreshold(0.05f);
        icon->setPosition({ iconSize / 2.0f, iconSize / 2.0f });
        circularIcon->addChild(icon);

        auto button = CCMenuItemSpriteExtra::create(circularIcon, this, menu_selector(MRBanane415LevelSearchLayer::onOpenIntegratedList));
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
