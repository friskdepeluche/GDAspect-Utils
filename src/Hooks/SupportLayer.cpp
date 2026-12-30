#include "Geode/utils/general.hpp"
#include "Geode/utils/string.hpp"
#include "Geode/utils/web.hpp"
#include <Geode/Geode.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <Geode/binding/GameManager.hpp>
#include <Geode/binding/UploadActionPopup.hpp>
#include <Geode/modify/SupportLayer.hpp>
#include <fmt/format.h>
#include <vector>
#include "../incl/gdaspect.hpp"
#include "../Managers/SettingsManager.hpp"

using namespace geode::prelude;

class $modify(AspectSupportLayer, SupportLayer) {
    struct Fields {
        TaskHolder<web::WebResponse>m_listener;
    };
    void onRequestAccess(CCObject* sender) {
        m_uploadPopup = UploadActionPopup::create(nullptr, "Loading...");
        m_uploadPopup->show();
        auto am = GJAccountManager::sharedState();
        if(am->m_accountID < 1) return;

        std::string data = fmt::format("accountID={}&gjp2={}", am->m_accountID, am->m_GJP2);
        std::string endpoint = std::string(gdaspect::ASPECT_URL) + "/requestUserAccess.php";

        auto req = web::WebRequest();

        req.header("Content-type", "application/x-www-form-urlencoded");

        req.bodyString(data);

        Ref<UploadActionPopup> popupRef = m_uploadPopup;
        
        m_fields->m_listener.spawn(
            req.post(endpoint),
            [this, popupRef](web::WebResponse res) {
                if(!res.ok()) {
                    log::error("{}", res.code());
                    if(popupRef) popupRef->showFailMessage("Server error!");
                    return;
                }
                    if(!popupRef) return;
                    if(!SettingsManager::disableDebugRes) log::info("Response: {}", res.code());

                    // Yeah gdaspect will have an extra value for each role

                    std::vector<std::string> resSplit = string::split(res.string().unwrapOr("Error!").c_str(), ":");

                    if(resSplit.size() != 2) {
                        if(popupRef) popupRef->showFailMessage("Incomplete response");
                        return;
                    }

                    int gamePerms = numFromString<int>(resSplit[0]).unwrapOr(-1);
                    int aspectRole = numFromString<int>(resSplit[1]).unwrapOr(-1);

                    if(gamePerms < 0 || aspectRole < 0) {
                        if(popupRef) popupRef->showFailMessage("Failed. Nothing found.");
                        return;
                    }

                    std::string roleName = gdaspect::getUserRoleName(aspectRole, false);

                    if(popupRef) popupRef->showSuccessMessage(fmt::format("Success! {} access granted.", roleName));

                    if(aspectRole > 6) return;

                    GameManager::sharedState()->m_hasRP = gamePerms;
                    Mod::get()->setSavedValue<int>("User-Role", aspectRole);
            }
        );
    }
};