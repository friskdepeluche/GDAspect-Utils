#include <Geode/Geode.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <string>
#include "FeatureLevelPopup.hpp"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/ui/Layout.hpp"
#include "Geode/ui/Popup.hpp"
#include "Geode/utils/web.hpp"
#include "ccTypes.h"
#include "../../Managers/SettingsManager.hpp"
#include "FeatureStatsPopup.hpp"

bool FeatureLevelPopup::init(int levelID) {
    if(!Popup::init(360.f, 180.f)) return false;

    m_levelID = levelID;

    this->m_noElasticity = fastMenu;

    m_closeBtn->removeFromParentAndCleanup(true);

    this->setTitle("Set Featured", "bigFont.fnt", 1.f);

    auto cancelSpr = ButtonSprite::create("Cancel", 0, false, "goldFont.fnt", "GJ_button_01.png", 30, 1.f);

    auto cancelBtn = CCMenuItemSpriteExtra::create(
        cancelSpr,
        this,
        menu_selector(FeatureLevelPopup::onCancel)
    );
    cancelBtn->setID("cancel-button"_spr);
    m_buttonMenu->addChildAtPosition(cancelBtn, Anchor::Bottom, {-60.f ,25.f});

    auto submitSpr = ButtonSprite::create("Submit", 0, false, "goldFont.fnt", "GJ_button_01.png", 30, 1.f);

    auto submitBtn = CCMenuItemSpriteExtra::create(
        submitSpr,
        this,
        menu_selector(FeatureLevelPopup::onSubmit)
    );
    submitBtn->setID("submit-button"_spr);
    m_buttonMenu->addChildAtPosition(submitBtn, Anchor::Bottom, {60.f ,25.f});

    auto deleteFtr = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onDeleteFtr)
    );
    deleteFtr->setID("delete-feature"_spr);
    m_buttonMenu->addChildAtPosition(deleteFtr, Anchor::TopRight);

    m_ftType = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_epicCoin_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onFeature)
    );
    m_ftType->setColor({60, 60, 60});
    m_ftType->setID("feature-type"_spr);
    m_buttonMenu->addChildAtPosition(m_ftType, Anchor::TopLeft);

    ftRankLabel = CCLabelBMFont::create("-1.$", "bigFont.fnt");
    ftRankLabel->setID("feature-rank-label"_spr);
    m_mainLayer->addChildAtPosition(ftRankLabel, Anchor::Center);

    auto decreaseBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onDecrease)
    );
    decreaseBtn->setRotation(-90.f);
    decreaseBtn->setEnabled(false);
    decreaseBtn->setColor({127,127, 127});
    decreaseBtn->setID("decrease-button"_spr);
    m_buttonMenu->addChildAtPosition(decreaseBtn, Anchor::Left, {65.f, 0.f});

    auto decreaseHBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onDecreaseH)
    );
    decreaseHBtn->setRotation(-90.f);
    decreaseHBtn->setEnabled(false);
    decreaseHBtn->setColor({127,127, 127});
    decreaseHBtn->setID("decrease-high-button"_spr);
    m_buttonMenu->addChildAtPosition(decreaseHBtn, Anchor::Left, {25.f, 0.f});

    
    auto increaseBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onIncrease)
    );
    increaseBtn->setRotation(90.f);
    increaseBtn->setEnabled(false);
    increaseBtn->setColor({127,127, 127});
    increaseBtn->setID("increase-button"_spr);
    m_buttonMenu->addChildAtPosition(increaseBtn, Anchor::Right, {-65.f, 0.f});

    auto increaseHBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onIncreaseH)
    );
    increaseHBtn->setRotation(90.f);
    increaseHBtn->setEnabled(false);
    increaseHBtn->setColor({127,127, 127});
    increaseHBtn->setID("increase-high-button"_spr);
    m_buttonMenu->addChildAtPosition(increaseHBtn, Anchor::Right, {-25.f, 0.f});

    // label getFeature
    
    auto req = web::WebRequest();

    req.header("Content-type", "application/x-www-form-urlencoded");

    std::string postData = fmt::format("accountID={}&gjp2={}&levelID={}&action=3", GJAccountManager::sharedState()->m_accountID, GJAccountManager::sharedState()->m_GJP2, m_levelID);

    req.bodyString(postData);

    m_listener.spawn(
        req.post("https://gdaspect.ps.fhgdps.com/featureGJLevel.php"),
        [this, decreaseBtn, decreaseHBtn, increaseBtn, increaseHBtn](web::WebResponse res) {
            if(res.ok()) {
                std::string webRes = res.string().unwrapOr("Error!");

                ftRankLabel->setString(webRes.c_str());
                ftRank = numFromString<int>(webRes).unwrapOr(0);

                decreaseBtn->setEnabled(true);
                decreaseBtn->setColor({255, 255, 255});
                decreaseHBtn->setEnabled(true);
                decreaseHBtn->setColor({255, 255, 255});
                increaseBtn->setEnabled(true);
                increaseBtn->setColor({255, 255, 255});
                increaseHBtn->setEnabled(true);
                increaseHBtn->setColor({255, 255, 255});
            } else {
                log::error("Error! Code: {}", res.code());
            }
        }
    );

    auto statsBtn = CCMenuItemSpriteExtra::create(
        CCSprite::createWithSpriteFrameName("GJ_statsBtn_001.png"),
        this,
        menu_selector(FeatureLevelPopup::onStats)
    );
    statsBtn->setID("stats-button"_spr);
    m_buttonMenu->addChildAtPosition(statsBtn, Anchor::BottomRight);

    return true;
}

