#include "IntegratedListLayer.hpp"
#include "../IntegratedListProgress.hpp"
#include <Geode/binding/CustomListView.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/GJListLayer.hpp>
#include <Geode/binding/LoadingCircle.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/ui/BasedButtonSprite.hpp>
#include <jasmine/search.hpp>
#include <algorithm>

using namespace geode::prelude;

IntegratedListLayer* IntegratedListLayer::create() {
    auto ret = new IntegratedListLayer();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

CCScene* IntegratedListLayer::scene() {
    auto scene = CCScene::create();
    scene->addChild(IntegratedListLayer::create());
    return scene;
}

bool IntegratedListLayer::init() {
    if (!CCLayer::init()) return false;

    auto winSize = CCDirector::get()->getWinSize();
    setID("integrated-mrbanane415-list");

    auto background = CCSprite::create("GJ_gradientBG.png");
    background->setAnchorPoint({ 0.0f, 0.0f });
    background->setScaleX((winSize.width + 10.0f) / background->getTextureRect().size.width);
    background->setScaleY((winSize.height + 10.0f) / background->getTextureRect().size.height);
    background->setPosition({ -5.0f, -5.0f });
    background->setColor({ 255, 220, 80 });
    addChild(background);

    auto cornerLeft = CCSprite::createWithSpriteFrameName("gauntletCorner_001.png");
    cornerLeft->setAnchorPoint({ 0.0f, 0.0f });
    cornerLeft->setPosition({ -1.0f, -1.0f });
    addChild(cornerLeft);

    auto cornerRight = CCSprite::createWithSpriteFrameName("gauntletCorner_001.png");
    cornerRight->setAnchorPoint({ 1.0f, 0.0f });
    cornerRight->setFlipX(true);
    cornerRight->setPosition({ winSize.width + 1.0f, -1.0f });
    addChild(cornerRight);

    auto title = CCLabelBMFont::create("MRBANANE415'S LIST", "goldFont.fnt");
    title->setScale(0.8f);
    title->setPosition({ winSize.width / 2.0f, winSize.height - 20.0f });
    addChild(title, 5);

    m_tabLabel = CCLabelBMFont::create("Objectifs", "bigFont.fnt");
    m_tabLabel->setScale(0.55f);
    m_tabLabel->setPosition({ winSize.width / 2.0f, winSize.height - 40.0f });
    addChild(m_tabLabel, 5);

    m_countLabel = CCLabelBMFont::create("", "goldFont.fnt");
    m_countLabel->setAnchorPoint({ 1.0f, 1.0f });
    m_countLabel->setScale(0.55f);
    m_countLabel->setPosition({ winSize.width - 52.0f, winSize.height - 5.0f });
    addChild(m_countLabel, 5);

    auto list = GJListLayer::create(nullptr, "", { 170, 125, 80, 220 }, 356.0f, 190.0f, 0);
    list->setPosition({ (winSize.width - list->getContentSize().width) / 2.0f, 45.0f });
    list->setID("integrated-list-container");
    addChild(list, 2);
    m_listContainer = list;

    auto menu = CCMenu::create();
    menu->setPosition({ 0.0f, 0.0f });
    addChild(menu, 3);

    auto back = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
        this,
        menu_selector(IntegratedListLayer::onBack)
    );
    back->setPosition({ 25.0f, winSize.height - 25.0f });
    menu->addChild(back);

    auto refresh = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"),
        this,
        menu_selector(IntegratedListLayer::onRefresh)
    );
    refresh->setPosition({ winSize.width - 24.0f, winSize.height - 24.0f });
    menu->addChild(refresh);

    auto center = winSize.width / 2.0f;
    auto objectivesLabel = CCLabelBMFont::create("Objectifs", "goldFont.fnt");
    objectivesLabel->setScale(0.55f);
    auto objectivesButton = CCMenuItemSpriteExtra::create(objectivesLabel, this, menu_selector(IntegratedListLayer::onObjectives));
    objectivesButton->setPosition({ center - 105.0f, 41.0f });
    menu->addChild(objectivesButton);

    auto hardestLabel = CCLabelBMFont::create("Hardest", "goldFont.fnt");
    hardestLabel->setScale(0.55f);
    auto hardestButton = CCMenuItemSpriteExtra::create(hardestLabel, this, menu_selector(IntegratedListLayer::onHardest));
    hardestButton->setPosition({ center, 41.0f });
    menu->addChild(hardestButton);

    auto hardestAllLabel = CCLabelBMFont::create("Hardest All", "goldFont.fnt");
    hardestAllLabel->setScale(0.55f);
    auto hardestAllButton = CCMenuItemSpriteExtra::create(hardestAllLabel, this, menu_selector(IntegratedListLayer::onHardestAll));
    hardestAllButton->setPosition({ center + 105.0f, 41.0f });
    menu->addChild(hardestAllButton);

    auto prevSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    m_prevButton = CCMenuItemSpriteExtra::create(prevSprite, this, menu_selector(IntegratedListLayer::onPrevPage));
    m_prevButton->setPosition({ 23.0f, winSize.height / 2.0f });
    menu->addChild(m_prevButton);

    auto nextSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    nextSprite->setFlipX(true);
    m_nextButton = CCMenuItemSpriteExtra::create(nextSprite, this, menu_selector(IntegratedListLayer::onNextPage));
    m_nextButton->setPosition({ winSize.width - 23.0f, winSize.height / 2.0f });
    menu->addChild(m_nextButton);

    m_pageLabel = CCLabelBMFont::create("1", "bigFont.fnt");
    m_pageLabel->setScale(0.55f);
    m_pageLabel->setPosition({ center, 68.0f });
    addChild(m_pageLabel);

    m_loadingCircle = LoadingCircle::create();
    m_loadingCircle->setParentLayer(this);
    m_loadingCircle->show();

    IntegratedListProgress::active = true;
    updateTabButtons();
    setKeypadEnabled(true);
    setKeyboardEnabled(true);
    loadData();
    return true;
}

