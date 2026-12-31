#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "../incl/gdaspect.hpp"
#include "Geode/cocos/cocoa/CCObject.h"

using namespace geode::prelude;

class $modify(AspectMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto btn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_starBtnMod_001.png"),
            this,
            menu_selector(AspectMenuLayer::onAtea)
        );
        this->getChildByID("bottom-menu")->addChild(btn);
        
        return true;
    }

    void onAtea(CCObject*) {
        Mod::get()->setSavedValue<std::string>("User-Role", "2:4:dGVzdA==:actionRateStars");
        gdaspect::checkRoleUpdates();
    }
};