# The private files

What is in `data/`. The files themselves are on the owner's computer only and never in git. Those in the folders 1 to 5 were copied on 2026-12-26, and folder 9 with `4_movement/faces-of-kei/` on 2026-12-27, from the earlier project, "12-20-2026 Sunna in C", and each copy was compared with its original by checksum. `data/checksums.txt` lists each of them with its checksum and where it came from.

| Folder | Files | Size | What it is | Made by | Accepted by the owner |
|---|---|---|---|---|---|
| `1_source/` | 2 | 135 MB | the rehearsal video and the song | not ours | - |
| `2_readings/` | 157 | 544 MB | per part of the song: outlines, bodies (`.pt`) and joints of each dancer | SAM 2.1, SAM 3.1, GEM-X | no |
| `3_measures/` | 15 | 0.4 MB | camera, dancers' profiles, joint ranges, bars, notes; `camera-moves.txt`, how the camera moved; `where-the-feet-point.csv`, whether each foot of the dancers points to the front or the side, for every stand from Build 1 to Post-chorus 1 | measured from the video and the game's clips; how it moved, by `build\tools\camera.exe` ([`src/1_camera/`](../src/1_camera/README.md)); where the feet point, marked on the shoes in enlarged pictures | no |
| `4_movement/` | 26 | 401 MB | the whole dance as movement, after each step; in `faces-of-kei/`, 3 files, Kei's motion of the choruses, of which only the five shapes for the words are read, by `build\tools\join.exe` | the earlier Python tools | build 1 only, as "okayish" |
| `5_characters/` | 9 | 1402 MB | the three in both outfits, with the rough cut of the dance; the stage | the earlier extractor and tools | the game's own clips, but not how they go over into the next part |
| `6_characters_and_dance/` | 13 | 886 MB | the three in both outfits without the clips of combat, but with the seven poses of the story, which were marked as such; their dance, a file for each outfit; `clips-that-are-gone.txt`, the list of what went | `build\tools\separate.exe` from `5_characters/`, [as below](#how-6_characters_and_dance-was-made) | yes: the dance as before, and which clips went |
| `7_read_again/` | grows | some 40 MB for each section | sections of the video read again: bodies of the three as `.reading`, outlines, doubts, and all laid over the video; `who-is-who.txt`, two places on each dancer at some moments; `models.txt`, where the AI models lie | `build\tools\read.exe "<section>"`, with SAM 3.1 and GEM-X ([`src/1_read/`](../src/1_read/README.md)); the lines of `who-is-who.txt` are those of the earlier project, and six moments more for Build 2 and Post-chorus 2 | no |
| `7_read_again/*.hands` | 1 | 12 MB | all six hands of the rehearsal video, frames 2560 to 5210, 21 joints of each, in up to three sizes; `hands-model.txt` beside it says where the model lies | `build\tools\hands.exe 2560-5210`, with WiLoR ([`src/1_hands/`](../src/1_hands/README.md)) | no |
| `7_read_again/maps.txt` | 1 | 1 KB | says where the maps lie, on the owner's second drive: a depth map and a facing map of every second frame of the rehearsal video, 0 to 11444, 5723 of each, some 6 GB; the common scale of the depth maps; and a video of both beside the rehearsal | Marigold V2, [as below](#the-depth-and-facing-maps); to be made again by `build\tools\maps.exe` ([`src/1_maps/`](../src/1_maps/README.md)) | the owner asked for them; what each use is worth comes out in #28 |
| `8_carried_over/` | grows | some 260 MB for each section | the whole dance with a section carried over from the video: the movement as it is stored, the dances of the three in both outfits, and a dance's text that names them, for `--dance` | `build\tools\carry.exe "<section>"` from `7_read_again/`, `6_characters_and_dance/` and `4_movement/3_shoes_on_floor/` ([`src/2_carry/`](../src/2_carry/README.md)). Build 1 is the first. `<section>, changed` is the same with the lines `change` of the dance's text carried out, by `build\tools\change.exe "<section>"` ([`src/2_change/`](../src/2_change/README.md)); `<section>, cleared` is the same with the arms out of the clothes, by `build\tools\clear.exe "<section>"`, and with `--chest` the chest going along ([`src/3_clear/`](../src/3_clear/README.md)); `<section>, swung` the same with hair and clothes going by the new movement, by `build\tools\swing.exe "<section>"` ([`src/3_swing/`](../src/3_swing/README.md)); `<section>, joined` the same joined with what is around it, and with faces, by `build\tools\join.exe "<section>"` ([`src/4_join/`](../src/4_join/README.md)). `<section>, made anew` is what all of these steps make one after another, by `build\tools\make.exe "<section>"`, and `made anew` the whole dance ([`src/8_make/`](../src/8_make/README.md)); `<section>, made anew, before the changes` is the dance that its changes are worked out from again, and `<section>, made anew, read again` the reading that `--read` made | `Build 1`, carried over: no, it is to be looked at. `Intro and Verse 1, made anew`, bars 1 to 24 of #23, #24 and #25, made in one stretch, frames 0 to 2262, and the same `before the changes`: no, the owner has not seen it yet. Of the other kinds none is there yet: `changed`, `cleared`, `swung`, `joined` |
| `9_before_faces_and_joins/` | 6 | 166 MB | the dances of the three in both outfits as they were before they had faces and before their sections were joined. `build\tools\join.exe` takes from it the eyes of Eldreda and Dracaene in the choruses and the faces of the game's clip in the drops | `build\tools\separate.exe` from the earlier Python tools' characters before faces and joins | - |
| `10_research/` | grows | 38 MB, and 7 GB of the models | what was looked up, measured and tried before a decision, a folder for each day. `2026-12-27/` is behind ADR 0005: notes of eight researchers and what was checked of them, the golden standard measured for all three, hands of the dancers at each beat, and two films of the trial with the lost snap. `2026-12-28/filling/`, some 7 GB of it the two models themselves, is the trial of #59: moves of Drop 1 hidden and filled again, [by this rule](filling-hidden-movement.md), and where in the whole dance somebody is hidden; `what is installed.md` there says how the models are deleted | researchers, and small scripts beside the notes; no program reads it | - |
| `11_clean_colors/` | 10 | 278 MB | the colors of ten textures of the three's clothes without the stairs along their edges, in all sizes, a `.colors` file each; the game's own stay in the characters' files | `build\tools\clean.exe --into data\11_clean_colors` from `6_characters_and_dance/`, by the text that is [`dances/redreaming-angel/look.c`](../dances/redreaming-angel/look.c) now | yes, 2026-12-28 |
| `12_without_the_cape/` | 6 | 166 MB | the dance before the Intro and Verse 1 were made anew, a file for each of the three in both outfits. Five are copies of those in `6_characters_and_dance/`; in Eldreda's for her default outfit only her long hair differs, in the whole dance: it lay on the cape that she dances without now, and falls on her back | `build\tools\swing.exe`, [as below](#how-the-hair-in-12_without_the_cape-was-made) | yes, 2026-12-28 |
| `13_black_clothes/` | 11 | 229 MB | black clothes for Eldreda, a further outfit: `Eldreda.Black.outfit`, which the viewer reads; and what it is made of, the mod "Sunbringer" by rean.cg, https://gamebanana.com/mods/745890: the whole of it as it was loaded down, `sunbringer_10_58bef.rar`, and in `Sunbringer_1.0/` only nine files of it: the eight for the body, and `new_Sun.ini`. That names more, such as the cape and second colors, which are in the `.rar` alone. CC BY-NC-ND 4.0: for private use, and neither the mod nor what is made of it is ever passed on | the mod: rean.cg; the outfit: `build\tools\dress.exe outfits\eldreda-black` from the mod and `6_characters_and_dance/Eldreda.character` ([`src/0_dress/`](../src/0_dress/README.md)) | the owner accepted how she looks in it on 28 December 2026: "Looks good!" |
| `14_intro_and_verse_1/` | 9 | 261 MB | the dance before Pre-chorus 1 was made anew, a file for each of the three in both outfits, and the movement as it is stored, one `.motion` for each: the Intro and Verse 1, and the 41 frames after them, 0 to 2262 in all, made anew by the rehearsal video. Up to frame 2591, the end of Pre-chorus 1, it goes over into the dance as it was; from there on it is that of `12_without_the_cape/`, bit by bit | `build\tools\make.exe`, [as below](#how-14_intro_and_verse_1-was-made) | yes, 2026-12-29: frames 0 to 2262, in the default outfit. The timeline says so of the three sections, which end at 2221 |
| `15_pre_chorus_1/` | 9 | 261 MB | the dance before the lunge of Verse 1 was mended, a file for each of the three in both outfits, and the movement as it is stored, one `.motion` for each, the same as in folder 14. Frames 2196 to 2960 are made anew: feet and legs from 2196 on, Pre-chorus 1 as a whole, 2222 to 2591, and Build 1 after it as far as the lines for Pre-chorus 1 reach into it, 2840; the rest is that of `14_intro_and_verse_1/` | `build\tools\make.exe`, [as below](#how-15_pre_chorus_1-was-made) | yes, 2026-12-29: frames 2196 to 2591, in the default outfit. The timeline says so of Pre-chorus 1 |
| `16_lunge_in_verse_1/` | 9 | 261 MB | the dance before Build 1 was made anew, a file for each of the three in both outfits, and the movement as it is stored, one `.motion` for each, the same as in folder 14. Only Eldreda and Lindverne differ from `15_pre_chorus_1/`, and only in frames 1950 to 2054: Lindverne's left foot is no longer bent further than an ankle goes, and Eldreda's knees are closer together | `build\tools\make.exe`, [as below](#how-16_lunge_in_verse_1-was-made) | yes, 2026-12-29, in the default outfit |
| `17_build_1_to_post_chorus_1/` | 11 | 261 MB | the dance with Build 1, Chorus 1 and Post-chorus 1 made anew by the rehearsal video, for the owner to tune further: a file for each of the three in both outfits, the movement as it is stored, one `.motion` for each, and the dance's text and faces to play it with `--dance`. Frames 2592 to 5175 are new, and Chorus 2 with them, 8499 to 9606, which repeats Chorus 1; the rest is that of `16_lunge_in_verse_1/`, bit by bit | `build\tools\make.exe`, [as below](#how-17_build_1_to_post_chorus_1-was-made) | not accepted yet: of a version before it the owner said on 30 December 2026 "it looks good already. Just smaller details need to be fixed", and had it merged to tune it |
| `18_before_build_1/` | 22 | 260 MB | what Build 1 is made from: the dance before it, a file for each of the three in both outfits, and in `tables/` 16 texts of numbers that lines `change` of the dance's text name. It is that of `16_lunge_in_verse_1/`, but in frames 2317 to 2399 Eldreda's left arm goes smoothly. The tables: how each arm goes from Pre-chorus 1 to Build 1 (`scoop-`), and in Build 1 by its own dancer (`arms-`), how heads tilt (`tilts-`), and where Dracaene's hips and feet are in her turn (`footwork-`) | `build\tools\make.exe`; the tables: small scripts beside the work, from the body estimate and the depth maps of the rehearsal video, [as below](#how-18_before_build_1-was-made) | Eldreda's arm yes, 31 December 2026: "pre-chorus 1 is reviewed. good" |
| `19_build_1_by_the_dancers/` | 11 | 261 MB | the dance with Build 1 made anew after the owner's words, and Chorus 1 and Post-chorus 1 for the owner to tune further. With text and faces from before it was accepted, to play it by `--dance`; the same kinds of files as in folder 17. New against folder 17 are Eldreda's arm in 2317 to 2399 and frames 2538 to 3060. After that the same lines are carried out anew: hair swings on from there, and arms and legs differ little, most in Eldreda's right thigh, by up to 18 degrees from 3604 to 3698 | `build\tools\make.exe`, [as below](#how-19_build_1_by_the_dancers-was-made) | yes, 2026-12-31: Build 1, frames 2592 to 2960, in the default outfit, with the way to the cheeks before it, from 2538 on. The timeline says so. Chorus 1 and Post-chorus 1 not yet |
| `16_stage/` | 35 | 35 MB | the concert hall that F8 shows: 11 parts of the game's stage as `.obj`; `rig.json`, where the game has its lamps, speakers and audience; 22 textures, and the cover for the big screen, `Activity_LivehouseRhythm_Cover_9.png` | copied on 2026-12-29 from the trial "12-29-2026 MMD Stage" and compared; that had taken them out of the game's files | the hall as nine pictures of that trial show it, 2026-12-29 |
| `20_chorus_1/` | 18 | 160 KB | tables for arms in Chorus 1, which the dance's text reads by `through`: `tables/crossing-*` for both arms where the wrists cross, 3174 to 3260, and `tables/waist-*` for the left fist on the side of the waist, `-1` from 2918 to 3048, `-2` from 3108 to 3174, `-3` from 3664 to 3770, and `-early` for the same fist in Build 1, 2844 to 2952 | throw-away scripts, [as below](#how-20_chorus_1-was-made) | not accepted yet: made after the owner's words of 31 December 2026 |
| `22_lindverne_in_verse_1/` | 3 | 20 KB | tables for both arms of Lindverne, 1214 to 1310, as they open wide in Verse 1, read by `through`, and for how far her head tilts beside what it did, 1462 to 1650, read by `tilts` | a throw-away script, [as below](#how-22_lindverne_in_verse_1-was-made) | not accepted yet: made after the owner's words of 1 January 2027 |
| `23_left_elbow_in_build_1/` | 2 | 9 KB | tables for the left arms of Dracaene, 2812 to 2846, and Lindverne, 2815 to 2846, which stay stretched in Build 1 until each settles, read by `through` | throw-away scripts, [as below](#how-23_left_elbow_in_build_1-was-made) | not accepted yet: made after the owner's words of 1 January 2027 |
| `24_hops_in_chorus_1/` | 9 | 263 MB | the dance with all wishes of `dances/redreaming-angel/` in it but that of Chorus 2: a file for each of the three in both outfits, and the movement as it is stored, one `.motion` for each. The dance before the one that is played now. New against folder 19 are Lindverne's arms and head in Verse 1, the left arms and fists and the hair beside them in Build 1, and Chorus 1, 2961 to 4437, with its hops | the programs, [as below](#how-24_hops_in_chorus_1-was-made) | the hops, 2027-01-01: "now it looks good! Finally! let's merge". Chorus 1 as a whole is still open (#28) |
| `25_feet_that_land/` | 9 | 263 MB | the same dance, with the same files. **The viewer plays this dance** where it is given no other. New against folder 24 are Dracaene's legs in Verse 1, 900 to 1096, and in Chorus 1 hips and legs of all three in bars 41 and 42, 3656 to 3888, Lindverne's arms at 3184 to 3234, and feet that touch the floor where they hung over it, 3470 to 3606 and 4208 to 4400 | the programs, [as below](#how-25_feet_that_land-was-made) | not accepted yet: made after the owner's words of 1 January 2027 |

## Good to know

- The current movement was made from the outlines of SAM 2.1. Those of SAM 3.1 are newer and not used yet.
- From 36.5 to 87 s each dancer was read three ways: as filmed, `-mirror` and `-wide`. The rest was read once.
- Of `2_readings/`, four have all three ways: `pre-chorus-1-and-build-1` begins at 36.5 s, `chorus-1-one` at 47.5, `chorus-1-two` at 60.5 and `chorus-1-three` at 73.5. Their outlines are in the order Dracaene, Lindverne, Eldreda.
- The movement is stored on Sunna's skeleton, hence `skeleton-of-the-movement/Sunna.character`. She is not in the dance.
- `5_characters/together.txt` is no longer read: the marks and the beginning of the dance stand in `dances/redreaming-angel/the_dance.c`.
- The viewer reads the characters from `6_characters_and_dance/`, Eldreda's black clothes from `13_black_clothes/`, and their dance from `25_feet_that_land/`. The dances in the folders 24, 19, 18, 16, 15, 14, 12 and 6 are the ones before, for going back. Their earlier files in `5_characters/`, with dance and combat still in them, are kept: `build\tools\clear.exe --chest` learns from all clips in those of Eldreda and Lindverne, combat too, how far a chest goes.
- Some older notes in `3_measures/notes/` are out of date where `camera.json` or `song-bars.md` says otherwise.
- Not copied: the raw game data, and of Kei's motion all but the three files in `4_movement/faces-of-kei/`.
- `5_characters/` has to stay: besides `clear.exe --chest`, `build\tools\join.exe` takes from Eldreda's file there one face that comes from a clip of combat.

## The depth and facing maps

What they are trusted with: [ADR 0013](adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md). A program asks them by [`src/shared/maps_file.h`](../src/shared/maps_file.h), which reads where they are from `maps.txt`. Each is a `.png` of 1920x1080, named by its frame, with every spot at its own pixel of the video; time is frame / 60 s. Outside a cut round the dancers it is black. Frame 11444 is black in the video too.

- **Depth map**, 16 bit: 0 is nothing, else `v = (value - 1) / 65534 * 3 - 1.5`, larger is farther. With `a` and `b` of that frame from `level.npz`, `exp(a * v + b)` is the distance straight ahead from the camera in metres of the stage; divided by 1.262, in those of the studio.
- **Facing map**, 8 bit: `value / 127.5 - 1` for red, green and blue is the direction to the right of the picture, up, and towards the camera.

They were made on 30 and 31 December 2026 by Marigold V2 (Apache 2.0) on Qwen-Image-Edit-2509 in 4 bits, one step, seed 2025, in two stretches, by small scripts that [`src/1_maps/`](../src/1_maps/README.md) has taken the place of:

    .\build\tools\maps.exe depth  --model <model> --outlines <outlines> --into <maps> 2264-11444
    .\build\tools\maps.exe facing --model <model> --outlines <outlines> --into <maps> 2264-11444
    .\build\tools\maps.exe depth  --model <model> --outlines <outlines> --into <maps> 0-2262
    .\build\tools\maps.exe facing --model <model> --outlines <outlines> --into <maps> 0-2262
    .\build\tools\maps.exe scale  --depth <maps>\depth --outlines <outlines> --into <maps>\level.npz 0-11444

`<model>` is the folder of Marigold V2, and `<outlines>` that of the outlines that SAM 2.1 drew for it, both on the owner's second drive. Measured on 31 December 2026:

- **The same maps.** Nineteen test maps, 14 depth maps and 5 facing maps from all over the song, came out byte for byte as they lie there. One more did not: 223 facing maps, every second frame from 1818 to 2262, were made by the last of the runs, when the processor decoded the video and not the card, which gives slightly other colors. This program gives others there: in the one that was tried, 2000, 84 % of the pixels of the cut are other, by 1.4 of 255 levels on average.
- **The scale that lies there** was made by the script before. That took the outlines for wider than they are, so that part of the dancers counted as room, and had the camera slip ten frames too early. `maps.exe scale` does neither. Both scales agree to 0.23 % in the median, and in the middle of the range to 0.5 % in 94 of 100 frames; at the near end only in 69 of 100. From 5868 to 5876 the older one is off by about 5 % at the floor, and the new one by less than 1.1 %.

## How `6_characters_and_dance/` was made

In PowerShell, in the project's folder, after `.\build.cmd`. It can be run again: it gives the same files, and writes over none.

    $from = "data\5_characters"
    .\build\tools\separate.exe --dance _Together_ReDreamingAngel --keep _S3CH04_ --into data\6_characters_and_dance `
        $from\Eldreda.character $from\Eldreda.Moonlit.outfit `
        $from\Lindverne.form $from\Lindverne.Moonlit.outfit `
        $from\Dracaene.form $from\Dracaene.Moonlit.outfit

What goes and what stays, and how it is checked: [`src/0_separate/`](../src/0_separate/README.md). The form of the files: [`src/shared/form.h`](../src/shared/form.h).

## How the hair in `12_without_the_cape/` was made

    .\build\tools\swing.exe --dancer Eldreda --frames 1-11443 --dance hair.txt --into build\try\hair "Intro"

`hair.txt` was the dance's text with its line `takes-off`, in which all dances were still those in `6_characters_and_dance/`, and of Eldreda's lines `hangs` and `turns-with` only the two `on-her` were left, so that nothing but her long hair is worked out again. The program wants the name of a section, though the frames say which. Only `Eldreda.dance` was taken from what came out, as the hair of Moonlit was to stay as it is.

## How `14_intro_and_verse_1/` was made

    .\build\tools\make.exe --dance before.txt --into build\try\soft-merged Intro

`before.txt` was the dance's text as the commit "Merge: Bring the finished soft chest into the timed bones (#83)" has it: the first three sections open, the dances still those in `12_without_the_cape/`, the movement that in `4_movement/3_shoes_on_floor/`, and as lines `change` also the 31 that stand behind `# done:` now. The three sections and Pre-chorus 1 are made in one stretch, as lines tie them together. The six `.dance` and three `.motion` that came out are copied as they are.

## How `15_pre_chorus_1/` was made

    .\build\tools\make.exe --dance before.txt --into build\try\m-faces "Pre-chorus 1"

`before.txt` was the dance's text as the commit "Dance: Bring Lindverne's knees and feet closer together (#26)" has it, with its text of faces, `before.faces`, beside it: without that the faces stay as they were, and `make.exe` says so. Pre-chorus 1 is still open there, as are frames 2196 to 2221 by a line `open-again`, the dances are those in `14_intro_and_verse_1/`, and the 29 lines that reach past frame 2591 are lines `change`, which stand behind `# done:` now. Pre-chorus 1 and Build 1 are made in one stretch, as lines tie them together. The six `.dance` and three `.motion` that came out are copied as they are.

## How `16_lunge_in_verse_1/` was made

    .\build\tools\make.exe --dance before.txt --into build\try\m-lunge "Verse 1, second half"

`before.txt` was the dance's text as the commit "Dance: Turn Eldreda's knee in only once her foot has landed (#94)" has it, with its text of faces, `before.faces`, beside it. Frames 1950 to 2054 are open there by a line `open-again`; a line `better-than-read` has their bodies stay as accepted, or they would be carried over from the reading again; the dances are those in `15_pre_chorus_1/`; and the 61 older lines that touch these frames stand behind `# done:`, as that dance has them in it. Dracaene's three files are copies of those in folder 15, as nothing was to change for her. The others are copied as they came out.

## How `17_build_1_to_post_chorus_1/` was made

The commands here and below are of the time when a dance was a text ([ADR 0015](adr/0015-a-dance-is-code-and-its-bones-are-one-block.md)). `git show <commit>:dances/redreaming-angel.txt` brings the text back, and `.faces` that of its faces.

    .\build\tools\make.exe --dance dances\redreaming-angel.txt --into build\try\m-three "Build 1"
    .\build\tools\make.exe --dance build\try\m-three\redreaming-angel.txt --into build\try\m-four "Chorus 2"

The dance's text is that of the commit "Merge: Raise Eldreda's hands, lift Lindverne's chin and body (#29)", with its text of faces beside it. Build 1, Chorus 1 and Post-chorus 1 are made in one stretch, as lines tie them together, from the dance in `16_lunge_in_verse_1/`. Chorus 2 takes what Chorus 1 shows in the dance that is given, so it needs that second run, on top of the first. The six `.dance` and three `.motion` of the second run are copied as they came out. The text beside them is the dance's own, but its lines `movement`, `dance` and `outfit-dance` name this folder: it is there to play the dance, `build\RedreamingAngel.exe --dance data\17_build_1_to_post_chorus_1\redreaming-angel.txt`, and not to make it further.

## How `18_before_build_1/` was made

The six dances are put together from two: up to frame 2591 from a run of `build\tools\make.exe ... "Pre-chorus 1"` with the 12 lines that smooth Eldreda's left arm in 2317 to 2399, open there by `open-again 2316-2399` and `better-than-read 2316-2399`, and from 2592 on from `16_lunge_in_verse_1/`, bit by bit. Those lines stand behind `# done:` in the dance's text, as this dance has them in it. The movement is still that of folder 16.

The tables hold what the dancers' arms do in the body estimate, `7_read_again/`, each one's by her own dancer. Where the owner asked for something else, that stands in them: both arms alike at 2799, the way over the head that ends in a finger pointing up, and an arm that goes round a skirt. A table is never altered in place: what is made from it would not be made again. It gets a new name.

## How `19_build_1_by_the_dancers/` was made

    .\build\tools\make.exe --dance dances\redreaming-angel.txt --into build\try\m-one "Pre-chorus 1"
    .\build\tools\make.exe --dance build\try\m-one\redreaming-angel.txt --into build\try\m-two "Chorus 2"

The dance's text is that of the commit "Dance: Take Build 1 from each one's own dancer (#27)", with its text of faces beside it. The end of Pre-chorus 1, 2538 to 2591, is open there by a line `open-again`, so that the way to the cheeks begins in time, and all up to Post-chorus 1 is made in one stretch. The second run and the text beside the dances are as with folder 17: `build\RedreamingAngel.exe --dance data\19_build_1_by_the_dancers\redreaming-angel.txt`.

## How `20_chorus_1/` was made

Each row is the way of the upper arm, the forearm, the fingers and the back of the hand in one frame. The scripts were not kept: a table is changed by making it anew.

- `crossing-*`: the ways of the arms relative to the chest as the earlier viewer has them, song 52.85 to 53.98 s, moved by a few centimeters for each one's body and gloves. Lindverne's from 3202 to 3222 go by key poses after her own dancer instead: the right wrist comes down over the left one and presses it. No hand is in the other arm by the drawn meshes, measured in the default outfits.
- `waist-*`: the place of fist and elbow as the waist sees them in the earlier viewer, held there, with one curve in and one out. They go by the dance as it stood when they were made: change what is above their lines in the text, and `build\tools\weigh.exe --measure` tells whether a hand dips into a body.

## How `22_lindverne_in_verse_1/` was made

Rows as in `20_chorus_1/`. Key poses were set by eye as ways of upper arm, forearm, fingers and back of the hand beside her chest, with one smooth curve through them; at both ends they go over into the arms as the dance had them. They go by how her chest turns: change what is above their lines in the text, and they have to be made anew. The table of the head has a frame and degrees a row, and was fitted until the head stood at the tilts that were set by eye: 1 to 2 degrees on beats 2 and 4, and 18 on beats 1 and 3. The scripts were not kept.

## How `23_left_elbow_in_build_1/` was made

Rows as in `20_chorus_1/`. The arm goes in one even turn from where it is at the first frame to where it is at the last, as one piece with her chest, and the elbow is held at 165 degrees and more; the hand turns as it did. They go by how her chest turns, as those in `22_lindverne_in_verse_1/` do. The scripts were not kept.

## How `24_hops_in_chorus_1/` was made

Step by step from folder 19, as the owner spoke about one thing after the other. The steps of Chorus 1, with the program of each, stand at the end of `dances/redreaming-angel/7_chorus_1_once_more.c`; those of Verse 1 and Build 1 are the wishes of 1 January 2027 in `10_lindverne_on_cue.c` and `3_build_1.c`, each laid on the finished dance, with hair and clothes swung anew beside it. The results in between were not kept. So nobody makes this folder again at one go: what is to go otherwise is laid on it by new wishes.

## How `25_feet_that_land/` was made

From folder 24, by eighteen wishes: the last block of `dances/redreaming-angel/7_chorus_1_once_more.c` and the last one of `9_no_knee_snaps.c`, in one run of `change.exe`. Which cloth and hair were swung anew after it, and where arms were cleared and borders joined, stands at the end of `7_chorus_1_once_more.c`. All else is folder 24 to the last bit.
