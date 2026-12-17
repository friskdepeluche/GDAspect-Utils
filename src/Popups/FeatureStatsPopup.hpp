#pragma once

#include <cue/ListNode.hpp>
#include <matjson.hpp>
using namespace geode::prelude;

class FeatureStatsPopup : public Popup {
private:
    bool init() override;
    void initStats(matjson::Value json);

    Ref<cue::ListNode> makeListNode();

        Ref<cue::ListNode> m_listNode;
    LoadingSpinner* m_spinner = nullptr;
    Scrollbar* m_scrollbar = nullptr;

public:
    static FeatureStatsPopup* create();
};