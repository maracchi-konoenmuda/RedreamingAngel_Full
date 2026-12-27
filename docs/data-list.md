# The private files

What is in `data/`. The files themselves are on the owner's computer only and never in git. They were copied on 2026-12-26 from the earlier project, "12-20-2026 Sunna in C", and each copy was compared with its original by checksum. `data/checksums.txt` lists every file with its checksum and where it came from.

| Folder | Files | Size | What it is | Made by | Accepted by the owner |
|---|---|---|---|---|---|
| `1_source/` | 2 | 135 MB | the rehearsal video and the song | not ours | - |
| `2_readings/` | 157 | 544 MB | per part of the song: outlines, bodies (`.pt`) and joints of each dancer | SAM 2.1, SAM 3.1, GEM-X | no |
| `3_measures/` | 13 | 0.2 MB | camera, dancers' profiles, joint ranges, bars, notes | measured from the video and the game's clips | no |
| `4_movement/` | 23 | 374 MB | the whole dance as movement, after each step | the earlier Python tools | build 1 only, as "okayish" |
| `5_characters/` | 9 | 1402 MB | the three in both outfits, with the rough cut of the dance; the stage | the earlier extractor and tools | the game's own clips, but not how they go over into the next part |

## Good to know

- The current movement was made from the outlines of SAM 2.1. Those of SAM 3.1 are newer and not used yet.
- From 36.5 to 87 s each dancer was read three ways: as filmed, `-mirror` and `-wide`. The rest was read once.
- The movement is stored on Sunna's skeleton, hence `skeleton-of-the-movement/Sunna.character`. She is not in the dance.
- `5_characters/together.txt` is no longer read: the marks and the beginning of the dance stand in `dances/redreaming-angel.txt`.
- The characters' files still hold combat clips. They go when the dance is separated from the characters.
- Some older notes in `3_measures/notes/` are out of date where `camera.json` or `song-bars.md` says otherwise.
- Not copied: Kei's motion, the raw game data, and the characters as they were before faces and seams.
