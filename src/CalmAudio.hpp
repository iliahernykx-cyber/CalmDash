#pragma once
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCMenuItem.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <unordered_map>

using namespace geode::prelude;

namespace CalmAudio {
    inline std::string getOfficialTrackFilename(std::string const& preset) {
        static const std::unordered_map<std::string, std::string> tracks = {
            {"Stereo Madness", "StereoMadness.mp3"}, {"Back On Track", "BackOnTrack.mp3"},
            {"Polargeist", "Polargeist.mp3"}, {"Dry Out", "DryOut.mp3"},
            {"Base After Base", "BaseAfterBase.mp3"}, {"Cant Let Go", "CantLetGo.mp3"},
            {"Jumper", "Jumper.mp3"}, {"Time Machine", "TimeMachine.mp3"},
            {"Cycles", "Cycles.mp3"}, {"xStep", "xStep.mp3"},
            {"Clutterfunk", "Clutterfunk.mp3"}, {"Theory of Everything", "TheoryOfEverything.mp3"},
            {"Electroman Adventures", "Electroman.mp3"}, {"Clubstep", "Clubstep.mp3"},
            {"Electrodynamix", "Electrodynamix.mp3"}, {"Hexagon Force", "HexagonForce.mp3"},
            {"Blast Processing", "BlastProcessing.mp3"}, {"Theory of Everything 2", "TheoryOfEverything2.mp3"},
            {"Geometrical Dominator", "GeometricalDominator.mp3"}, {"Deadlocked", "Deadlocked.mp3"},
            {"Fingerdash", "Fingerdash.mp3"}, {"Dash", "Dash.mp3"}
        };
        auto it = tracks.find(preset);
        return (it != tracks.end()) ? it->second : "menuLoop.mp3";
    }

    inline std::string getBuiltInClickFilename(std::string const& preset) {
        if (preset == "Crystal Click (crystal01)") return "crystal01.ogg";
        if (preset == "Subtle Pop (chestClick)") return "chestClick.ogg";
        if (preset == "Achievement Tick (achievement_01)") return "achievement_01.ogg";
        return "playSound_01.ogg";
    }

    inline void playConfiguredClick(float pitch = 1.0f, float volumeScale = 1.0f) {
        auto* mod = Mod::get();
        float volume = mod->getSettingValue<float>("click-sound-volume") * volumeScale;
        if (volume <= 0.01f) return;

        auto customClickPath = mod->getSettingValue<std::filesystem::path>("click-sound-file");
        std::error_code ec;
        if (!customClickPath.empty() && std::filesystem::exists(customClickPath, ec)) {
            FMODAudioEngine::sharedEngine()->playEffect(
                geode::utils::string::pathToString(customClickPath), 1.0f, pitch, volume
            );
        } else {
            std::string preset = mod->getSettingValue<std::string>("click-sound-preset");
            FMODAudioEngine::sharedEngine()->playEffect(getBuiltInClickFilename(preset), 1.0f, pitch, volume);
        }
    }
}

class $modify(CalmGameManager, GameManager) {
    void playMenuMusic() {
        auto* mod = Mod::get();
        auto customFile = mod->getSettingValue<std::filesystem::path>("menu-music-file");
        std::string preset = mod->getSettingValue<std::string>("menu-music-preset");

        std::error_code ec;
        if (!customFile.empty() && std::filesystem::exists(customFile, ec)) {
            FMODAudioEngine::sharedEngine()->playMusic(geode::utils::string::pathToString(customFile), true, 0.5f, 0);
            return;
        }
        if (preset != "Default (menuLoop)") {
            FMODAudioEngine::sharedEngine()->playMusic(CalmAudio::getOfficialTrackFilename(preset), true, 0.5f, 0);
            return;
        }
        GameManager::playMenuMusic();
    }
};

class $modify(CalmPlayerObject, PlayerObject) {
    void pushButton(PlayerButton button) {
        PlayerObject::pushButton(button);
        auto* playLayer = PlayLayer::get();
        if (!playLayer || this != playLayer->m_player1) return;
        if (Mod::get()->getSettingValue<bool>("click-sound-enable")) {
            CalmAudio::playConfiguredClick(1.0f, 1.0f);
        }
    }
};

class $modify(CalmMenuItem, CCMenuItem) {
    void activate() {
        if (Mod::get()->getSettingValue<bool>("ui-sound-enable")) {
            CalmAudio::playConfiguredClick(1.12f, 0.75f);
        }
        CCMenuItem::activate();
    }
};

class $modify(CalmEditorUI, EditorUI) {
    void onCreateObject(int objectID) {
        EditorUI::onCreateObject(objectID);
        if (Mod::get()->getSettingValue<bool>("editor-sound-enable")) CalmAudio::playConfiguredClick(1.18f, 0.65f);
    }
    void onDeleteSelected(CCObject* sender) {
        EditorUI::onDeleteSelected(sender);
        if (Mod::get()->getSettingValue<bool>("editor-sound-enable")) CalmAudio::playConfiguredClick(0.85f, 0.65f);
    }
    void moveObjectCall(CCObject* sender) {
        EditorUI::moveObjectCall(sender);
        if (Mod::get()->getSettingValue<bool>("editor-sound-enable")) CalmAudio::playConfiguredClick(1.05f, 0.5f);
    }
    void transformObjectCall(CCObject* sender) {
        EditorUI::transformObjectCall(sender);
        if (Mod::get()->getSettingValue<bool>("editor-sound-enable")) CalmAudio::playConfiguredClick(1.08f, 0.55f);
    }
};
