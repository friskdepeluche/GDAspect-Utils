#include <Geode/Geode.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/GJAccountManager.hpp>
#include <Geode/binding/UploadActionPopup.hpp>
#include "DevRatePopup.hpp"
#include "Geode/cocos/cocoa/CCObject.h"
#include "Geode/cocos/sprite_nodes/CCSprite.h"
#include "Geode/cocos/sprite_nodes/CCSpriteFrameCache.h"
#include "Geode/ui/Layout.hpp"
#include "ccTypes.h"
#include <Geode/utils/web.hpp>
#include "../../Managers/SettingsManager.hpp"

struct Fields {
    TaskHolder<web::WebResponse> m_listener;
};

bool DevRatePopupComplex::init(bool platformer, int LevelId) {
    if(!Popup::init(380.f, 180.f)) return false;

    std::string title = fmt::format("Admin: set {}", platformer ? "moons" : "stars");
    this->setTitle(title, "bigFont.fnt", 1.f);

    this->m_noElasticity = fastMenu;

    levelId = LevelId;

    m_closeBtn->removeFromParentAndCleanup(true);

    auto cancelSpr = ButtonSprite::create("Cancel", 0, false, "goldFont.fnt", "GJ_button_01.png", 30, 1.f);

    auto cancelBtn = CCMenuItemSpriteExtra::create(
        cancelSpr,
        this,
        menu_selector(DevRatePopupComplex::onCancel)
    );
    cancelBtn->setID("cancel-button"_spr);
    m_buttonMenu->addChildAtPosition(cancelBtn, Anchor::Bottom, {-60.f, 25.f});

    m_submitSpr = ButtonSprite::create("Submit", 0, false, "goldFont.fnt", "GJ_button_01.png", 30, 1.f);
    m_submitSpr->setColor({166, 166, 166});

    auto m_submitBtn = CCMenuItemSpriteExtra::create(
        m_submitSpr,
        this,
        menu_selector(DevRatePopupComplex::onSubmit)
    );
    m_submitBtn->setID("submit-button"_spr);
    m_buttonMenu->addChildAtPosition(m_submitBtn, Anchor::Bottom, {60, 25.f});

    auto *coinSprite = CCSprite::createWithSpriteFrameName("GJ_coinsIcon2_001.png");
    coinSprite->setScale(coinSprite->getScale() * 1.25f);
    
    m_coinsButton = CCMenuItemSpriteExtra::create(
        coinSprite,
        this,
        menu_selector(DevRatePopupComplex::toggleCoins)
    );
    m_coinsButton->setColor({60, 60, 60});
    m_coinsButton->setID("toggle-coins-button"_spr);
    m_buttonMenu->addChildAtPosition(m_coinsButton, Anchor::TopLeft);

    zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
    tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);

    zeroBtn = CCMenuItemSpriteExtra::create(
        zeroSpr,
        this,
        menu_selector(DevRatePopupComplex::zeroSel)
    );
    zeroBtn->setID("zero-stars-button");
    m_buttonMenu->addChildAtPosition(zeroBtn, Anchor::TopRight);

    oneBtn = CCMenuItemSpriteExtra::create(
    oneSpr,
    this,
    menu_selector(DevRatePopupComplex::oneSel)
    );
    oneBtn->setID("one-stars-button");
    m_buttonMenu->addChildAtPosition(oneBtn, Anchor::Center, {-138.f, 26.f});
    
    twoBtn = CCMenuItemSpriteExtra::create(
    twoSpr,
    this,
    menu_selector(DevRatePopupComplex::twoSel)
    );
    twoBtn->setID("two-stars-button");
    m_buttonMenu->addChildAtPosition(twoBtn, Anchor::Center, {-138.f + 54, 26.f});

    threeBtn = CCMenuItemSpriteExtra::create(
    threeSpr,
    this,
    menu_selector(DevRatePopupComplex::threeSel)
    );
    threeBtn->setID("three-stars-button");
    m_buttonMenu->addChildAtPosition(threeBtn, Anchor::Center, {-138.f + 54 * 2, 26.f});

    fourBtn = CCMenuItemSpriteExtra::create(
    fourSpr,
    this,
    menu_selector(DevRatePopupComplex::fourSel)
    );
    fourBtn->setID("four-stars-button");
    m_buttonMenu->addChildAtPosition(fourBtn, Anchor::Center, {-138.f + 54 * 3, 26.f});

    fiveBtn = CCMenuItemSpriteExtra::create(
    fiveSpr,
    this,
    menu_selector(DevRatePopupComplex::fiveSel)
    );
    fiveBtn->setID("five-stars-button");
    m_buttonMenu->addChildAtPosition(fiveBtn, Anchor::Center, {-138.f + 54 * 4, 26.f});

    sixBtn = CCMenuItemSpriteExtra::create(
    sixSpr,
    this,
    menu_selector(DevRatePopupComplex::sixSel)
    );
    sixBtn->setID("six-stars-button");
    m_buttonMenu->addChildAtPosition(sixBtn, Anchor::Center, {-138.f, -20.f});

    sevenBtn = CCMenuItemSpriteExtra::create(
    sevenSpr,
    this,
    menu_selector(DevRatePopupComplex::sevenSel)
    );
    sevenBtn->setID("seven-stars-button");
    m_buttonMenu->addChildAtPosition(sevenBtn, Anchor::Center, {-138.f + 54, -20.f});

    eightBtn = CCMenuItemSpriteExtra::create(
    eightSpr,
    this,
    menu_selector(DevRatePopupComplex::eightSel)
    );
    eightBtn->setID("eight-stars-button");
    m_buttonMenu->addChildAtPosition(eightBtn, Anchor::Center, {-138.f + 54 * 2, -20.f});

    nineBtn = CCMenuItemSpriteExtra::create(
    nineSpr,
    this,
    menu_selector(DevRatePopupComplex::nineSel)
    );
    nineBtn->setID("nine-stars-button");
    m_buttonMenu->addChildAtPosition(nineBtn, Anchor::Center, {-138.f + 54 * 3, -20.f});

    tenBtn = CCMenuItemSpriteExtra::create(
    tenSpr,
    this,
    menu_selector(DevRatePopupComplex::tenSel)
    );
    tenBtn->setID("ten-stars-button");
    m_buttonMenu->addChildAtPosition(tenBtn, Anchor::Center, {-138.f + 54 * 4, -20.f});

    diffSprite = CCSprite::createWithSpriteFrameName("difficulty_00_btn_001.png");
    diffSprite->setScale(1.25f);
    m_mainLayer->addChildAtPosition(diffSprite, Anchor::Center, {142.f, 3.f});

    return true;
}