void IntegratedListLayer::loadData() {
    showLoading();
    m_apiListener.spawn(
        web::WebRequest().get(IntegratedMRBanane415List::API_URL),
        [this](web::WebResponse response) {
            if (!response.ok()) {
                m_loadingCircle->setVisible(false);
                FLAlertLayer::create("Integrated List", "Impossible de récupérer les listes du site. Vérifie ta connexion puis actualise.", "OK")->show();
                return;
            }

            auto json = response.json();
            if (!json.isOk()) {
                m_loadingCircle->setVisible(false);
                FLAlertLayer::create("Integrated List", "La réponse du site est invalide.", "OK")->show();
                return;
            }

            auto root = json.unwrap();
            IntegratedListProgress::progress.clear();
            auto readIDs = [](matjson::Value const& value, const char* key) {
                std::vector<std::string> ids;
                auto entries = value.get<std::vector<matjson::Value>>(key);
                if (!entries.isOk()) return ids;
                for (auto const& entry : entries.unwrap()) {
                    auto id = entry.get<std::string>("levelId");
                    if (!id.isOk() || id.unwrap().empty()) continue;
                    ids.push_back(id.unwrap());
                    auto progress = entry.get<double>("progress");
                    if (progress.isOk()) {
                        try {
                            IntegratedListProgress::progress[std::stoi(id.unwrap())] = progress.unwrap();
                        }
                        catch (...) {
                        }
                    }
                }
                return ids;
            };

            m_objectives = readIDs(root, "objectives");
            m_hardest = readIDs(root, "hardest");
            m_hardestAll = readIDs(root, "hardestAll");
            setTab(m_tab);
        }
    );
}

void IntegratedListLayer::setTab(IntegratedMRBanane415List::Tab tab) {
    m_tab = tab;
    m_page = 0;
    updateTabButtons();
    if (m_tab == IntegratedMRBanane415List::Tab::Objectives) m_tabLabel->setString("Objectifs");
    if (m_tab == IntegratedMRBanane415List::Tab::Hardest) m_tabLabel->setString("Hardest");
    if (m_tab == IntegratedMRBanane415List::Tab::HardestAll) m_tabLabel->setString("Hardest All");
    populateList();
}

void IntegratedListLayer::updateTabButtons() {
}

