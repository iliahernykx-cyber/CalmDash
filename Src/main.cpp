#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <filesystem>

using namespace geode::prelude;

template<typename T>
int getPercentVal(T const& v) {
    if constexpr (requires { v.value_or(0); }) {
        return v.value_or(0);
    } else {
        return static_cast<int>(v);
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

class $modify(CalmMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto theme = mod->getSettingValue<std::string>("theme");
        if (auto title = typeinfo_cast<CCSprite*>(this->getChildByID("main-title"))) {
            if (theme == "Peaceful Edition") {
                title->setColor({150, 255, 220});
                auto sub = CCLabelBMFont::create("Peaceful Edition", "goldFont.fnt");
                sub->setScale(0.55f);
                sub->setPosition({title->getPositionX(), title->getPositionY() - 32.f});
                this->addChild(sub, 10);
            } else if (theme == "New Year") {
                title->setColor({170, 230, 255});
                auto sub = CCLabelBMFont::create("New Year Edition", "goldFont.fnt");
                sub->setScale(0.55f);
                sub->setPosition({title->getPositionX(), title->getPositionY() - 32.f});
                this->addChild(sub, 10);

                if (auto snow = CCParticleSnow::create()) {
                    snow->setPosition({winSize.width / 2.f, winSize.height});
                    snow->setPosVar({winSize.width / 2.f, 0.f});
                    snow->setLife(6.f);
                    snow->setSpeed(45.f);
                    snow->setSpeedVar(15.f);
                    snow->setStartSize(4.f);
                    snow->setEndSize(2.f);
                    this->addChild(snow, 1);
                }
            }
        }

        if (mod->getSettingValue<bool>("custom-bg-enable")) {
            if (auto oldBg = this->getChildByID("main-menu-bg")) oldBg->setVisible(false);

            auto imgPath = mod->getSettingValue<std::filesystem::path>("custom-bg-image");
            std::error_code ec;
            if (!imgPath.empty() && std::filesystem::exists(imgPath, ec)) {
                if (auto sprite = CCSprite::create(imgPath.string().c_str())) {
                    sprite->setPosition(winSize / 2.f);
                    float sx = winSize.width / sprite->getContentSize().width;
                    float sy = winSize.height / sprite->getContentSize().height;
                    sprite->setScale(std::max(sx, sy));
                    this->addChild(sprite, -10);
                }
            } else {
                auto bgColor = mod->getSettingValue<ccColor3B>("custom-bg-color");
                auto layer = CCLayerColor::create(ccc4(bgColor.r, bgColor.g, bgColor.b, 255));
                this->addChild(layer, -10);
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
            if (auto b = mainMenu->getChildByID("play-button")) b->setPosition({0.f, 65.f});
            if (auto b = mainMenu->getChildByID("icon-kit-button")) b->setPosition({0.f, -5.f});
            if (auto b = mainMenu->getChildByID("editor-button")) b->setPosition({0.f, -75.f});
            if (profileMenu) profileMenu->setPosition({75.f, winSize.height - 35.f});
        } else if (layout == "Thumb Comfort" && mainMenu) {
            mainMenu->setPosition({winSize.width / 2.f, 75.f});
            mainMenu->setScale(0.85f);
            if (auto b = mainMenu->getChildByID("icon-kit-button")) b->setPosition({-130.f, 0.f});
            if (auto b = mainMenu->getChildByID("play-button")) b->setPosition({0.f, 10.f});
            if (auto b = mainMenu->getChildByID("editor-button")) b->setPosition({130.f, 0.f});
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
                auto official = mod->getSettingValue<std::string>("official-music");
                if (!official.empty()) {
                    engine->playMusic(official, true, 0.5f, 0);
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

        auto engine = FMODAudioEngine::sharedEngine();
        auto customSound = mod->getSettingValue<std::filesystem::path>("custom-click-file");
        std::error_code ec;

        if (!customSound.empty() && std::filesystem::exists(customSound, ec)) {
            engine->playEffect(customSound.string(), 1.0f, 1.0f, vol);
        } else {
            auto builtin = mod->getSettingValue<std::string>("builtin-click-sound");
            if (!builtin.empty()) engine->playEffect(builtin, 1.0f, 1.0f, vol);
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
            m_fields->bestPercent = getPercentVal(level->m_normalPercent);
            auto label = CCLabelBMFont::create("Best: 0%", "bigFont.fnt");
            label->setScale(0.38f);
            label->setOpacity(200);
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            label->setPosition({winSize.width / 2.f, winSize.height - 26.f});
            this->addChild(label, 100);
            m_fields->bestLabel = label;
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
