#include "IntegratedMRBanane415List.hpp"
#include "classes/IntegratedListLayer.hpp"

using namespace geode::prelude;

void IntegratedMRBanane415List::openList() {
    CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, IntegratedListLayer::scene()));
}
