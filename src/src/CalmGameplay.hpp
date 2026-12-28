#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>

using namespace geode::prelude;

namespace CalmSession {
    inline auto startTime = std::chrono::steady_clock::now();

    inline int getElapsedMinutes() {
        auto now = std::chrono::steady_clock::now();
        return static_cast<int>(std::chrono::duration_cast<std::chrono::minutes>(now - startTime).count());
    }

    inline std::string getRandomCalmQuote() {
        static const std::vector<std::string> quotes = {
            "Take a deep breath, you got this.",
            "Every attempt makes you smoother.",
            "Stay calm and enjoy the rhythm.",
            "No rush. Focus on the beat.",
            "Almost there! Keep your flow.",
            "Relax your hands and try again."
        };
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<size_t> dist(0, quotes.size() - 1);
        return quotes[dist(rng)];
    }

    inline void applyNightTint(CCNode* parent) {
        if (!parent) return;
        float intensity = Mod::get()->getSettingValue<float>("night-tint-intensity");
        if (intensity <= 0.01f) return;

        auto alpha = static_cast<GLubyte>(std::clamp(intensity, 0.0f, 0.4f) * 255.f);
        auto* tint = CCLayerColor::create(ccc4(255, 165, 75, alpha));
        tint->setID("calmdash-night-tint"_spr);
        tint->setTouchEnabled(false);
        parent->addChild(tint, 999);
    }
}

class $modify(CalmPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* m_bestPercentLabel = nullptr;
        CCLabelBMFont* m_quoteLabel = nullptr;
        int m_cachedBestPercent = 0;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        CalmSession::applyNightTint(this);

        if (Mod::get()->getSettingValue<bool>("show-best-percent") && level) {
            m_fields->m_cachedBestPercent = level->m_normalPercent.value();
            auto* bestLabel = CCLabelBMFont::create(
                fmt::format("/ Best: {}%", m_fields->m_cachedBestPercent).c_str(), "bigFont.fnt"
            );
            if (bestLabel) {
                bestLabel->setScale(0.45f);
                bestLabel->setOpacity(215);
                bestLabel->setAnchorPoint({0.f, 0.5f});
                bestLabel->setID("calmdash-best-percent"_spr);
                if (auto* pctLabel = this->getChildByID("percentage-label")) {
                    bestLabel->setPosition({pctLabel->getPositionX() + 34.f, pctLabel->getPositionY()});
                } else {
                    bestLabel->setPosition({winSize.width / 2.f + 45.f, winSize.height - 14.f});
                }
                this->addChild(bestLabel, 15);
                m_fields->m_bestPercentLabel = bestLabel;
            }
        }

        if (Mod::get()->getSettingValue<bool>("calm-quotes-enable")) {
            auto* quote = CCLabelBMFont::create("", "chatFont.fnt");
            if (quote) {
                quote->setScale(0.75f);
                quote->setColor({200, 245, 235});
                quote->setOpacity(220);
                quote->setPosition({winSize.width / 2.f, 28.f});
                quote->setVisible(false);
                quote->setID("calmdash-quote"_spr);
                this->addChild(quote, 20);
                m_fields->m_quoteLabel = quote;
            }
        }
        return true;
    }

    void updateProgressbar() {
        PlayLayer::updateProgressbar();
        auto* bestLabel = m_fields->m_bestPercentLabel;
        if (!bestLabel || !m_level) return;

        int currentBest = std::max(m_fields->m_cachedBestPercent, static_cast<int>(this->getCurrentPercent()));
        if (currentBest != m_fields->m_cachedBestPercent && !m_isPracticeMode) {
            m_fields->m_cachedBestPercent = currentBest;
            bestLabel->setString(fmt::format("/ Best: {}%", currentBest).c_str());
            bestLabel->setColor({150, 255, 180});
        }
        if (auto* pctLabel = this->getChildByID("percentage-label")) {
            bestLabel->setVisible(pctLabel->isVisible());
            bestLabel->setPositionX(pctLabel->getPositionX() + (pctLabel->getScaledContentWidth() * 0.5f) + 6.f);
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        PlayLayer::destroyPlayer(player, obj);
        if (auto* quote = m_fields->m_quoteLabel) {
            quote->setString(CalmSession::getRandomCalmQuote().c_str());
            quote->setVisible(true);
        }
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (auto* quote = m_fields->m_quoteLabel) quote->setVisible(false);
    }
};