DevRatePopupComplex* DevRatePopupComplex::create(int levelID, bool platformer) {
    auto ret = new DevRatePopupComplex();

    if(ret->init(platformer, levelID)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void DevRatePopupComplex::onCancel(CCObject *sender) {
    this->onClose(sender);
}

void DevRatePopupComplex::onSubmit(CCObject *sender) {
    if(stars <= -1) {
        return;
    }
    auto upa = UploadActionPopup::create(nullptr, "Setting stars");
    this->addChild(upa);

    std::string data = fmt::format("levelID={}&stars={}&coins={}&accountID={}&gjp2={}", levelId, stars, verifyCoins ? 1 : 0, GJAccountManager::sharedState()->m_accountID, GJAccountManager::sharedState()->m_GJP2);

    auto req = web::WebRequest();

    req.header("Content-type", "application/x-www-form-urlencoded");

    req.bodyString(data);

    m_listener.spawn(
        req.post("https://gdaspect.ps.fhgdps.com/rateGJStarsDev.php"),
        [upa](web::WebResponse res) {
            if(res.ok()) {
                std::string srvRes = res.string().unwrapOr("Error!");

                auto scene = CCDirector::get()->getRunningScene();

                for (auto pObj : CCArrayExt<CCObject*>(static_cast<CCScene*>(scene)->getChildren())) {
                    if(srvRes == "1") {
                        upa->showSuccessMessage("Rating submitted!");
                    } else {
                        upa->showFailMessage("Failed. Please try again later.");
                    }
                }

                if(!SettingsManager::disableDebugRes) {
                    log::info("Response: {}", srvRes);
                }
                
            } else {
                log::error("Web error. Code: {}", res.code());
            }

        }
    );

    

}
void DevRatePopupComplex::toggleCoins(CCObject *) {
    verifyCoins = !verifyCoins;
    m_coinsButton->setColor(verifyCoins ? ccColor3B{255, 255, 255} : ccColor3B{60, 60, 60});
}

void DevRatePopupComplex::updateButton(int stars) {
    switch(stars) {
        case 0:
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 1:
            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);

            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 2:
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 3:
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 4:
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 5:
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 6:
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 7:
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 8:
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 9:
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);
            break;
        case 10:
            tenSpr = ButtonSprite::create("10", 20, true, "bigFont.fnt", "GJ_button_01.png", 30, 0.5f);
            tenBtn->setNormalImage(tenSpr);

            oneSpr = ButtonSprite::create("1", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            oneBtn->setNormalImage(oneSpr);
            twoSpr = ButtonSprite::create("2", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            twoBtn->setNormalImage(twoSpr);
            threeSpr = ButtonSprite::create("3", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            threeBtn->setNormalImage(threeSpr);
            fourSpr = ButtonSprite::create("4", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fourBtn->setNormalImage(fourSpr);
            fiveSpr = ButtonSprite::create("5", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            fiveBtn->setNormalImage(fiveSpr);
            sixSpr = ButtonSprite::create("6", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sixBtn->setNormalImage(sixSpr);
            sevenSpr = ButtonSprite::create("7", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            sevenBtn->setNormalImage(sevenSpr);
            eightSpr = ButtonSprite::create("8", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            eightBtn->setNormalImage(eightSpr);
            nineSpr = ButtonSprite::create("9", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            nineBtn->setNormalImage(nineSpr);
            zeroSpr = ButtonSprite::create("0", 20, true, "bigFont.fnt", "GJ_button_04.png", 30, 0.5f);
            zeroBtn->setNormalImage(zeroSpr);
            break;
        default:
            log::warn("Unknown stars int. Stars: {}", stars);
            break;
    }
}

void DevRatePopupComplex::updateDiff(int stars) {
    auto *spriteCache = CCSpriteFrameCache::sharedSpriteFrameCache();

    static constexpr std::array diffVisuals {
        "difficulty_00_btn_001.png",
        "difficulty_auto_btn_001.png",
        "difficulty_01_btn_001.png",
        "difficulty_02_btn_001.png",
        "difficulty_03_btn_001.png",
        "difficulty_03_btn_001.png",
        "difficulty_04_btn_001.png",
        "difficulty_04_btn_001.png",
        "difficulty_05_btn_001.png",
        "difficulty_05_btn_001.png",
        "difficulty_06_btn_001.png"
    };

    auto frame = (stars >= 0 && stars <= diffVisuals.size() ? diffVisuals[stars] : "difficulty_00_btn_001.png");

    diffSprite->setDisplayFrame(spriteCache->spriteFrameByName(frame));
}

void DevRatePopupComplex::zeroSel(CCObject *) {
    stars = 0;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::oneSel(CCObject *) {
    stars = 1;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::twoSel(CCObject *) {
    stars = 2;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::threeSel(CCObject *) {
    stars = 3;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::fourSel(CCObject *) {
    stars = 4;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::fiveSel(CCObject *) {
    stars = 5;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::sixSel(CCObject *) {
    stars = 6;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::sevenSel(CCObject *) {
    stars = 7;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::eightSel(CCObject *) {
    stars = 8;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::nineSel(CCObject *) {
    stars = 9;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
void DevRatePopupComplex::tenSel(CCObject *) {
    stars = 10;
    m_submitSpr->setColor({255, 255, 255});
    updateButton(stars);
    updateDiff(stars);
}
