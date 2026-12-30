#pragma once
#include <string_view>

using namespace geode::prelude;

namespace gdaspect {
    inline constexpr std::string_view ASPECT_URL = "https://gdaspect.ps.fhgdps.com";

    inline constexpr std::string_view DEFAULT_FAIL_MESSAGE = "Failed. Please try again later.";

    std::string getUserRoleName(int roleID, bool startWithCase);

    // These functions cover

    bool isUserDemonAdmin();
    bool isUserHelper();
    bool isUserAdmin();
    bool isUserCoOwner();
    bool isUserGPT();
    bool isUserOwner();
}