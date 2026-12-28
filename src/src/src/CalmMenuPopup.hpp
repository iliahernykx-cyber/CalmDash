#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

namespace CalmReset {
    inline void resetAllToVanilla() {
        auto* mod = Mod::get();
        mod->setSettingValue<std::string>("menu-theme", "Default");
        mod->setSettingValue<bool>("custom-bg-enable", false);
        mod->setSettingValue<std::filesystem::path>("custom-bg-image", "");
        mod->setSettingValue<float>("menu-buttons-opacity", 1.0f);
        mod->setSettingValue<std::string>("menu-layout", "Classic");
        mod->setSettingValue<bool>("custom-font-enable", false);
        mod->setSettingValue<std::string>("menu-music-preset", "Default (menuLoop)");
        mod->setSettingValue<std::filesystem::path>("menu-music-file", "");
        mod->setSettingValue<bool>("click-sound-enable", false);
        mod->setSettingValue<std::filesystem::path>("click-sound-file", "");
        mod->setSettingValue<bool>("ui-sound-enable", false);
        mod->setSettingValue<bool>("editor-sound-enable", false);
        mod->setSettingValue<bool>("show-best-percent", false);
        mod->setSettingValue<bool>("calm-quotes-enable", false);
        mod->setSettingValue<bool>("session-timer-enable", false);
        mod->setSettingValue<float>("night-tint-intensity", 0.0f);

        GameManager::sharedState()->playMenuMusic();
        FLAlertLayer::create(
            "CalmDash Reset",
            "Все функции отключены. Настройки возвращены к обычной Geometry Dash.",
            "OK"
        )->show();
    }
}
#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <vector>
#include <string>
#include "CalmMenuActions.hpp"

using namespace geode::prelude;

class CalmMenuPopup : public geode::Popup<> {
protected:
    int m_currentTab = 0;
    CCNode* m_contentContainer = nullptr;
    CCLabelBMFont* m_tabTitleLabel = nullptr;

    void addBoolToggle(CCNode* parent, float yPos, std::string const& title, std::string const& key) {
        bool val = Mod::get()->getSettingValue<bool>(key);
        auto* label = CCLabelBMFont::create(title.c_str(), "bigFont.fnt");
        label->setScale(0.44f);
        label->setAnchorPoint({0.f, 0.5f});
        label->setPosition({20.f, yPos});
        parent->addChild(label);

        auto* toggle = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(CalmMenuPopup::onToggleSetting), 0.82f);
        toggle->toggle(val);
        toggle->setID(key);
        toggle->setPosition({360.f, yPos});

