#include "Geode/utils/web.hpp"
#include <Geode/Geode.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <fmt/format.h>
#include "../Managers/SettingsManager.hpp"

using namespace geode::prelude;

class $modify(myLevelCell, LevelCell) {
    struct Fields {
        TaskHolder<web::WebResponse>m_listener;
    };
    void loadCustomLevelCell() {
        
        LevelCell::loadCustomLevelCell();

        if(GameManager::sharedState()->m_hasRP >= 1 && GameManager::sharedState()->m_hasRP < 3) {
            auto labelTest = CCLabelBMFont::create(">$", "chatFont.fnt");
            labelTest->setColor({ 255, 230, 0 });
            labelTest->setAnchorPoint({1.f, 1.f});
            labelTest->setPosition({346.f, 12.5f});
            labelTest->setScale(m_compactView ? 0.45f : 0.6f);
            labelTest->setID("feature-rank-text"_spr);
            m_mainLayer->addChild(labelTest);

            if(m_level->m_dailyID > 0) {
                labelTest->setPositionX(363.f);
                labelTest->setPositionY(labelTest->getPositionY() - 6.f);
            }

            std::string postData = fmt::format("accountID={}&gjp2={}&levelID={}&action=5", GJAccountManager::sharedState()->m_accountID, GJAccountManager::sharedState()->m_GJP2, m_level->m_levelID);

            auto req = web::WebRequest();

            req.header("Content-type", "application/x-www-form-urlencoded");
            req.bodyString(postData);

            
            m_fields->m_listener.spawn(
                req.post("https://gdaspect.ps.fhgdps.com/featureGJLevel.php"),
                [labelTest](web::WebResponse res) {
                    if(res.ok()) {
                        std::string resEcho = res.string().unwrapOr("Error!");
                        if(!SettingsManager::disableDebugRes) log::info("Response {}", resEcho);
                        std::string ftPlaceStr = "";
                        if(resEcho == "-1") ftPlaceStr = fmt::format("Failed");
                        else if(resEcho == "0") ftPlaceStr = fmt::format("None");
                        else ftPlaceStr = fmt::format(">{}", resEcho);
                        labelTest->setString(ftPlaceStr.c_str());
                    }
                }
            );
        }
    }
};