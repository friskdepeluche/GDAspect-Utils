#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include "LevelStatusPopup.hpp"
#include "../../incl/gdaspect.hpp"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/ui/Layout.hpp"
#include "Geode/ui/LoadingSpinner.hpp"
#include "Geode/ui/NineSlice.hpp"
#include "Geode/ui/Notification.hpp"
#include "Geode/utils/general.hpp"
#include "Geode/utils/string.hpp"
#include "Geode/utils/web.hpp"

using namespace geode::prelude;


bool LevelStatusPopup::init(int levelID) {
    if(!Popup::init(270.f, 160.f)) return false;

    this->setTitle("Level Status", "goldFont.fnt", 0.75f);

    m_levelID = levelID;

    auto bg = NineSlice::create("square02_small.png");
    bg->setOpacity(80);
    bg->setContentSize({225.f, 93.f});
    m_mainLayer->addChildAtPosition(bg, Anchor::Center, {0.f, -15.f});

    auto infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    infoSpr->setScale(0.55f);

    auto m_infoBtn = CCMenuItemSpriteExtra::create(
        infoSpr,
        this,
        menu_selector(LevelStatusPopup::onInfo)
    );
    m_infoBtn->setID("info-button"_spr);
    m_buttonMenu->addChildAtPosition(m_infoBtn, Anchor::TopRight, {-14.f, -14.f});

    if(gdaspect::isUserAdmin()) {
        auto m_adminStatsBtn = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_starBtnMod_001.png"),
            this,
            menu_selector(LevelStatusPopup::onModData)
        );
        m_adminStatsBtn->setID("admin-stats-button"_spr);
        m_buttonMenu->addChildAtPosition(m_adminStatsBtn, Anchor::BottomLeft);
    }   

    m_packStatus = CCSprite::create("pack_status.png"_spr);
    m_packStatus->setScale(0.35f);
    m_packStatus->setID("pack-status-sprite"_spr);
    m_mainLayer->addChildAtPosition(m_packStatus, Anchor::Center, {-65.f, 0.f});

    m_eventStatus = CCSprite::create("event_status.png"_spr);
    m_eventStatus->setScale(0.35f);
    m_eventStatus->setID("event-status-sprite"_spr);
    m_mainLayer->addChildAtPosition(m_eventStatus, Anchor::Center);

    m_gauntletStatus = CCSprite::create("gauntlet_status.png"_spr);
    m_gauntletStatus->setScale(0.35f);
    m_gauntletStatus->setID("gauntlet-status-sprite"_spr);
    m_mainLayer->addChildAtPosition(m_gauntletStatus, Anchor::Center, {65.f, 0.f});

    for(int i = 0; i < 3; i++) {
        auto spinner = LoadingSpinner::create(50);
        spinner->setScale(0.35f);
        spinner->setPosition({m_mainLayer->getContentSize().width / 2 - 65.f + 65.f * i, m_mainLayer->getContentSize().height / 2 - 35.f});
        m_mainLayer->addChild(spinner);
        m_spinners.push_back(spinner);
    }

    requestStatus(levelID);

    return true;
}

LevelStatusPopup* LevelStatusPopup::create(int levelID) {
    auto ret = new LevelStatusPopup();
    if(ret->init(levelID)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void LevelStatusPopup::onModData(CCObject *) {

}
void LevelStatusPopup::requestStatus(int levelID) {
    auto *spriteCache = CCSpriteFrameCache::sharedSpriteFrameCache();

    auto req = web::WebRequest();

    auto am = GJAccountManager::sharedState();

    req.header("Content-type", "application/x-www-form-urlencoded");

    req.bodyString(fmt::format("accountID={}&gjp2={}&levelID={}", am->m_accountID, am->m_GJP2, m_levelID));

    auto self = Ref(this);

    m_listener.spawn(
        req.post(std::string(gdaspect::ASPECT_URL) + "/getGJLevelStatus.php"),
        [self, spriteCache](web::WebResponse response) {
            if(!self) return;
            for(auto spinners : self->m_spinners) {
                spinners->removeFromParentAndCleanup(true);
                spinners = nullptr;
                self->m_spinners.clear();
            }
            
            for(int i = 0; i < 3; i++) {
                auto status = CCSprite::createWithSpriteFrameName("exMark_001.png");
                status->setScale(0.4f);
                status->setPosition({self->m_mainLayer->getScaledContentSize().width / 2.f - 65.f + 65.f * i, self->m_mainLayer->getContentSize().height / 2 - 35.f});
                self->m_mainLayer->addChild(status);
                self->m_statusResponses.push_back(status);
            }
            if(!response.ok() || response.string().unwrapOr("Error!").empty()) {
                auto notif = Notification::create(response.code() == 200 ? "Icomplete response!" : "Failed to load status!", NotificationIcon::Error);
                notif->show();

                if(response.code() == 200) log::error("Level status response is incomplete.");
                else log::error("Error, could not load status on level {}. Response: {}", self->m_levelID, response.code());

                return;
            }

            const char* spriteName = "";

            std::vector<std::string> splitStatus = string::split(response.string().unwrapOr("Error!"), ":");

            if(splitStatus.size() < 3) {
                auto notif = Notification::create("Failed to load status!", NotificationIcon::Error);
                notif->show();

                return;
            }

            for(int i = 0; i < 3; i++) {
                int statusInt = numFromString<int>(splitStatus[i]).unwrapOr(-1);
                switch(statusInt) {
                    case 0:
                        spriteName = "GJ_deleteIcon_001.png";
                        break;
                    case 1:
                        spriteName = "GJ_completesIcon_001.png";
                        break;
                    case 2:
                        spriteName = "GJ_timeIcon_001.png";
                        break;
                    default:
                        spriteName = "exMark_001.png";
                        break;
                }

                auto statusResponse = self->m_statusResponses[i];
                statusResponse->setDisplayFrame(spriteCache->spriteFrameByName(spriteName));
                if(statusInt >= 0 && statusInt < 3) statusResponse->setScale(0.7f);
            }
        }
    );
}
void LevelStatusPopup::onInfo(CCObject*) {
    auto infoPopup = FLAlertLayer::create(
        nullptr,
        "Level Status",
        "Indicates how is the level on the <cy>gdps</c>.\n"
        "<cg>The folder:</c> indicates if the level is in a map pack.\n"
        "<cg>The crown:</c> indicates if the level is an event.\n"
        "The clock means it's a past event.\n"
        "<cg>The monster:</c> indicates if the level is in a gauntlet.",
        "Ok",
        nullptr,
        380.f
    );
    infoPopup->show();
}