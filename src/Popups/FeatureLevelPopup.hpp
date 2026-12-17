#pragma once

#include "Geode/utils/web.hpp"
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GJAccountManager.hpp>
using namespace geode::prelude;

class FeatureLevelPopup : public Popup {
protected:
    TaskHolder<web::WebResponse> m_listener;

    enum class FeatureState {
        Featured = 0,
        Epic = 1,
        Legendary = 2,
        Mythic = 3
    };
    bool init(int levelID);

    bool fastMenu = GameManager::sharedState()->getGameVariable("0169");

    int m_levelID = 0;

    int ftRank = 0;

    CCMenuItemSpriteExtra* m_ftType = nullptr;
    FeatureState m_ftState = FeatureState::Featured;
    CCLabelBMFont* ftRankLabel;

    void onFeature(CCObject*);

    void onDeleteFtr(CCObject* sender);

    void onStats(CCObject*);

    void onDecrease(CCObject*);
    void onDecreaseH(CCObject*);
    void onIncrease(CCObject*);
    void onIncreaseH(CCObject*);

    void onCancel(CCObject* sender);
    void onSubmit(CCObject* sender);
public:
    static FeatureLevelPopup* create(int levelID);
};