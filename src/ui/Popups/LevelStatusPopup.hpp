#pragma once

#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/LoadingSpinner.hpp"
#include "Geode/utils/web.hpp"
#include <vector>
using namespace geode::prelude;

class LevelStatusPopup : public Popup {
private:
    bool init(int levelID);

    int m_levelID = 0;

    TaskHolder<web::WebResponse>m_listener;

    CCSprite* m_packStatus = nullptr;
    CCSprite* m_eventStatus = nullptr;
    CCSprite* m_gauntletStatus = nullptr;
    std::vector<LoadingSpinner*> m_spinners;
    std::vector<CCSprite*> m_statusResponses;

    void requestStatus(int levelID);
    void onModData(CCObject*);
    void onInfo(CCObject*);

public:
    static LevelStatusPopup* create(int levelID);
};