FeatureLevelPopup* FeatureLevelPopup::create(int levelID) {
    auto ret = new FeatureLevelPopup();
    if(ret->init(levelID)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

void FeatureLevelPopup::onDeleteFtr(CCObject * sender) {
    createQuickPopup(
        "Remove feature",
        "This action will <cy>remove the feature</c> of the level.\n<co>Do you want to proceed?</c>",
        "Cancel",
        "Remove",
        [this, sender](FLAlertLayer* layer, bool selected) {
            if(selected) {
                auto req = web::WebRequest();

                req.header("Content-type", "application/x-www-form-urlencoded");

                std::string postData = fmt::format("accountID={}&gjp2={}&levelID={}&action=2", GJAccountManager::sharedState()->m_accountID, GJAccountManager::sharedState()->m_GJP2, m_levelID);

                req.bodyString(postData);

                m_listener.spawn(
                    req.post("https://gdaspect.ps.fhgdps.com/featureGJLevel.php"),
                    [this, sender](web::WebResponse res) {
                        if(!res.ok()) {
                            log::error("{}", res.code());
                        } else {
                            this->onClose(sender);
                            if(!SettingsManager::disableDebugRes) {
                                log::info("Response: {}", res.string().unwrapOr("Error!"));
                            }
                        }
                    }
                );
                
            }
        }
    );
}

void FeatureLevelPopup::onStats(CCObject*) {
    FeatureStatsPopup::create()->show();
}

void FeatureLevelPopup::onCancel(CCObject *sender) {
    this->onClose(sender);
}

void FeatureLevelPopup::onSubmit(CCObject *sender) {
    std::string postData = fmt::format("accountID={}&gjp2={}&levelID={}&ftRank={}&ftType={}&action=1", GJAccountManager::sharedState()->m_accountID, GJAccountManager::sharedState()->m_GJP2, m_levelID, ftRank, static_cast<int>(m_ftState));

    auto req = web::WebRequest();

    req.header("Content-type", "application/x-www-form-urlencoded");

    req.bodyString(postData);

    m_listener.spawn(
        req.post("https://gdaspect.ps.fhgdps.com/featureGJLevel.php"),
        [this, sender](web::WebResponse res) {
                if(res.ok()) {
                    if(!SettingsManager::disableDebugRes) {
                        log::info("Response: {}", res.string().unwrapOr("Error!"));
                    }
                    this->onClose(sender);
                } else {
                    log::error("Server error. Code: {}", res.code());
                }
            }
    );
    
}

void FeatureLevelPopup::onFeature(CCObject *) {
    auto sprite = static_cast<CCSprite*>(m_ftType->getNormalImage());
    auto* spriteFrameCache = CCSpriteFrameCache::sharedSpriteFrameCache();

    m_ftState = static_cast<FeatureState>((static_cast<int>(m_ftState) + 1) % 4);

    char const *frame = "GJ_epicCoin_001.png";
    switch(m_ftState) {
        case FeatureState::Epic:
            frame = "GJ_epicCoin_001.png";
            break;
        case FeatureState::Legendary:
            frame = "GJ_epicCoin2_001.png";
            break;
        case FeatureState::Mythic:
            frame = "GJ_epicCoin3_001.png";
            break;
        default:
            break;
    }

    sprite->setDisplayFrame(spriteFrameCache->spriteFrameByName(frame));
    ccColor3B color = (m_ftState == FeatureState::Featured) ? ccColor3B{60, 60, 60} : ccColor3B{255, 255, 255};
    m_ftType->setColor(color);
}

void FeatureLevelPopup::onDecrease(CCObject *) {
    if(ftRank <= 1) {
        return;
    }
    ftRank--;
    ftRankLabel->setString(std::to_string(ftRank).c_str());
}

void FeatureLevelPopup::onDecreaseH(CCObject *) {
    if(ftRank <= 10) {
        ftRank = 1;
        ftRankLabel->setString(std::to_string(ftRank).c_str());
        return;
    }
    ftRank -= 10;
    ftRankLabel->setString(std::to_string(ftRank).c_str());
}

void FeatureLevelPopup::onIncrease(CCObject *) {
    ftRank++;
    ftRankLabel->setString(std::to_string(ftRank).c_str());
}

void FeatureLevelPopup::onIncreaseH(CCObject *) {
    ftRank += 10;
    ftRankLabel->setString(std::to_string(ftRank).c_str());
}