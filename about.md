# AutoDeafen

Automatically deafens you in Discord while you play a level and undeafens you when you beat it.

## How it works

AutoDeafen presses the keyboard shortcut you give it, the same one Discord has bound to **Toggle Deafen**. It presses it once when your attempt starts (or when you reach the percent you choose) and once more when you complete the level.

## Setup

1. In Discord, open **Settings > Keybinds > Add a Keybind**, choose the action **Toggle Deafen**, and record a shortcut.
2. Open this mod's settings in Geode and type the same shortcut into **Discord Deafen Keybind**, for example `ctrl+shift+f9`.

Geometry Dash receives that key press too, so choose a combo the game does not use. Avoid space, the arrow keys and W/A/S/D.

## Settings

- **Enabled**: turn the mod on or off.
- **Discord Deafen Keybind**: modifiers `ctrl`, `shift`, `alt`, `win`, then one key (`a`-`z`, `0`-`9`, `f1`-`f24`, `space`, `numpad0`-`numpad9`, and more).
- **Deafen At %**: deafen once you reach this percent. `0` deafens right when the attempt starts.
- **Undeafen On Death**: undeafen when you die and deafen again after you pass the percent. Off by default, so you stay deafened until you beat the level or quit.
- **Ignore Practice Mode**: never deafen in practice mode.

## Notes

- Quitting the level from the pause menu undeafens you. Force-closing the game while deafened cannot, so you would need to undeafen yourself.
- If you were already deafened when you started the level, the mod would toggle you *undeafened*. Discord's shortcut is a toggle and the mod cannot read your current state.
- Windows only.
