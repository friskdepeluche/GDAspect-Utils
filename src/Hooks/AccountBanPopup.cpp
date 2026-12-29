#include "GUI/CCControlExtension/CCScale9Sprite.h"
#include "Geode/cocos/CCDirector.h"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/platform/windows.hpp"
#include "ccTypes.h"
#include <Geode/Geode.hpp>
#include <Geode/binding/AccountBanPopup.hpp>
#include <Geode/binding/AdminActionConfirmPopup.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/UploadActionPopup.hpp>
#include <Geode/modify/AccountBanPopup.hpp>
#include <fmt/format.h>
#include <string>
#include <vector>
#include <Geode/modify/AdminActionConfirmPopup.hpp>

using namespace geode::prelude;

// AccountBanPopup

struct AspectBanRow {
    int id;
    std::string title;

    int state = 0;
    int page = 1;

    ccColor3B m_color = {};

    CCScale9Sprite* m_rowBg = nullptr;
    CCLabelBMFont* m_titleLabel = nullptr;
    CCLabelBMFont* m_statusLabel = nullptr;
    CCMenuItemSpriteExtra* m_banBtn = nullptr;
    CCMenuItemSpriteExtra* m_unbanBtn = nullptr;
};

class $modify(AspectBanPopup, AccountBanPopup) {
    struct Fields {
        std::vector<AspectBanRow> m_aspectRows;
        std::vector<CCNode*> m_GJPage0Nodes;
        std::vector<CCNode*> m_GJPage1Nodes;
        int m_aspectPage = 0;
        int m_totalPages = 3;
        CCMenuItemSpriteExtra* m_prevBtn = nullptr;
        CCMenuItemSpriteExtra* m_nextBtn = nullptr;
    };

    bool init(int p0, std::string const& p1, int p2, int p3, int p4, int p5, int p6, int p7) {
        if (!AccountBanPopup::init(p0, p1, p2, p3, p4, p5, p6, p7)) return false;

        // Actual rows

        m_fields->m_aspectRows = {
            {1, "Leaderboard Ban", 0, 1, ccc3(40, 80, 255)},
            {2, "Creator Ban", 0, 1, ccc3(255, 200, 35)},
            {3, "Name Lock", 0, 2, ccc3(50, 255, 120)},
            {4, "Purge Account", 0, 2, ccc3(255, 120, 120)}
        };

        float statusX = m_banStatusLabels[0]->getPositionX();
        float btnX = m_banButtons[0]->getPositionX();
        float titleX = m_banStatusLabels[0]->getPositionX() - 108.f;
        float bgX = m_mainLayer->getContentSize().width / 2;

        std::array<float, 4> rowYs = {
            m_banStatusLabels[0]->getPositionY(),
            m_banStatusLabels[1]->getPositionY(),
            m_banStatusLabels[2]->getPositionY(),
            m_banStatusLabels[3]->getPositionY()
        };

        float y0 = rowYs[0];
        float y1 = rowYs[1];
        float y2 = rowYs[2];
        float y3 = rowYs[3];

        for (auto* child : CCArrayExt<CCNode*>(m_mainLayer->getChildren())) {
            float cy = child->getPositionY();
            bool isRow0 = std::abs(cy - y0) < 5.f;
            bool isRow1 = std::abs(cy - y1) < 5.f;
            bool isRow2 = std::abs(cy - y2) < 5.f;
            bool isRow3 = std::abs(cy - y3) < 5.f;

            if (isRow0 || isRow1 || isRow2 || isRow3) {
                if (child->isVisible()) {
                    m_fields->m_GJPage0Nodes.push_back(child);
                } else {
                    m_fields->m_GJPage1Nodes.push_back(child);
                }
            }
        }

        int page2Slot = 2;
        int page3Slot = 0;

        for (auto* child : CCArrayExt<CCNode*>(m_buttonMenu->getChildren())) {
            if (auto* btn = typeinfo_cast<CCMenuItemSpriteExtra*>(child)) {
                if (btn->getContentSize().width < 40.f && std::abs(btn->getPositionY()) < 100.f) {
                    btn->setVisible(false);
                }
            }
        }

        // Creation of rows

        for(auto& row : m_fields->m_aspectRows) {
            int slot = (row.page == 1) ? page2Slot++ : page3Slot++;
            float y = rowYs[slot % 4];
            float btnY = m_banButtons[slot % 4]->getPositionY();

            row.m_rowBg = CCScale9Sprite::create("GJ_square05.png");
            row.m_rowBg->setContentSize({386.f, 36.f});
            row.m_rowBg->setPosition({bgX, y});
            m_mainLayer->addChild(row.m_rowBg);

            row.m_titleLabel = CCLabelBMFont::create(row.title.c_str(), "bigFont.fnt");
            row.m_titleLabel->setScale(0.45f);
            row.m_titleLabel->setAnchorPoint({0.f, 0.5f});
            row.m_titleLabel->setPosition({titleX, y});
            row.m_titleLabel->setColor(row.m_color);
            m_mainLayer->addChild(row.m_titleLabel);

            row.m_statusLabel = CCLabelBMFont::create("", "chatFont.fnt");
            row.m_statusLabel->setScale(0.42f);
            row.m_statusLabel->setAnchorPoint({0.f, 0.5f});
            row.m_statusLabel->setPosition({titleX + (row.m_titleLabel->getContentSize().width * row.m_titleLabel->getScale()) + 10.f, y});
            m_mainLayer->addChild(row.m_statusLabel);

            std::string banStr = "";
            std::string unbanStr = "";

            switch(row.id) {
                case 1:
                case 2:
                    banStr = "Ban";
                    unbanStr = "Unban";
                    break;
                case 3:
                case 4:
                    banStr = "Lock";
                    unbanStr = "Unlock";
                    break;
                default:
                    banStr = "Unknown";
                    unbanStr = "Unknown";
                    break;
            }

            auto banSpr = ButtonSprite::create(banStr.c_str(), 48.f, true, "bigFont.fnt", "GJ_button_06.png", 24.f, 0.5f);
            row.m_banBtn = CCMenuItemSpriteExtra::create(
                banSpr,
                this,
                menu_selector(AspectBanPopup::onAspectBan)
            );
            row.m_banBtn->setPosition({btnX, btnY});
            row.m_banBtn->setTag(row.id);
            m_buttonMenu->addChild(row.m_banBtn);

            auto unbanSpr = ButtonSprite::create(unbanStr.c_str(), 48.f, true, "bigFont.fnt", "GJ_button_01.png", 24.f, 0.5f);
            row.m_unbanBtn = CCMenuItemSpriteExtra::create(
                unbanSpr,
                this,
                menu_selector(AspectBanPopup::onAspectBan)
            );
            row.m_unbanBtn->setPosition({btnX + 72.f, btnY});
            row.m_unbanBtn->setTag(row.id);
            m_buttonMenu->addChild(row.m_unbanBtn);
        }

        this->setupPagination();
        this->updateRows();
        
        return true;
    }

