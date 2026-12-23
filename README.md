# Radioactive Level Pack (Geode mod, GD 2.2091, Geode 6.1.0)

## Build it on GitHub (nothing to install)
1. Make a new GitHub repository and upload everything in this folder, including `.github`.
2. Open the **Actions** tab and wait for "Build Geode Mod" to finish.
3. Download **Build Output** and unzip it to get the `.geode` file.

## Install
Put the `.geode` file in the `geode/mods` folder of Geometry Dash, then restart the game.

## Before you first run it
Before first use, copy `CCGameManager.dat` and `CCLocalLevels.dat` somewhere safe
(Windows: `%LOCALAPPDATA%\GeometryDash`).

## Test
1. Start the game: it should look like a fresh save.
2. Level select should show the two levels followed by "Coming Soon".
3. Completing the first two levels should unlock Cube icons 484 and 485 instead of the original main-level icons.
4. Settings > Account should use the GDPS at `https://glowhost.us/jlhihqyp/`.
5. Uninstall the mod, restart, and check that your stats and created levels are back.

The mod also copies your real save to `radioactive-real-save-backup` in the game's save folder.
Progress made with the mod stays in the `radioactive_*.dat` files.

Geometry Dash requests to the official Boomlings database are redirected to the configured GDPS. Account, level, profile, and leaderboard features require the GDPS core and its API to be reachable and configured.

To give Copperlug Elder Moderator privileges, create or locate Copperlug's account on the GDPS, then assign the Elder Moderator role in Glowhost's **Staff Control** panel. Staff roles are enforced by the server, not this client mod.
