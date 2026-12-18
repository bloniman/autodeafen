#pragma once

// Parses keybind strings like "ctrl+shift+f9" into Windows virtual-key codes.
// Kept separate from main.cpp so the parsing logic has no Geode dependency.

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <algorithm>
#include <cctype>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace autodeafen {

    struct Keybind {
        std::vector<WORD> modifiers;
        WORD key = 0;
    };

    inline std::string trim(std::string s) {
        auto notSpace = [](unsigned char c) { return !std::isspace(c); };
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
        s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
        return s;
    }

    inline std::string toLower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        return s;
    }

    inline bool allDigits(std::string const& s) {
        return !s.empty() && std::all_of(s.begin(), s.end(), [](unsigned char c) {
            return std::isdigit(c) != 0;
        });
    }

    inline std::optional<WORD> modifierVk(std::string const& t) {
        if (t == "ctrl" || t == "control") return static_cast<WORD>(VK_LCONTROL);
        if (t == "shift") return static_cast<WORD>(VK_LSHIFT);
        if (t == "alt") return static_cast<WORD>(VK_LMENU);
        if (t == "win" || t == "windows" || t == "meta" || t == "super" || t == "cmd") {
            return static_cast<WORD>(VK_LWIN);
        }
        return std::nullopt;
    }

    inline std::optional<WORD> mainKeyVk(std::string const& t) {
        static const std::unordered_map<std::string, WORD> named = {
            {"space", VK_SPACE},
            {"enter", VK_RETURN},
            {"return", VK_RETURN},
            {"tab", VK_TAB},
            {"esc", VK_ESCAPE},
            {"escape", VK_ESCAPE},
            {"backspace", VK_BACK},
            {"delete", VK_DELETE},
            {"del", VK_DELETE},
            {"insert", VK_INSERT},
            {"ins", VK_INSERT},
            {"home", VK_HOME},
            {"end", VK_END},
            {"pageup", VK_PRIOR},
            {"pgup", VK_PRIOR},
            {"pagedown", VK_NEXT},
            {"pgdn", VK_NEXT},
            {"up", VK_UP},
            {"down", VK_DOWN},
            {"left", VK_LEFT},
            {"right", VK_RIGHT},
            {"capslock", VK_CAPITAL},
            {"numlock", VK_NUMLOCK},
            {"scrolllock", VK_SCROLL},
            {"pause", VK_PAUSE},
            {"printscreen", VK_SNAPSHOT},
            {"minus", VK_OEM_MINUS},
            {"plus", VK_OEM_PLUS},
            {"equals", VK_OEM_PLUS},
            {"comma", VK_OEM_COMMA},
            {"period", VK_OEM_PERIOD},
            {"dot", VK_OEM_PERIOD},
            {"semicolon", VK_OEM_1},
            {"slash", VK_OEM_2},
            {"grave", VK_OEM_3},
            {"backtick", VK_OEM_3},
            {"lbracket", VK_OEM_4},
            {"backslash", VK_OEM_5},
            {"rbracket", VK_OEM_6},
            {"quote", VK_OEM_7},
            {"numpadmultiply", VK_MULTIPLY},
            {"numpadadd", VK_ADD},
            {"numpadsubtract", VK_SUBTRACT},
            {"numpaddecimal", VK_DECIMAL},
            {"numpaddivide", VK_DIVIDE},
        };

        if (auto it = named.find(t); it != named.end()) return it->second;

        // F1 - F24
        if (t.size() >= 2 && t[0] == 'f' && allDigits(t.substr(1))) {
            int n = std::stoi(t.substr(1));
            if (n >= 1 && n <= 24) return static_cast<WORD>(VK_F1 + n - 1);
            return std::nullopt;
        }

        // numpad0 - numpad9
        if (t.size() == 7 && t.rfind("numpad", 0) == 0 && std::isdigit(static_cast<unsigned char>(t[6]))) {
            return static_cast<WORD>(VK_NUMPAD0 + (t[6] - '0'));
        }

        // single letter, digit or symbol typed on the main keyboard
        if (t.size() == 1) {
            SHORT r = VkKeyScanA(t[0]);
            if (r == -1) return std::nullopt;
            // High byte bit 0 means the character needs Shift held. Refuse
            // instead of silently sending the wrong key; use "shift+" explicitly.
            if (HIBYTE(r) & 1) return std::nullopt;
            return static_cast<WORD>(LOBYTE(r));
        }

        return std::nullopt;
    }

    // Returns nullopt if the string isn't a valid keybind.
    inline std::optional<Keybind> parseKeybind(std::string const& raw) {
        std::vector<std::string> parts;
        std::string cur;
        for (char c : toLower(raw)) {
            if (c == '+') {
                parts.push_back(trim(cur));
                cur.clear();
            } else {
                cur += c;
            }
        }
        parts.push_back(trim(cur));

        Keybind kb;
        for (size_t i = 0; i < parts.size(); i++) {
            auto const& part = parts[i];
            if (part.empty()) return std::nullopt;

            if (i + 1 < parts.size()) {
                auto mod = modifierVk(part);
                if (!mod) return std::nullopt;
                kb.modifiers.push_back(*mod);
            } else {
                auto key = mainKeyVk(part);
                if (!key) return std::nullopt;
                kb.key = *key;
            }
        }
        return kb;
    }

} // namespace autodeafen
