#include "Geode/utils/general.hpp"
#include "Geode/utils/string.hpp"
#include <Geode/utils/base64.hpp>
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
            [this, popupRef](web::WebResponse response) {
                if(!response.ok()) {
                    log::error("{}", response.code());
                    if(popupRef) popupRef->showFailMessage("Server error!");
                    return;
                }
                    if(!popupRef) return;
                    if(!SettingsManager::disableDebugRes) log::info("response: {}", response.code());

                    // Yeah gdaspect will have an extra value for each role

                    std::vector<std::string> responseVector = string::split(response.string().unwrapOr("Error!").c_str(), ":");

                    if(responseVector.size() < 4) {
                        if(popupRef) popupRef->showFailMessage("Incomplete response");
                        return;
                    }

                    int badge = numFromString<int>(responseVector[0]).unwrapOr(-1);
                    int roleID = numFromString<int>(responseVector[1]).unwrapOr(-1);
                    std::string roleName = base64::decodeString(responseVector[3]).unwrapOr("");
                    // Aquí deberían estar los permisos pero no se usan en este archivo

                    if(badge < 1 || roleID > 6) {
                        if(popupRef) popupRef->showFailMessage("Failed. Nothing found.");
                        return;
                    }

                    if(popupRef) popupRef->showSuccessMessage(fmt::format("Success! {} access granted.", roleName));

                    GameManager::sharedState()->m_hasRP = badge;
                    Mod::get()->setSavedValue<std::string>("User-Role", response.string().unwrapOr(""));
            }
        );
    }
};