    void setupPagination() {
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        prevSpr->setScale(0.7f);

        m_fields->m_prevBtn = CCMenuItemSpriteExtra::create(
            prevSpr,
            this,
            menu_selector(AspectBanPopup::onAspectPrevPage)
        );
        m_fields->m_prevBtn->setPosition(m_buttonMenu->convertToNodeSpace({winSize.width / 2.f - 220.f, winSize.height / 2.f}));
        m_buttonMenu->addChild(m_fields->m_prevBtn);

        auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        nextSpr->setScale(0.7f);
        nextSpr->setFlipX(true);
        
        m_fields->m_nextBtn = CCMenuItemSpriteExtra::create(
            nextSpr,
            this,
            menu_selector(AspectBanPopup::onAspectNextPage)
        );
        m_fields->m_nextBtn->setPosition(m_buttonMenu->convertToNodeSpace({winSize.width / 2.f + 220.f, winSize.height / 2.f}));
        m_buttonMenu->addChild(m_fields->m_nextBtn);
    }

    void updateRows() {
        int page = m_fields->m_aspectPage;

        for(auto* node : m_fields->m_GJPage0Nodes) node->setVisible(page == 0);

        for(int i = 0; i < 4; i++) {
                if(m_banButtons[i]) m_banButtons[i]->setVisible(page == 0);
                if(m_unbanButtons[i]) m_unbanButtons[i]->setVisible(page == 0);
                if(m_durationDropdowns[i]) m_durationDropdowns[i]->setVisible(page == 0);
        }

        for(auto* node : m_fields->m_GJPage1Nodes) node->setVisible(page == 1);

        if(page == 0) {    
            AccountBanPopup::refreshBanRows();

            for(int i = 4; i < 7; i++) {
                if(m_banButtons[i]) m_banButtons[i]->setVisible(false);
                if(m_unbanButtons[i]) m_unbanButtons[i]->setVisible(false);
            }
        } else if(page == 1) {
            for(int i = 0; i < 4; i++) {
                if(m_banButtons[i]) m_banButtons[i]->setVisible(false);
                if(m_unbanButtons[i]) m_unbanButtons[i]->setVisible(false);
            }

            bool trendingBanned = (m_trendingBanState >= 2);
            bool trendingAllowed = (m_trendingBanState == 1);
            if (m_banButtons[4]) m_banButtons[4]->setVisible(!trendingBanned || trendingAllowed);
            if (m_unbanButtons[4]) m_unbanButtons[4]->setVisible(trendingBanned || !trendingAllowed);

            bool queueMuted = (m_queueMuteTime > 0);
            if (m_banButtons[6]) m_banButtons[6]->setVisible(!queueMuted);
            if (m_unbanButtons[6]) m_unbanButtons[6]->setVisible(queueMuted);
        } else {
            for(int i = 0; i < 7; i++) {
                if (m_banButtons[i]) m_banButtons[i]->setVisible(false);
                if (m_unbanButtons[i]) m_unbanButtons[i]->setVisible(false);
            }
        }

        for(auto& row : m_fields->m_aspectRows) {
            bool show = (row.page == page);
            bool isBanned = (row.state > 0);

            std::string bannedStr = "";
            std::string unbannedStr = "";

            switch(row.id) {
                case 1:
                case 2:
                    bannedStr = "banned";
                    unbannedStr = "not banned";
                    break;
                case 3:
                    bannedStr = "locked";
                    unbannedStr = "unlocked";
                    break;
                case 4:
                    bannedStr = "purged";
                    unbannedStr = "not purged";
                    break;
                default:
                    bannedStr = unbannedStr = "Unknown";
                    break;
            }

            row.m_titleLabel->setVisible(show);
            row.m_statusLabel->setVisible(show);
            row.m_statusLabel->setString(isBanned ? bannedStr.c_str() : unbannedStr.c_str());
            row.m_statusLabel->setColor(isBanned ? ccColor3B{255, 120, 120} : row.id == 3 || row.id == 4 ? ccColor3B{120, 255, 120} : ccColor3B{200, 200, 200});
            row.m_rowBg->setVisible(show);

            row.m_banBtn->setVisible(show && !isBanned);
            row.m_unbanBtn->setVisible(show && isBanned);
        }

        if(m_fields->m_prevBtn) m_fields->m_prevBtn->setVisible(page > 0);
        if(m_fields->m_nextBtn) m_fields->m_nextBtn->setVisible(page < m_fields->m_totalPages - 1);
    }

