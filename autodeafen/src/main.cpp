#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/Notification.hpp>

#ifndef GEODE_IS_WINDOWS
#error "AutoDeafen only supports Windows (it presses a key to toggle Discord)."
#endif

#include "keybind.hpp"

#include <chrono>
#include <mutex>
#include <optional>
#include <thread>

using namespace geode::prelude;

namespace {

    // Discord's "Toggle Deafen" is a toggle, so we track what *we* did and only
    // ever undo our own deafen.
    bool g_deafened = false;
    std::optional<autodeafen::Keybind> g_activeKeybind;
    bool g_warnedBadKeybind = false;
    std::mutex g_keyMutex;

    INPUT makeKeyInput(WORD vk, bool release) {
        bool extended = false;
        switch (vk) {
            case VK_INSERT: case VK_DELETE: case VK_HOME: case VK_END:
            case VK_PRIOR: case VK_NEXT: case VK_UP: case VK_DOWN:
            case VK_LEFT: case VK_RIGHT: case VK_LWIN: case VK_RWIN:
            case VK_DIVIDE: case VK_NUMLOCK: case VK_SNAPSHOT:
                extended = true;
                break;
            default:
                break;
        }

        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = vk;
        in.ki.wScan = static_cast<WORD>(MapVirtualKeyA(vk, MAPVK_VK_TO_VSC));
        in.ki.dwFlags = (release ? KEYEVENTF_KEYUP : 0) | (extended ? KEYEVENTF_EXTENDEDKEY : 0);
        return in;
    }

    void sendKey(WORD vk, bool release) {
        INPUT in = makeKeyInput(vk, release);
        SendInput(1, &in, sizeof(INPUT));
    }

    // Runs on its own thread so the sleeps never stall the game. The mutex keeps
    // two presses from interleaving their modifier events.
    void pressKeybind(autodeafen::Keybind kb) {
        using namespace std::chrono_literals;
        std::lock_guard lock(g_keyMutex);

        for (auto m : kb.modifiers) {
            sendKey(m, false);
            std::this_thread::sleep_for(10ms);
        }
        sendKey(kb.key, false);
        std::this_thread::sleep_for(40ms);
        sendKey(kb.key, true);
        for (auto it = kb.modifiers.rbegin(); it != kb.modifiers.rend(); ++it) {
            std::this_thread::sleep_for(10ms);
            sendKey(*it, true);
        }
        std::this_thread::sleep_for(60ms);
    }

    void deafen() {
        if (g_deafened) return;

        auto parsed = autodeafen::parseKeybind(
            Mod::get()->getSettingValue<std::string>("keybind")
        );
        if (!parsed) {
            if (!g_warnedBadKeybind) {
                g_warnedBadKeybind = true;
                log::warn("AutoDeafen: could not parse the keybind setting");
                Notification::create(
                    "AutoDeafen: invalid keybind in mod settings",
                    NotificationIcon::Error
                )->show();
            }
            return;
        }
        g_warnedBadKeybind = false;

        // Remember exactly what we pressed so undeafening still works even if
        // the setting gets edited mid-run.
        g_activeKeybind = *parsed;
        g_deafened = true;
        std::thread(pressKeybind, *parsed).detach();
    }

    void undeafen() {
        if (!g_deafened) return;
        g_deafened = false;
        if (g_activeKeybind) {
            std::thread(pressKeybind, *g_activeKeybind).detach();
        }
    }

    bool settingEnabled() {
        return Mod::get()->getSettingValue<bool>("enabled");
    }

    bool settingUndeafenOnDeath() {
        return Mod::get()->getSettingValue<bool>("undeafen-on-death");
    }

    bool settingSkipPractice() {
        return Mod::get()->getSettingValue<bool>("skip-practice");
    }

    int64_t settingDeafenPercent() {
        return Mod::get()->getSettingValue<int64_t>("deafen-percent");
    }

}

class $modify(AutoDeafenPlayLayer, PlayLayer) {
    struct Fields {
        bool m_finished = false;
    };

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->m_finished = false;

        // Restarted without dying while deafened: behave like a death if the
        // user wants that. With a 0% threshold we simply stay deafened.
        if (g_deafened && settingUndeafenOnDeath() && settingDeafenPercent() > 0) {
            undeafen();
        }
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (!settingEnabled()) {
            undeafen();
            return;
        }
        if (!m_player1) return;

        if (m_isPracticeMode && settingSkipPractice()) {
            undeafen();
            return;
        }

        if (g_deafened || m_fields->m_finished || m_player1->m_isDead) return;

        if (this->getCurrentPercent() >= static_cast<float>(settingDeafenPercent())) {
            deafen();
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);

        // Only react to a real death (noclip and the anti-cheat spike don't kill).
        if (!player || !player->m_isDead) return;
        if (settingUndeafenOnDeath()) undeafen();
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        m_fields->m_finished = true;
        undeafen();
    }

    void onQuit() {
        // Don't leave the player deafened after leaving the level.
        undeafen();
        PlayLayer::onQuit();
    }
};
