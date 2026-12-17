#include <Geode/Geode.hpp>
#include "SettingsManager.hpp"
#include "Geode/DefaultInclude.hpp"
#include "Geode/loader/SettingV3.hpp"

using namespace geode::prelude;

bool SettingsManager::disableDebugRes = !Mod::get()->getSettingValue<bool>("show-debug");

$execute {
    listenForSettingChanges<bool>("show-debug", [](bool enabled) {
        SettingsManager::disableDebugRes = !enabled;
    });
}