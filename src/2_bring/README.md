# 2_bring: frames of a clip that was made elsewhere, brought into the dance

- **In:** the name of a section, or frames; the dance's text; from `data/` what it names: the three in both outfits, their dances, and the movement as it is stored. For each dancer who is meant her file of the earlier project, which holds the clip, that of her other outfit, and her `.motion` for it
- **Out:** in `data/8_carried_over/<section>, brought/` the whole dance with these frames as the clip has them, led over at both ends, and the dance's record, `<name>.made`, by which the review room shows it

      build\tools\bring.exe --clip <ending> --begins <frame> --of <dancer> <her file> <that of her other outfit> <her .motion> [--of ...] [--leave <bones>] [--chest-in-the-room] [--comes 30] [--goes 30] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Chorus 1"

It takes about 5 s, nearly all of it to read the files. It stands where otherwise `carry` does: what it leaves has a new body with the chest of before, and hair and clothes that nobody has worked out for this dance. So all that follows a carrying over follows it too:

    bring  ->  clear --chest  ->  swing  ->  clear  ->  join  ->  check

`make.exe` does not know of it, and where the bodies stay it leaves out `clear --chest`. So these are said one by one, each with what the one before made:

    build\tools\bring.exe --dance <the dance to begin with> --into build\try\a1 --clip Together_Song --begins 1944 --frames 2961-4436 --of She "<earlier>\She.character" "<earlier>\She.Moonlit.outfit" "<earlier>\She.motion" --leave "*_Chest,*_Chest_*,*_Mouth" "Chorus 1"
    build\tools\clear.exe --chest --dance build\try\a1\song.made --into build\try\a2 "Chorus 1"
    build\tools\swing.exe --dance build\try\a2\song.made --into build\try\a3 "Chorus 1"
    build\tools\clear.exe --dance build\try\a3\song.made --into build\try\a4 "Chorus 1"
    build\tools\join.exe --inside --dance build\try\a4\song.made --into build\try\a5 "Chorus 1"
    build\tools\check.exe "Chorus 1" --against <the accepted dance> --dance build\try\a5\song.made

If only what is above the hips is brought, the dance's own hips and legs stay under it, with all wishes for them. Then the wishes are laid on what was brought, and she is weighed, before the rest:

    build\tools\bring.exe --dance <the dance to begin with> --into build\try\a1 --clip Together_Song --begins 1944 --frames 2961-4436 --chest-in-the-room --of She "<earlier>\She.character" "<earlier>\She.Moonlit.outfit" "<earlier>\She.motion" --leave "*Pelvis,*Thigh*,*Calf*,*Foot*,*Toe0,*_Chest,*_Chest_*,*_Mouth" "Chorus 1"
    build\tools\change.exe --dance build\try\a1\song.made --into build\try\a2 "Chorus 1"
    build\tools\weigh.exe --dance build\try\a2\song.made --into build\try\a3 --frames 2961-4437 "Chorus 1"
    build\tools\clear.exe --chest --dance build\try\a3\song.made --into build\try\a4 --frames 2961-4437 "Chorus 1"

and on with `swing.exe` as above. `--frames` with each says more or fewer frames than the section has.

From a worktree each needs `--data` too. All of it takes about a minute for 25 s of the dance. The folders in between, 260 MB each, can go. What was said for a dance's own section stands in that section's file of wishes, in the dance's folder.

| Option | What it says |
|---|---|
| `--clip` | what the name of the clip ends in, in each of the files |
| `--begins` | which frame of the timeline the clip's first one is; so its frame `n` is brought into frame `begins + n` |
| `--of` | a dancer, her file, that of her other outfit, and her movement as it was stored for that clip; `-` for one that there is not. Who is not named stays as she is |
| `--leave` | bones that stay as they are, by their names, with commas between them and no blank; `*` is any letters, `?` is one |
| `--chest-in-the-room` | for a clip that is brought above the hips alone, with `--leave` for hips and legs: the chest is turned in the room as in the clip, whatever the hips do. Without it all is as its parent sees it, and what the hips do otherwise goes on into chest, head and arms |
| `--comes`, `--goes` | in how many frames it comes and goes, each 4 or more. Half a second was found for Chorus 1: with less a hand or a foot went faster than in either movement |

## What it takes care of

- **Where all of the clip is there its keys are taken bit by bit**, bone by bone by their names: turns, places and sizes, in both outfits; and so is the stored movement. Nothing is made smoother, and nothing is fitted: the bones have to be the very same ones.
- **The shapes of her face stay.** Faces come from the dance's `faces.c`, [`src/4_join/`](../4_join/README.md).
- **Outside of the frames all stays bit by bit**, and so do all bones that `--leave` names.
- **What hangs is best brought too**, though it is made anew afterwards: until then arms are cleared of the skirt as it lay for these arms, and not of one that swings to other steps.
- **At both ends the one movement becomes the other while both go on**, so nothing stops for it. The frames before the first and behind the last do not move. Hips, turns and hands go over evenly.
- **A foot that stands does not slide.** Each foot goes over by one step of a third of a second at most, best where it is in the air anyway in both; one that is far from the floor all the way goes over evenly. The leg bends for where the foot is, and the small bones round the knee go along. What a leg is too short for is told: `FALLS SHORT`.
- **Knees go as they do between the two.** Two who bounce at other times have their hips in the middle and their feet elsewhere, and a knee would snap straight. So the hips are as high as leaves the leg she stands on as long as lies between both movements, and low enough for both feet to be reached.
- **Some parts of the body alone.** Bones that `--leave` names keep their keys bit by bit, so hips and legs can be those of the dance and all above them the clip's. In Chorus 1 the hips of the two movements are turned 7 degrees apart on average and 24 at most. As the hips carry it, that put a hand 13 to 16 cm away from where the clip has it; with `--chest-in-the-room` 10 to 11, which is how far the hips stand apart. Each of the three joints of the back takes up a third of the difference.
- **What does not fit is refused**, with the reason: bones with other names, or that hang or are built otherwise; a clip that is not there, or that has not all of these frames; something that goes its own way in the other outfit and has no movement of its own in the dance; a movement of other bones; frames that are accepted.
- **What was done to these frames before is gone**, so the record that comes out has no line `changed`, `made` or `chest-done` about them. The wishes in the dance's code stay, and `change.exe` or `make.exe` would lay them on the clip.

It has no part on the graphics card: the keys are copied, and the two ways together are 60 frames of six dances, 0.1 s of work.

| File | What it does |
|---|---|
| `bring.c` | the program |
| `brought.c` | one dancer in one outfit: whether the clip fits, and her keys |
| `in_the_room.c` | bends her back so that her chest is turned in the room as in the clip, on the hips of the dance |
| `way.c` | leads her from one movement into the other and back |

The earlier project's files are read by [`src/0_separate/earlier.c`](../0_separate/README.md), the figure on whose skeleton a movement is stored by [`src/2_carry/stored.c`](../2_carry/README.md), and bodies, small bones and feet are seen as [`src/2_change/`](../2_change/README.md) sees them.
