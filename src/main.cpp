#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <filesystem>

using namespace geode::prelude;

template<typename T>
int extractPercent(T const& val) {
    if constexpr (requires { val.value_or(0); }) {
        return static_cast<int>(val.value_or(0));
    } else {
        return static_cast<int>(val);
    }
}

void applyMenuOpacity(CCNode* parent, GLubyte opacity) {
    if (!parent) return;
    if (auto menu = typeinfo_cast<CCMenu*>(parent)) {
        for (auto* child : CCArrayExt<CCNode*>(menu->getChildren())) {
            if (auto rgba = typeinfo_cast<CCRGBAProtocol*>(child)) {
                rgba->setOpacity(opacity);
            }
        }
    }
    for (auto* child : CCArrayExt<CCNode*>(parent->getChildren())) {
        if (typeinfo_cast<CCMenu*>(child)) {
            applyMenuOpacity(child, opacity);
        }
    }
}

class $modify(CalmFontHook, CCLabelBMFont) {
    static CCLabelBMFont* create(char const* str, char const* fntFile, float width, CCTextAlignment alignment, CCPoint imageOffset) {
        if (fntFile && Mod::get()->getSettingValue<bool>("font-enable")) {
            std::string orig(fntFile);
            if (orig.find("geode.") == std::string::npos && orig.find("UIFont") == std::string::npos) {
                auto selectedFont = Mod::get()->getSettingValue<std::string>("font-style");
                if (!selectedFont.empty()) {
                    fntFile = selectedFont.c_str();
                }
            }
        }
        return CCLabelBMFont::create(str, fntFile, width, alignment, imageOffset);
    }
};

class $modify(CalmMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto theme = mod->getSettingValue<std::string>("theme");
        if (auto title = typeinfo_cast<CCSprite*>(this->getChildByID("main-title"))) {
            if (theme == "Peaceful Edition") {
                title->setColor({150, 255, 220});
                auto subLabel = CCLabelBMFont::create("Peaceful Edition", "goldFont.fnt");
                subLabel->setScale(0.55f);
                subLabel->setColor({180, 255, 235});
                subLabel->setPosition({title->getPositionX(), title->getPositionY() - 32.f});
                subLabel->setID("calmdash-theme-subtitle"_spr);
                this->addChild(subLabel, 10);
            } else if (theme == "New Year") {
                title->setColor({170, 230, 255});
                auto subLabel = CCLabelBMFont::create("New Year Edition", "goldFont.fnt");
                subLabel->setScale(0.55f);
                subLabel->setColor({210, 245, 255});
                subLabel->setPosition({title->getPositionX(), title->getPositionY() - 32.f});
                subLabel->setID("calmdash-theme-subtitle"_spr);
                this->addChild(subLabel, 10);

                if (auto snow = CCParticleSnow::create()) {
                    snow->setPosition({winSize.width / 2.f, winSize.height});
                    snow->setPosVar({winSize.width / 2.f, 0.f});
                    snow->setLife(6.f);
                    snow->setSpeed(45.f);
                    snow->setSpeedVar(15.f);
                    snow->setStartSize(4.f);
                    snow->setEndSize(2.f);
                    snow->setID("calmdash-snow"_spr);
                    this->addChild(snow, 1);
                }
            }
        }

        if (mod->getSettingValue<bool>("custom-bg-enable")) {
            if (auto oldBg = this->getChildByID("main-menu-bg")) {
                oldBg->setVisible(false);
            }

            auto imgPath = mod->getSettingValue<std::filesystem::path>("custom-bg-image");
            std::error_code ec;
            if (!imgPath.empty() && std::filesystem::exists(imgPath, ec)) {
                if (auto customSprite = CCSprite::create(imgPath.string().c_str())) {
                    customSprite->setPosition(winSize / 2.f);
                    float scaleX = winSize.width / customSprite->getContentSize().width;
                    float scaleY = winSize.height / customSprite->getContentSize().height;
                    customSprite->setScale(std::max(scaleX, scaleY));
                    customSprite->setID("calmdash-custom-bg"_spr);
                    this->addChild(customSprite, -10);
                }
            } else {
                auto bgColor = mod->getSettingValue<ccColor3B>("custom-bg-color");
                auto colorLayer = CCLayerColor::create(ccc4(bgColor.r, bgColor.g, bgColor.b, 255));
                colorLayer->setID("calmdash-color-bg"_spr);
                this->addChild(colorLayer, -10);
            }
        }

        auto layout = mod->getSettingValue<std::string>("menu-layout");
        auto mainMenu = this->getChildByID("main-menu");
        auto bottomMenu = this->getChildByID("bottom-menu");
        auto rightMenu = this->getChildByID("right-side-menu");
        auto profileMenu = this->getChildByID("profile-menu");

        if (layout == "Side Bar" && mainMenu) {
            mainMenu->setPosition({75.f, winSize.height / 2.f - 10.f});
            mainMenu->setScale(0.72f);
            if (auto playBtn = mainMenu->getChildByID("play-button")) playBtn->setPosition({0.f, 65.f});
            if (auto iconBtn = mainMenu->getChildByID("icon-kit-button")) iconBtn->setPosition({0.f, -5.f});
            if (auto editBtn = mainMenu->getChildByID("editor-button")) editBtn->setPosition({0.f, -75.f});
            if (profileMenu) profileMenu->setPosition({75.f, winSize.height - 35.f});
        } else if (layout == "Thumb Comfort" && mainMenu) {
            mainMenu->setPosition({winSize.width / 2.f, 75.f});
            mainMenu->setScale(0.85f);
            if (auto iconBtn = mainMenu->getChildByID("icon-kit-button")) iconBtn->setPosition({-130.f, 0.f});
            if (auto playBtn = mainMenu->getChildByID("play-button")) playBtn->setPosition({0.f, 10.f});
            if (auto editBtn = mainMenu->getChildByID("editor-button")) editBtn->setPosition({130.f, 0.f});
            if (bottomMenu) {
                bottomMenu->setPosition({winSize.width / 2.f, winSize.height - 85.f});
                bottomMenu->setScale(0.8f);
            }
        } else if (layout == "Minimalist Grid") {
            if (bottomMenu) {
                bottomMenu->setScale(0.75f);
                bottomMenu->setPosition({winSize.width / 2.f, 28.f});
            }
            if (rightMenu) {
                rightMenu->setScale(0.85f);
                rightMenu->setPosition({winSize.width - 32.f, winSize.height / 2.f});
            }
        }

        double opacityFactor = mod->getSettingValue<double>("button-opacity");
        if (opacityFactor < 0.99) {
            float clamped = std::clamp(static_cast<float>(opacityFactor), 0.2f, 1.0f);
            GLubyte alpha = static_cast<GLubyte>(clamped * 255.f);
            applyMenuOpacity(this, alpha);
        }

        return true;
    }
};

