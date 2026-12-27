#include "FeatureStatsPopup.hpp"
#include "GUI/CCControlExtension/CCScale9Sprite.h"
#include "Geode/ui/NineSlice.hpp"
#include <Geode/Geode.hpp>
#include <cue/ListNode.hpp>

Ref<cue::ListNode> FeatureStatsPopup::makeListNode() {
    Ref listNode = cue::ListNode::create({350.f, 250.f});
    
    return listNode;
}

bool FeatureStatsPopup::init() {
    if(!Popup::init(350.f, 275.f)) return false;

    this->setTitle("Feature Stats", "goldFont.fnt", 1.f);
    if(this->m_bgSprite) m_bgSprite->removeFromParentAndCleanup(true);

    auto m_newBg = CCScale9Sprite::create("GJ_square02.png");
    m_newBg->setContentSize({m_size});
    m_newBg->setPosition(m_size / 2);
    m_newBg->setID("new-background"_spr);
    m_mainLayer->addChild(m_newBg, -1);

    return true;
}

FeatureStatsPopup* FeatureStatsPopup::create() {
    auto ret = new FeatureStatsPopup();
    if(ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}