#pragma once
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/utils/async.hpp"
#include "Geode/utils/web.hpp"
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
using namespace geode::prelude;

class DevRatePopupComplex : public Popup {
private:
    async::TaskHolder<web::WebResponse> m_listener;

    bool init(bool platformer, int levelId);

    int levelId = 0;
    int stars = -1;

    bool verifyCoins = false;

    bool fastMenu = GameManager::sharedState()->getGameVariable("0169");

    CCMenuItemSpriteExtra* m_coinsButton = nullptr;
    ButtonSprite* m_submitSpr = nullptr;

    ButtonSprite* zeroSpr = nullptr;
    ButtonSprite* oneSpr = nullptr;
    ButtonSprite* twoSpr = nullptr;
    ButtonSprite* threeSpr = nullptr;
    ButtonSprite* fourSpr = nullptr;
    ButtonSprite* fiveSpr = nullptr;
    ButtonSprite* sixSpr = nullptr;
    ButtonSprite* sevenSpr = nullptr;
    ButtonSprite* eightSpr = nullptr;
    ButtonSprite* nineSpr = nullptr;
    ButtonSprite* tenSpr = nullptr;

    CCMenuItemSpriteExtra* zeroBtn = nullptr;
    CCMenuItemSpriteExtra* oneBtn = nullptr;
    CCMenuItemSpriteExtra* twoBtn = nullptr;
    CCMenuItemSpriteExtra* threeBtn = nullptr;
    CCMenuItemSpriteExtra* fourBtn = nullptr;
    CCMenuItemSpriteExtra* fiveBtn = nullptr;
    CCMenuItemSpriteExtra* sixBtn = nullptr;
    CCMenuItemSpriteExtra* sevenBtn = nullptr;
    CCMenuItemSpriteExtra* eightBtn = nullptr;
    CCMenuItemSpriteExtra* nineBtn = nullptr;
    CCMenuItemSpriteExtra* tenBtn = nullptr;

    CCSprite* diffSprite = nullptr;
    
    void toggleCoins(CCObject*);

    void updateButton(int stars);

    void updateDiff(int stars);

    void zeroSel(CCObject*);
    void oneSel(CCObject*);
    void twoSel(CCObject*);
    void threeSel(CCObject*);
    void fourSel(CCObject*);
    void fiveSel(CCObject*);
    void sixSel(CCObject*);
    void sevenSel(CCObject*);
    void eightSel(CCObject*);
    void nineSel(CCObject*);
    void tenSel(CCObject*);

    void onCancel(CCObject* sender);
    void onSubmit(CCObject* sender);
public:
    static DevRatePopupComplex* create(int levelID, bool platformer);
};