#pragma once
#include <string_view>

using namespace geode::prelude;

namespace gdaspect {
    inline constexpr std::string_view ASPECT_URL = "https://gdaspect.ps.fhgdps.com";

    inline constexpr std::string_view DEFAULT_FAIL_MESSAGE = "Failed. Please try again later.";

    struct RoleData {
        int m_id = 0;
        std::string m_roleName = "";

        int m_badge = 0;
        std::vector<std::string> m_permissions;
    };

    std::optional<RoleData> getUserRoleData();

    bool checkPermission(const std::string& permission); // this is kinda mainLib.php thing

    void checkRoleUpdates(); // In case someone gets promoted. Executes only if the user had stored permissions
}