    void onAspectPrevPage(CCObject*) {
        if(m_fields->m_aspectPage > 0) {
            m_fields->m_aspectPage--;
            this->updateRows();
        }
    }
    void onAspectNextPage(CCObject*) {
        if(m_fields->m_aspectPage < m_fields->m_totalPages - 1) {
            m_fields->m_aspectPage++;
            this->updateRows();
        }
    }

    void onAspectBan(CCObject* sender) {
        int actionTag = sender->getTag() + 100;

        auto* row = getRowByID(actionTag - 100);

        if(row->state > 0) actionTag -= actionTag*2;

        if(!row) return;

        std::string title = "";
        std::string body = "";
        std::string btnLabel = "";
        std::string bodyExtra = "";
        std::string banName = "";
        std::vector<int> categories;

        if(row->state > 0) {
            title = actionTag == -103 ? "Confirm unlock" : actionTag == -104 ? "Unlock account" : "Confirm unban";
            btnLabel = actionTag == -103 ? "Unlock" : actionTag == -104 ? "Unlock" : "Unban";

            switch(actionTag) {
                case -101:
                    bodyExtra = "<cy>leaderboard</c>?\nThey show up to the tab again.";
                    banName = "leaderboard";
                    break;
                case -102:
                    bodyExtra = "<cy>creators' leaderboard</c>?\nThey show up to the tab again.";
                    banName = "creator";
                default:
                    bodyExtra = "";
                    break;
            }

            body = actionTag == -103 ? 
            fmt::format("Unlock <cg>{}</c> from <cy>changing their username</c>?", m_userName) 
            : 
            actionTag == -104 ? fmt::format("Unlock <cg>{}</c>?\nUnlocks the account. All it posted will remain gone.", m_userName)
            :
            fmt::format("Lift <cg>all</c> {} bans from <cg>{}</c>", banName, m_userName);
        } else {
            title = actionTag == 103 ? "Confirm lock" : actionTag == 104 ? "Purge account" : "Confirm ban";
            btnLabel = actionTag == 103 ? "Lock" : actionTag == 104 ? "Purge" : "Ban";

            switch(actionTag) {
                case 101:
                    bodyExtra = "<cy>leaderboard</c>?\nThey leave the tab until unbanned.";
                    categories = {1};
                    break;
                case 102:
                    bodyExtra = "<cy>creators' leaderboard</c>?\nThey leave the tab until unbanned.";
                    categories = {0, 1, 4, 5};
                    break;
                case 103:
                    categories = {0, 2, 3, 4, 7};
                    break;
                case 104:
                    categories = {0, 1, 2, 3, 4, 5, 6, 7};
                    break;
                default:
                    bodyExtra = "";
                    break;
            }

            body = actionTag == 103 ? 
            fmt::format("Lock <cg>{}</c> from <cy>changing their username</c>?", m_userName) 
            : 
            actionTag == 104 ? fmt::format("<cr>Purge</c> <cg>{}</c>?\nLocks the account and deletes all it posted.", m_userName)
            :
            fmt::format("Ban <cg>{}</c> from the {}", m_userName, bodyExtra);
        }

        AdminActionConfirmPopup::create(
            this,
            actionTag,
            title.c_str(),
            body,
            btnLabel.c_str(),
            categories,
            "",
            false
        )->show();
    }
    void refreshBanRows() {    
        AccountBanPopup::refreshBanRows();

        if(m_fields->m_aspectPage != 0) {
            this->updateRows();
        }
    }
    AspectBanRow* getRowByID(int ID) { 
        for(auto& row : m_fields->m_aspectRows) if(row.id == ID) return &row;
        return nullptr;
    }
};