        auto* menu = CCMenu::createWithItem(toggle);
        menu->setPosition({0.f, 0.f});
        parent->addChild(menu);
    }

    void addCycleOption(CCNode* parent, float yPos, std::string const& title, std::string const& key, std::vector<std::string> const& options) {
        std::string current = Mod::get()->getSettingValue<std::string>(key);
        auto* label = CCLabelBMFont::create(title.c_str(), "bigFont.fnt");
        label->setScale(0.44f);
        label->setAnchorPoint({0.f, 0.5f});
        label->setPosition({20.f, yPos});
        parent->addChild(label);

        auto* btnSpr = ButtonSprite::create(current.c_str(), 130, true, "goldFont.fnt", "GJ_button_05.png", 26.f, 0.45f);
        auto* btn = CCMenuItemSpriteExtra::create(btnSpr, this, menu_selector(CalmMenuPopup::onCycleSetting));
        btn->setID(key);
        btn->setUserObject(CCString::create(fmt::format("{}", fmt::join(options, "|"))));
        btn->setPosition({315.f, yPos});

        auto* menu = CCMenu::createWithItem(btn);
        menu->setPosition({0.f, 0.f});
        parent->addChild(menu);
    }

    void onToggleSetting(CCObject* sender) {
        auto* toggle = static_cast<CCMenuItemToggler*>(sender);
        Mod::get()->setSettingValue<bool>(toggle->getID(), !toggle->isToggled());
    }

    void onCycleSetting(CCObject* sender) {
        auto* btn = static_cast<CCMenuItemSpriteExtra*>(sender);
        auto* rawStr = static_cast<CCString*>(btn->getUserObject());
        if (!rawStr) return;

        auto options = geode::utils::string::split(rawStr->getCString(), "|");
        if (options.empty()) return;

        std::string key = btn->getID();
        std::string current = Mod::get()->getSettingValue<std::string>(key);
        size_t nextIdx = 0;
        for (size_t i = 0; i < options.size(); ++i) {
            if (options[i] == current) { nextIdx = (i + 1) % options.size(); break; }
        }
        Mod::get()->setSettingValue<std::string>(key, options[nextIdx]);
        this->rebuildTabContent();
    }

    void onToggleNightTint(CCObject*) {
        float cur = Mod::get()->getSettingValue<float>("night-tint-intensity");
        Mod::get()->setSettingValue<float>("night-tint-intensity", cur > 0.01f ? 0.0f : 0.2f);
        this->rebuildTabContent();
    }

    void onOpenGeodeSettings(CCObject*) { geode::openSettingsPopup(Mod::get()); }
    void onResetToVanilla(CCObject*) { CalmReset::resetAllToVanilla(); this->rebuildTabContent(); }
    void onSelectTab(CCObject* sender) { m_currentTab = sender->getTag(); this->rebuildTabContent(); }

    void rebuildTabContent() {
        if (!m_contentContainer) return;
        m_contentContainer->removeAllChildrenWithCleanup(true);

        if (m_currentTab == 0) {
            if (m_tabTitleLabel) m_tabTitleLabel->setString("Visuals & Themes");
            addCycleOption(m_contentContainer, 155.f, "Menu Theme:", "menu-theme", {"Default", "Peaceful Edition", "New Year"});
            addBoolToggle(m_contentContainer, 122.f, "Custom Menu Background", "custom-bg-enable");
            addBoolToggle(m_contentContainer, 90.f, "Global Custom Font", "custom-font-enable");
            addCycleOption(m_contentContainer, 58.f, "Font Style:", "custom-font-name", {
                "bigFont.fnt", "goldFont.fnt", "chatFont.fnt", "gjFont01.fnt", "gjFont05.fnt", "gjFont20.fnt", "gjFont40.fnt"
            });

            bool nightOn = Mod::get()->getSettingValue<float>("night-tint-intensity") > 0.01f;
            auto* nLabel = CCLabelBMFont::create("Night Eye-Comfort Tint", "bigFont.fnt");
            nLabel->setScale(0.44f);
            nLabel->setAnchorPoint({0.f, 0.5f});
            nLabel->setPosition({20.f, 26.f});
            m_contentContainer->addChild(nLabel);

            auto* nToggle = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(CalmMenuPopup::onToggleNightTint), 0.82f);
            nToggle->toggle(nightOn);
            nToggle->setPosition({360.f, 26.f});
            auto* nMenu = CCMenu::createWithItem(nToggle);
            nMenu->setPosition({0.f, 0.f});
            m_contentContainer->addChild(nMenu);
        } else if (m_currentTab == 1) {
            if (m_tabTitleLabel) m_tabTitleLabel->setString("Layout & Comfort UI");
            addCycleOption(m_contentContainer, 152.f, "Menu Layout:", "menu-layout", {"Classic", "Side Bar", "Thumb Comfort", "Minimalist Grid"});
            addBoolToggle(m_contentContainer, 118.f, "Show Best % in Level", "show-best-percent");
            addBoolToggle(m_contentContainer, 84.f, "Calm Quotes on Fail", "calm-quotes-enable");
            addBoolToggle(m_contentContainer, 50.f, "Session Playtime Timer", "session-timer-enable");
        } else if (m_currentTab == 2) {
            if (m_tabTitleLabel) m_tabTitleLabel->setString("Audio & Tactile Sounds");
            addCycleOption(m_contentContainer, 152.f, "Menu Music:", "menu-music-preset", {
                "Default (menuLoop)", "Stereo Madness", "Back On Track", "Jumper", "Cycles", "Electroman Adventures", "Dash"
            });
            addBoolToggle(m_contentContainer, 118.f, "Level Click Sounds", "click-sound-enable");
            addBoolToggle(m_contentContainer, 84.f, "UI Button Tap Sounds", "ui-sound-enable");
            addBoolToggle(m_contentContainer, 50.f, "Editor Action Sounds", "editor-sound-enable");
            addCycleOption(m_contentContainer, 18.f, "Click Sound:", "click-sound-preset", {
                "Soft Tap (playSound_01)", "Crystal Click (crystal01)", "Subtle Pop (chestClick)", "Achievement Tick (achievement_01)"
            });
        }
    }

    bool setup() override {
        this->setTitle("CalmDash Control Panel");
        auto winSize = m_mainLayer->getContentSize();

        m_tabTitleLabel = CCLabelBMFont::create("Visuals & Themes", "goldFont.fnt");
        m_tabTitleLabel->setScale(0.55f);
        m_tabTitleLabel->setPosition({winSize.width / 2.f, winSize.height - 46.f});
        m_mainLayer->addChild(m_tabTitleLabel);

        auto* tabsMenu = CCMenu::create();
        tabsMenu->setPosition({winSize.width / 2.f, winSize.height - 74.f});
        const char* tabNames[3] = {"Visuals", "Layout & UI", "Audio"};
        for (int i = 0; i < 3; ++i) {
            auto* spr = ButtonSprite::create(tabNames[i], 90, true, "bigFont.fnt", "GJ_button_04.png", 24.f, 0.45f);
            auto* btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(CalmMenuPopup::onSelectTab));
            btn->setTag(i);
            tabsMenu->addChild(btn);
        }
        tabsMenu->alignItemsHorizontallyWithPadding(10.f);
        m_mainLayer->addChild(tabsMenu);

        m_contentContainer = CCNode::create();
        m_contentContainer->setPosition({15.f, 45.f});
        m_mainLayer->addChild(m_contentContainer);

        auto* bottomMenu = CCMenu::create();
        bottomMenu->setPosition({winSize.width / 2.f, 26.f});
        auto* filesSpr = ButtonSprite::create("Files / Sliders", 125, true, "bigFont.fnt", "GJ_button_01.png", 26.f, 0.44f);
        auto* filesBtn = CCMenuItemSpriteExtra::create(filesSpr, this, menu_selector(CalmMenuPopup::onOpenGeodeSettings));
        auto* resetSpr = ButtonSprite::create("Reset to Vanilla", 135, true, "bigFont.fnt", "GJ_button_06.png", 26.f, 0.44f);
        auto* resetBtn = CCMenuItemSpriteExtra::create(resetSpr, this, menu_selector(CalmMenuPopup::onResetToVanilla));

        bottomMenu->addChild(filesBtn);
        bottomMenu->addChild(resetBtn);
        bottomMenu->alignItemsHorizontallyWithPadding(16.f);
        m_mainLayer->addChild(bottomMenu);

        this->rebuildTabContent();
        return true;
    }

public:
    static CalmMenuPopup* create() {
        auto* ret = new CalmMenuPopup();
        if (ret && ret->initAnchored(430.f, 295.f)) { ret->autorelease(); return ret; }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};
