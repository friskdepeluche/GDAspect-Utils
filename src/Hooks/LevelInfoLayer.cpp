#include "Geode/cocos/CCDirector.h"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/menu_nodes/CCMenu.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/ui/BasedButtonSprite.hpp"
#include "Geode/ui/Popup.hpp"
#include "Geode/utils/general.hpp"
#include "ccTypes.h"
#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/Dropdown.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/string.hpp>
#include <fmt/format.h>
#include "../ui/Popups/DevRatePopup.hpp"
#include "../ui/Popups/FeatureLevelPopup.hpp"
#include "../Managers/SettingsManager.hpp"

using namespace geode::prelude;

class $modify(myLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        TaskHolder<web::WebResponse> m_listener;
    };

     bool init(GJGameLevel* level, bool challenge) {
         if (!LevelInfoLayer::init(level, challenge)) return false;

         auto rightSideMenu = this->getChildByID("right-side-menu");
         auto leftSideMenu = this->getChildByID("left-side-menu");

         auto randomAhhMenu = CCMenu::create();
         randomAhhMenu->setPosition({0.f, 0.f});
         randomAhhMenu->setID("random-ahh-menu"_spr);
         this->addChild(randomAhhMenu);

         auto am = GJAccountManager::sharedState();

         if(GameManager::sharedState()->m_hasRP >= 1 && GameManager::sharedState()->m_hasRP < 3)  {

            if(m_level->m_stars < 1) {
                std::string startStr = fmt::format("r: 0\nmin: 0\nmax: 0\navg: -1.$\nnoMin: -1.$\nnoMax: -1.$\nmid: -1.$\nreq: {}", m_level->m_starsRequested);

                auto votesLabel = CCLabelBMFont::create(startStr.c_str(), "bigFont.fnt");
                votesLabel->setPosition({this->getScaledContentSize().width / 2 - 214.f, this->getScaledContentSize().height / 2 + 75.f});
                votesLabel->setAnchorPoint({0.f, 1.f});
                votesLabel->setScale(0.350f);
                votesLabel->setID("votes-label"_spr);

                votesLabel->setAlignment(CCTextAlignment::kCCTextAlignmentLeft);
                this->addChild(votesLabel);

                auto req = web::WebRequest();

                req.header("Content-Type", "application/x-www-form-urlencoded");

                std::string postData = fmt::format("accountID={}&gjp2={}&levelID={}", am->m_accountID, am->m_GJP2, m_level->m_levelID);

                req.bodyString(postData);

                m_fields->m_listener.spawn(
                    req.post("https://gdaspect.ps.fhgdps.com/getGJLevelVotes.php"),
                    [this, votesLabel](web::WebResponse res) {
                        if(res.ok()) {
                            std::string resEcho = res.string().unwrapOr("Error!");

                            std::vector<std::string> resSplit = string::split(resEcho, "/");

                            if(resSplit.size() >= 7) {
                                float r = numFromString<float>(resSplit[0]).unwrapOr(-1);
                                float min = numFromString<float>(resSplit[1]).unwrapOr(-1);
                                float max = numFromString<float>(resSplit[2]).unwrapOr(-1);
                                float avg = numFromString<float>(resSplit[3]).unwrapOr(-1);
                                float noMin = numFromString<float>(resSplit[4]).unwrapOr(-1);
                                float noMax = numFromString<float>(resSplit[5]).unwrapOr(-1);
                                float mid = numFromString<float>(resSplit[6]).unwrapOr(-1);
                                float modStars = 0;
                                float modFeature = 0;
                                float modSender = 0;

                                if(resSplit.size() >= 10) {
                                    modStars = numFromString<float>(resSplit[7]).unwrapOr(-1);
                                    modFeature = numFromString<float>(resSplit[8]).unwrapOr(-1);
                                    modSender = numFromString<float>(resSplit[9]).unwrapOr(-1);
                                }

                                std::string modSent = modStars > 0 ? fmt::format("--\n{} - {} - {}", modStars, modFeature, modSender) : "";
                                std::string newString = fmt::format("r: {}\nmin: {}\nmax: {}\navg: {}\nnoMin: {}\nnoMax: {}\nmid: {}\nreq: {}\n{}", r, min, max, avg, noMin, noMax, mid, m_level->m_starsRequested, modSent);

                                votesLabel->setString(newString.c_str());

                            } else {
                                log::warn("Server incomplete or error: {}", resEcho);
                            }

                            if(!SettingsManager::disableDebugRes) {
                                log::info("Response: {}", res.string().unwrapOr("Error!"));
                            }
                        } else {
                            log::error("Error! Code: {}", res.code());
                        }
                    }
                );
            }
                
            auto deleteServerBtn = rightSideMenu->getChildByID("delete-server-button");
            if(deleteServerBtn) {
                deleteServerBtn->removeFromParentAndCleanup(false);   
            }
            
            if(m_level->m_stars < 1) {
                if (auto rateBtn = rightSideMenu->getChildByID("rate-button")) {
                    rateBtn->removeFromParentAndCleanup(false);
                    auto newRateBtn = CCMenuItemSpriteExtra::create(
                    CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png"),
                    this,
                    menu_selector(myLevelInfoLayer::onDevRate)
                    );
                    
                    rateBtn = newRateBtn;

                    

                    rightSideMenu->addChild(rateBtn);
                    if(deleteServerBtn) rightSideMenu->addChild(deleteServerBtn);
                    rightSideMenu->updateLayout();
                }
            } else if (m_level->m_stars >= 10) {
                if(auto demonBtn = rightSideMenu->getChildByID("rate-button")) {
                    demonBtn->removeFromParentAndCleanup(false);
                    auto rateBtn = CCMenuItemSpriteExtra::create(
                        CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png"),
                        this,
                        menu_selector(myLevelInfoLayer::onDevRate)
                    );
                    rateBtn->setID("dev-rate-button"_spr);
                    rightSideMenu->addChild(rateBtn);
                    rightSideMenu->addChild(demonBtn);
                    if(deleteServerBtn)rightSideMenu->addChild(deleteServerBtn);
                    rightSideMenu->updateLayout();
                }
            } else {
                auto rateBtn = CCMenuItemSpriteExtra::create(
                    CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png"),
                    this,
                    menu_selector(myLevelInfoLayer::onDevRate)
                );
                rateBtn->setID("rate-button"_spr);
                rightSideMenu->addChild(rateBtn);
                if(deleteServerBtn) rightSideMenu->addChild(deleteServerBtn);
                rightSideMenu->updateLayout();
            }
            auto featureBtn = CCMenuItemSpriteExtra::create(
                CCSprite::createWithSpriteFrameName("GJ_starBtnMod_001.png"),
                this,
                menu_selector(myLevelInfoLayer::onFeature)
            );
            featureBtn->setColor({74, 242, 250});
            featureBtn->setID("feature-button"_spr);
            leftSideMenu->addChild(featureBtn);
            leftSideMenu->updateLayout();

            auto sendWebhookSpr = CircleButtonSprite::create(
                CCSprite::create("discordlogo.png"_spr),
                CircleBaseColor::Pink,
                CircleBaseSize::Medium
            );

            auto sendWebhook = CCMenuItemSpriteExtra::create(
                sendWebhookSpr,
                this,
                menu_selector(myLevelInfoLayer::onSendWebhook)
            );
            sendWebhook->setPosition({CCDirector::get()->getWinSize().width / 2 - 185.f, CCDirector::get()->getWinSize().height / 2 - 70.f});
            sendWebhook->setID("send-webhook"_spr);
            randomAhhMenu->addChild(sendWebhook);
        }

         return true;
     }
     void onDevRate(CCObject*) {
        DevRatePopupComplex::create(m_level->m_levelID, m_level->isPlatformer())->show();
     }

     void onFeature(CCObject*) {
        FeatureLevelPopup::create(m_level->m_levelID)->show();
     }
     void onSendWebhook(CCObject*) {
        createQuickPopup(
            "Send webhook",
            "This will send the <cy>rate webhook</c> to the discord server.\nUse this <co>ONLY</c> after rating completely the level.\nDo you want to proceed?",
            "Cancel",
            "Send",
            [this](FLAlertLayer* layer, bool selected) {
                if(selected) {
                    std::string postData = fmt::format("accountID={}&gjp2={}&levelID={}&action=4", GJAccountManager::sharedState()->m_accountID, GJAccountManager::sharedState()->m_GJP2, m_level->m_levelID);
                    auto req = web::WebRequest();

                    req.header("Content-type", "application/x-www-form-urlencoded");

                    req.bodyString(postData);

                    m_fields->m_listener.spawn(
                        req.post("https://gdaspect.ps.fhgdps.com/featureGJLevel.php"),
                        [](web::WebResponse res) {
                            if(res.ok()) {
                                if(!SettingsManager::disableDebugRes) {
                                    log::info("Response: {}", res.string().unwrapOr("Error!"));
                                }
                            } else {
                                log::error("Server error. Code: {}", res.code());
                            }
                        }
                    );
                }
            }
        );
     }

     void onLevelStatus(CCObject*) {

     };
};