// Support for types of ban

class $modify(AspectActionConfirm, AdminActionConfirmPopup) {
    void onConfirm(CCObject* sender) {
        if(m_actionID >= 100) {
            std::string banStart = "";
            std::string banFinish = "";
            std::string endpoint = "";
            switch(m_actionID) {
                case 101:
                    banStart = "Applying leaderboard ban...";
                    banFinish = "Leaderboard ban applied.";
                    endpoint = "adminLeaderboardBan.php";
                    break;
                case 102:
                    banStart = "Applying creator ban...";
                    banFinish = "Creator ban applied.";
                    endpoint = "adminCreatorBan.php";
                    break;
                case 103:
                    banStart = "Locking username...";
                    banFinish = "Username locked.";
                    endpoint = "adminNameLock.php";
                    break;
                case 104: 
                    banStart = "Purging account...";
                    banFinish = "Account purged.";
                    endpoint = "adminPurgeAccount.php";
                    break;
                default:
                    banStart = "Unknown";
                    banFinish = "Unknown";
                    endpoint = "";
                    break;
            }
            auto upopup = UploadActionPopup::create(nullptr, fmt::format("{}", banStart));
            upopup->show();
            this->onClose(sender);
        } else if(m_actionID < -99) {
            std::string banStart = "";
            std::string banFinish = "";
            std::string endpoint = "";
            switch(m_actionID) {
                case 101:
                    banStart = "Removing leaderboard ban...";
                    banFinish = "Leaderboard ban removed.";
                    endpoint = "adminLeaderboardUnban.php";
                    break;
                case 102:
                    banStart = "Removing creator ban...";
                    banFinish = "Creator ban removed.";
                    endpoint = "adminCreatorUnban.php";
                    break;
                case 103:
                    banStart = "Unlocking username...";
                    banFinish = "Username unlocked.";
                    endpoint = "adminNameUnlock.php";
                    break;
                case 104: 
                    banStart = "Unlocking account...";
                    banFinish = "Account unlocked.";
                    endpoint = "adminUnlockAccount.php";
                    break;
                default:
                    banStart = "Unknown";
                    banFinish = "Unknown";
                    endpoint = "";
                    break;
            }
            auto upopup = UploadActionPopup::create(nullptr, fmt::format("{}", banStart));
            upopup->show();
            this->onClose(sender);
        } else {
            AdminActionConfirmPopup::onConfirm(sender);
        }
    }
};