class $modify(CalmMusicHook, GameManager) {
    void playMenuMusic() {
        auto mod = Mod::get();
        if (mod->getSettingValue<bool>("custom-music-enable")) {
            auto engine = FMODAudioEngine::sharedEngine();
            auto customFile = mod->getSettingValue<std::filesystem::path>("custom-music-file");
            std::error_code ec;

            if (!customFile.empty() && std::filesystem::exists(customFile, ec)) {
                engine->playMusic(customFile.string(), true, 0.5f, 0);
                return;
            } else {
                auto officialTrack = mod->getSettingValue<std::string>("official-music");
                if (!officialTrack.empty()) {
                    engine->playMusic(officialTrack, true, 0.5f, 0);
                    return;
                }
            }
        }
        GameManager::playMenuMusic();
    }
};

class $modify(CalmClickHook, PlayerObject) {
    void pushButton(PlayerButton p0) {
        PlayerObject::pushButton(p0);

        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("click-sounds-enable")) return;
        if (!PlayLayer::get()) return;

        float vol = static_cast<float>(mod->getSettingValue<double>("click-sound-volume"));
        if (vol <= 0.01f) return;

        auto customSound = mod->getSettingValue<std::filesystem::path>("custom-click-file");
        std::error_code ec;
        auto engine = FMODAudioEngine::sharedEngine();

        if (!customSound.empty() && std::filesystem::exists(customSound, ec)) {
            engine->playEffect(customSound.string(), 1.0f, 1.0f, vol);
        } else {
            auto builtinSound = mod->getSettingValue<std::string>("builtin-click-sound");
            if (!builtinSound.empty()) {
                engine->playEffect(builtinSound, 1.0f, 1.0f, vol);
            }
        }
    }
};

class $modify(CalmPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* bestLabel = nullptr;
        int bestPercent = 0;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (Mod::get()->getSettingValue<bool>("best-percent-enable") && level) {
            m_fields->bestPercent = extractPercent(level->m_normalPercent);
            auto bestLabel = CCLabelBMFont::create("Best: 0%", "bigFont.fnt");
            bestLabel->setScale(0.38f);
            bestLabel->setOpacity(200);
            bestLabel->setID("calmdash-best-percent"_spr);

            auto winSize = CCDirector::sharedDirector()->getWinSize();
            if (m_percentageLabel) {
                bestLabel->setPosition({
                    m_percentageLabel->getPositionX(),
                    m_percentageLabel->getPositionY() - 16.f
                });
            } else {
                bestLabel->setPosition({winSize.width / 2.f, winSize.height - 26.f});
            }
            this->addChild(bestLabel, 100);
            m_fields->bestLabel = bestLabel;
        }

        return true;
    }

    void update(float dt) {
        PlayLayer::update(dt);
        if (m_fields->bestLabel && Mod::get()->getSettingValue<bool>("best-percent-enable")) {
            int cur = static_cast<int>(this->getCurrentPercent());
            auto str = CCString::createWithFormat("%d%% / Best: %d%%", cur, m_fields->bestPercent);
            m_fields->bestLabel->setString(str->getCString());
        }
    }
};
