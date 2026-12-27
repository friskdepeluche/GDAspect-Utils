#include "GUI/CCControlExtension/CCScale9Sprite.h"
#include "Geode/cocos/CCDirector.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/modify/AccountBanPopup.hpp>

using namespace geode::prelude;

class $modify(AspectBanPopup, AccountBanPopup) {
    struct Fields {
        CCLabelBMFont* m_aspectBanTitle = nullptr;
        CCLabelBMFont* m_aspectBanStatus = nullptr;
        CCMenuItemSpriteExtra* m_aspectBanBtn = nullptr;
        CCMenuItemSpriteExtra* m_aspectUnbanBtn = nullptr;
        CCScale9Sprite* m_aspectBanRow = nullptr;
        int m_currentPage = 0;
        int m_aspectBanState = 0;
    };
    bool init(int p0, std::string const& p1, int p2, int p3, int p4, int p5, int p6, int p7) {
        if (!AccountBanPopup::init(p0, p1, p2, p3, p4, p5, p6, p7)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        
        
        return true;
    }
};