void IntegratedListLayer::populateList() {
    m_visibleIDs.clear();
    if (m_tab == IntegratedMRBanane415List::Tab::Objectives) m_visibleIDs = m_objectives;
    if (m_tab == IntegratedMRBanane415List::Tab::Hardest) m_visibleIDs = m_hardest;
    if (m_tab == IntegratedMRBanane415List::Tab::HardestAll) m_visibleIDs = m_hardestAll;

    auto maxPage = static_cast<int>((m_visibleIDs.size() + 9) / 10);
    if (maxPage > 0) m_page = std::clamp(m_page, 0, maxPage - 1);
    else m_page = 0;

    m_pageLabel->setString(fmt::format("{}", m_page + 1).c_str());
    m_countLabel->setString(fmt::format("{} niveaux", m_visibleIDs.size()).c_str());

    IntegratedListProgress::ranks.clear();
    for (size_t i = 0; i < m_visibleIDs.size(); ++i) {
        try {
            auto id = std::stoi(m_visibleIDs[i]);
            IntegratedListProgress::ranks[id] = static_cast<int>(i + 1);
        }
        catch (...) {
        }
    }

    if (m_visibleIDs.empty()) {
        if (auto oldList = m_listContainer->getChildByID("list-view")) oldList->removeFromParentAndCleanup(true);
        m_loadingCircle->setVisible(false);
        FLAlertLayer::create("Integrated List", "Aucun niveau dans cet onglet pour le moment.", "OK")->show();
        m_prevButton->setVisible(false);
        m_nextButton->setVisible(false);
        return;
    }

    showLoading();
    auto begin = m_visibleIDs.begin() + m_page * 10;
    auto end = std::min(m_visibleIDs.end(), begin + 10);
    auto searchObject = jasmine::search::getObject(begin, end);

    auto glm = GameLevelManager::get();
    glm->m_levelManagerDelegate = this;

    if (auto storedLevels = glm->getStoredOnlineLevels(jasmine::search::getKey(searchObject))) {
        loadLevelsFinished(storedLevels, "", 0);
        setupPageInfo("", "");
    }
    else {
        glm->getOnlineLevels(searchObject);
    }
}

void IntegratedListLayer::showLoading() {
    m_loadingCircle->setVisible(true);
    if (auto listView = m_listContainer->getChildByID("list-view")) listView->setVisible(false);
    m_prevButton->setVisible(false);
    m_nextButton->setVisible(false);
}

void IntegratedListLayer::loadLevelsFinished(CCArray* levels, const char*, int) {
    if (auto oldList = m_listContainer->getChildByID("list-view")) oldList->removeFromParentAndCleanup(true);
    auto listView = CustomListView::create(levels, BoomListType::Level, 190.0f, 356.0f);
    listView->setID("list-view");
    m_listContainer->addChild(listView, 6);
    m_loadingCircle->setVisible(false);
    auto maxPage = static_cast<int>((m_visibleIDs.size() + 9) / 10);
    m_prevButton->setVisible(m_page > 0);
    m_nextButton->setVisible(m_page + 1 < maxPage);
}

void IntegratedListLayer::loadLevelsFailed(const char*, int) {
    m_loadingCircle->setVisible(false);
    m_prevButton->setVisible(m_page > 0);
    m_nextButton->setVisible(m_page + 1 < static_cast<int>((m_visibleIDs.size() + 9) / 10));
    FLAlertLayer::create("Integrated List", "Geometry Dash n'a pas réussi à charger ces niveaux. Réessaie plus tard.", "OK")->show();
}

void IntegratedListLayer::setupPageInfo(std::string, const char*) {
}

void IntegratedListLayer::onBack(CCObject*) {
    CCDirector::get()->popSceneWithTransition(0.5f, kPopTransitionFade);
}

void IntegratedListLayer::onRefresh(CCObject*) {
    loadData();
}

void IntegratedListLayer::onObjectives(CCObject*) {
    setTab(IntegratedMRBanane415List::Tab::Objectives);
}

void IntegratedListLayer::onHardest(CCObject*) {
    setTab(IntegratedMRBanane415List::Tab::Hardest);
}

void IntegratedListLayer::onHardestAll(CCObject*) {
    setTab(IntegratedMRBanane415List::Tab::HardestAll);
}

void IntegratedListLayer::onPrevPage(CCObject*) {
    if (m_page > 0) {
        --m_page;
        populateList();
    }
}

void IntegratedListLayer::onNextPage(CCObject*) {
    if (m_page + 1 < static_cast<int>((m_visibleIDs.size() + 9) / 10)) {
        ++m_page;
        populateList();
    }
}

void IntegratedListLayer::keyBackClicked() {
    onBack(nullptr);
}

void IntegratedListLayer::keyDown(enumKeyCodes key, double timestamp) {
    if (key == KEY_Left || key == CONTROLLER_Left) onPrevPage(nullptr);
    else if (key == KEY_Right || key == CONTROLLER_Right) onNextPage(nullptr);
    else CCLayer::keyDown(key, timestamp);
}

IntegratedListLayer::~IntegratedListLayer() {
    IntegratedListProgress::active = false;
    IntegratedListProgress::ranks.clear();
    IntegratedListProgress::progress.clear();
    auto manager = GameLevelManager::get();
    if (manager->m_levelManagerDelegate == this) manager->m_levelManagerDelegate = nullptr;
}
