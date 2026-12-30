#include <Geode/Geode.hpp>
#include "gdaspect.hpp"

namespace gdaspect {
    std::string getUserRoleName(int roleID, bool startWithCase) {
        std::string roleName = "none";

        if(roleID <= 0) return roleName;
        
        switch(roleID) {
            case 1:
                roleName = startWithCase ? "Demon admin" : "demon admin";
                break;
            case 2:
                roleName = startWithCase ? "Helper" : "helper";
                break;
            case 3:
                roleName = startWithCase ? "Admin" : "admin";
                break;
            case 4:
                roleName = startWithCase ? "Co-Owner" : "co-Owner";
                break;
            case 5:
                roleName = "GPT";
                break;
            case 6:
                roleName = startWithCase ? "Owner" : "owner";
                break;
            default:
                roleName = "Who is this? ahh gif";
                break;
        }

        return roleName;
    }

    bool isUserDemonAdmin() {
        int role = Mod::get()->getSavedValue<int>("User-Role", 0);

        return (role >= 1);
    }

    bool isUserHelper() {
        int role = Mod::get()->getSavedValue<int>("User-Role", 0);

        return (role >= 2);
    }

    bool isUserAdmin() {
        int role = Mod::get()->getSavedValue<int>("User-Role", 0);

        return (role >= 3);
    }

    bool isUserCoOwner() {
        int role = Mod::get()->getSavedValue<int>("User-Role", 0);

        return (role >= 4);
    }

    bool isUserGPT() {
        int role = Mod::get()->getSavedValue<int>("User-Role", 0);

        return (role >= 5);
    }

    bool isUserOwner() {
        int role = Mod::get()->getSavedValue<int>("User-Role", 0);

        return (role >= 6);
    }
}