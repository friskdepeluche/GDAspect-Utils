#include <Geode/Geode.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/EditorCommandsPopup.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <optional>
#include "gdaspect.hpp"
#include "../Managers/SettingsManager.hpp"
#include "Geode/loader/GameEvent.hpp"
#include "Geode/loader/ModEvent.hpp"
#include "Geode/ui/Notification.hpp"
#include "Geode/utils/general.hpp"
#include "Geode/utils/string.hpp"
#include "Geode/utils/web.hpp"
#include <Geode/utils/base64.hpp>

namespace gdaspect {
    std::optional<RoleData> getUserRoleData() {
        std::vector<std::string> roleParts = string::split(Mod::get()->getSavedValue<std::string>("User-Role"), ":");
        
        if(roleParts.size() < 4) return std::nullopt;

        RoleData data;

        data.m_badge = numFromString<int>(roleParts[0]).unwrapOr(0);
        
        data.m_id = numFromString<int>(roleParts[1]).unwrapOr(0);

        data.m_roleName = roleParts[2];

        if(!roleParts[3].empty()) data.m_permissions = string::split(roleParts[3], ",");

        return data;
    }

    bool checkPermission(const std::string& permission) {
        auto role = getUserRoleData();

        if(!role) return false;

        auto [id, name,badge, perms] = *role;

        return (std::find(perms.begin(), perms.end(), permission) != perms.end());
    }

    static TaskHolder<web::WebResponse> s_roleUpdaterListener;
    static bool s_hasCheckedRole = false;

    void checkRoleUpdates() {
        if(s_hasCheckedRole) return;

        auto userRole = getUserRoleData();
        if(!userRole) return;

        auto* am = GJAccountManager::sharedState();
        if(!am || am->m_accountID <= 0) return;
        std::string username = am->m_username;

        s_hasCheckedRole = true;

        std::string postData = fmt::format("accountID={}&gjp2={}&secret=Wmfd2893gb7", am->m_accountID, am->m_GJP2);

        auto req = web::WebRequest();

        req.header("Content-type", "application/x-www-form-urlencoded");

        req.bodyString(postData);

        s_roleUpdaterListener.spawn(
            req.post(std::string(gdaspect::ASPECT_URL) + "/requestUserAccess.php"),
            [username](web::WebResponse response) {
                if(!response.ok()) {
                    log::debug("Server failed to update {}'s role. Code: {}", username, response.code());
                    Notification::create("Server failed to update your role.", NotificationIcon::Error)->show();
                    return;
                }

                std::vector<std::string> modParts = string::split(response.string().unwrapOr("Error!"), ":");

                if(modParts.size() < 4) {
                    if(!SettingsManager::disableDebugRes) log::warn("Could not update {}'s role.", username);
                    Notification::create("Could not update your role.", NotificationIcon::Warning)->show();
                    return;
                }

                int badge = numFromString<int>(modParts[0]).unwrapOr(-1);
                int roleID = numFromString<int>(modParts[1]).unwrapOr(-1);

                if(badge < 1 || roleID > 6) return;

                GameManager::sharedState()->m_hasRP = badge;
                Mod::get()->setSavedValue<std::string>("User-Role", response.string().unwrapOr(""));
            }
        );
    }
}
$on_game(Loaded) {
    gdaspect::checkRoleUpdates();
}