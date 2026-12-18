# AutoDeafen (Geode mod for Geometry Dash)

Presses your Discord **Toggle Deafen** keybind when you start a run and again when you beat the level.

Windows only. Built for Geode v6.1.0 and Geometry Dash 2.2091.

## Before you build

1. In `mod.json`, change `"id"` (`yourname.autodeafen`) and `"developer"` to your own. The id must be lowercase `author.modname`.
2. Make sure the `"geode"` field matches your installed SDK. Run `geode sdk version` and put that number there.
3. The `"gd"` version must match your game. If GD updated, change `"win"` to the new version.

## Build

Easiest, with no local toolchain: push this folder to a GitHub repo. The included workflow builds it, and the `.geode` file appears under the run's **Artifacts**.

Locally, with the [Geode CLI](https://docs.geode-sdk.org/getting-started/geode-cli) and the SDK installed:

```
geode build
```

Copy the resulting `.geode` file from `build/` into your Geometry Dash `geode/mods` folder if the CLI did not install it for you.

## Discord setup

1. Discord > Settings > Keybinds > Add a Keybind > action **Toggle Deafen** > record a shortcut.
2. In GD, open the mod's settings and enter the same shortcut as text, e.g. `ctrl+shift+f9`.

GD sees that key press too, so use a combo the game ignores.

## Troubleshooting

- **Nothing happens:** the setting text must match Discord's shortcut exactly, and Discord must be running. If one of GD or Discord runs as administrator and the other does not, Windows may block the simulated key press. Run both the same way.
- **"Invalid keybind" notification:** use `modifier+modifier+key`, e.g. `ctrl+alt+f8`. Write `plus` for the + key.
- **Stuck deafened after a crash:** the mod cannot undeafen if the game is force-closed. Toggle it in Discord.
