# Changelog

## v1.1.4
- **New setting: Use Original Role Names** — turn it on in the mod settings to go back to the original 2.2081 names in the Support popups: 1 = Moderator, 2 = Elder Moderator. Off by default, which keeps the new 2.2091 names (1 = Rating Advisor, 2 = Moderator). Leaderboard Moderator is the same either way.

## v1.1.3
- **Renamed moderator roles for GD 2.2091** — "Moderator" is now "Rating Advisor", "Elder Moderator" is now "Moderator", and "Leaderboard Moderator" is unchanged. Updated the Support success popups, the Moderator Type setting description, and the about page to use the new names.

## v1.1.2
- **Fix Suggest Stars on GD 2.2091** — GD 2.209 added a separate RateStarsModLayer for the Advisor: Suggest Stars moderator popup. It did not exist in 2.2081, so the original mod never hooked it and Submit sent a real request that failed. It is now hooked, so suggesting stars shows the fake "Rating submitted!" message like the other ratings.

## v1.1.1
- **Fix fake star rating on GD 2.2091** — RateStarsLayer no longer checks the popup's child count before faking a rating. In 2.2091 the Suggest Stars popup has a different layout than in 2.2081, so the old check fell through to the real server request, which failed. Rating a level now always shows the fake "Rating submitted!" message, like the demon rating already did.

## v1.1.0
- **Ported to Geometry Dash 2.2091 / Geode v6.0.0** — updated `mod.json` (geode 6.0.0, GD 2.2091), `CMakeLists.txt` (version 1.1.0, bindings v6.0.0), and the GitHub Actions workflow (Windows, Android32, Android64, SDK v6.0.0).
- **New repository / author** — now `kaydenburris33.fakegdmod` by kaydenburris33, based on the original by BitZ / iArtie. Original code is unchanged in behaviour: fake Moderator / Elder Moderator / Leaderboard Moderator badge and fake rate / send / delete actions.
- **Platforms:** Windows, Android32, Android64.

## v1.0.3
- Original release by BitZ / iArtie for GD 2.2081 / Geode v5.5.3.
