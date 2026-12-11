#pragma once

#include "../IntegratedMRBanane415List.hpp"
#include <Geode/binding/LevelManagerDelegate.hpp>
#include <Geode/utils/web.hpp>

class IntegratedListLayer : public cocos2d::CCLayer, public LevelManagerDelegate {
public:
    static IntegratedListLayer* create();
    static cocos2d::CCScene* scene();

    void keyBackClicked() override;
    void keyDown(cocos2d::enumKeyCodes key, double timestamp) override;
    void loadLevelsFinished(cocos2d::CCArray* levels, const char* key, int tag) override;
    void loadLevelsFailed(const char* key, int tag) override;
    void setupPageInfo(std::string info, const char* key) override;
    ~IntegratedListLayer() override;

protected:
    geode::async::TaskHolder<geode::utils::web::WebResponse> m_apiListener;
    cocos2d::CCLayer* m_listContainer = nullptr;
    cocos2d::CCLabelBMFont* m_countLabel = nullptr;
    cocos2d::CCLabelBMFont* m_pageLabel = nullptr;
    cocos2d::CCLabelBMFont* m_tabLabel = nullptr;
    cocos2d::CCMenuItemSpriteExtra* m_prevButton = nullptr;
    cocos2d::CCMenuItemSpriteExtra* m_nextButton = nullptr;
    cocos2d::CCMenuItemSpriteExtra* m_objectivesButton = nullptr;
    cocos2d::CCMenuItemSpriteExtra* m_hardestButton = nullptr;
    cocos2d::CCMenuItemSpriteExtra* m_hardestAllButton = nullptr;
    LoadingCircle* m_loadingCircle = nullptr;
    std::vector<std::string> m_objectives;
    std::vector<std::string> m_hardest;
    std::vector<std::string> m_hardestAll;
    std::vector<std::string> m_visibleIDs;
    IntegratedMRBanane415List::Tab m_tab = IntegratedMRBanane415List::Tab::Objectives;
    int m_page = 0;

    bool init() override;
    void loadData();
    void setTab(IntegratedMRBanane415List::Tab tab);
    void populateList();
    void showLoading();
    void updateTabButtons();

    void onBack(cocos2d::CCObject*);
    void onRefresh(cocos2d::CCObject*);
    void onObjectives(cocos2d::CCObject*);
    void onHardest(cocos2d::CCObject*);
    void onHardestAll(cocos2d::CCObject*);
    void onPrevPage(cocos2d::CCObject*);
    void onNextPage(cocos2d::CCObject*);
};
