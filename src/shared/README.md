# shared: what more than one step needs

- **In:** the files of a character, of her other outfit and of her dance, and a moment; a dance, as code or as a text; what was read of the rehearsal video
- **Out:** what is in them, or in plain words why they cannot be used; her pose at that moment, and its section, bar and beat

Nothing in here includes anything of another folder of `src/`, nor of Direct3D.

| File | What it does |
|---|---|
| `form.h` | **the form of the files, written down number by number**: what lies where, and what of it is not known yet |
| `character.c` | reads a character's file or an outfit's, and checks it; hides the parts of her default outfit that she takes off for a dance |
| `outfit.c` | puts an outfit together with the default one, with which it shares most |
| `dance_file.c` | reads the dance of one character in one outfit, or borrows that of her default outfit for one that has none |
| `clip.c` | reads what moves her in a clip or a dance |
| `reader.c` | opens a file of any of these kinds and checks that it is whole; gives out its things one after another |
| `character_inside.h` | what those share who read a character or her dance |
| `rest.c` | finds its way through what follows the clips: what is stored for swinging, looking and driving |
| `cloths.c` | checks what is stored for swinging |
| `reason.c` | says in plain words why a file cannot be used |
| `dance_open.c` | **opens a dance, whichever way `--dance` names it**: by the folder with its code, by the record beside a made dance, or by a text |
| `dance_text.h` | the one structure that holds all that a dance says, and by which every program goes |
| `dance_fill.c`, `dance_fill_moves.c`, `dance_fill_hangs.c` | put one thing after another into that structure, and refuse what cannot be, whether it came from code or from a text |
| `dance_told.c`, `dance_told.h`, `dance_asks.h` | takes what a dance in code says of itself from its library; how one thing is laid out on its way, and how all of it is asked for |
| `dance_master.h` | the words in which `the_dance.c` says all but the wishes: `section(...)`, `foot(...)`, `hangs(...)`. Only that file includes it |
| `dance_names.h` | the types of the names in a dance's `names.h`, and `WISHES(...)`, with which each file of wishes in its folder begins |
| `dance_choices.h` | the few things of which a dance chooses one, such as how far a section is accepted; for the programs and for the dance's code |
| `dance_folder.c` | where the code of a dance and its library lie, and what goes along beside a made dance |
| `dance_record.c` | the record beside a made dance: where its dances lie, and what was done to them. The programs write it, and read it back |
| `dance_compile.c` | compiles a dance's code without `build.cmd`, by what that wrote into `build\obj\code.txt` |
| `dance_text.c` | reads a dance that is a text, line by line; also the wishes that are no code yet |
| `dance_changes.c` | reads which changes that text asks for, where the owner asked for something else than the video has, and which shapes of a hand it names; what kinds there are only [`src/2_change/`](../2_change/README.md) knows |
| `dance_code.c` | opens the library of a dance or of one stretch, and takes the changes that stand in it, as if they were lines of a text |
| `dance_words.h` | the words in which such code is written: who, which part, when, and what may stand behind every wish. Only the files in `dances/` include it, and it brings the next three along |
| `dance_ways.h` | the words for ways: `about(LEFT, 14)`, `to(FRONT, 0.25)`, `wrist(BACK, 65)`, `looks(UP)`, `over(HEEL_UP, 10)` |
| `dance_hands.h` | how far fingers are bent, shapes of a hand that have a name, and where two hands meet |
| `dance_kinds.h` | the calls themselves, `turn(...)`, `place(...)` and one for every other kind, each with the options that this kind has |
| `dance_call.h` | a call as it goes from that library to the program: both sides are compiled with it |
| `text_code.c` | faces, look, sheet and clothes that stand in code: where they lie, and each call handed on as the line that it stands for, so that only the reader of each knows its rules |
| `faces_words.h`, `look_words.h`, `sheet_words.h`, `clothes_words.h`, `text_words.h` | the words in which these are written; what each says stands in the README of the step that reads it. The last is what the four have in common. Only the files in `dances/` and `outfits/` include them |
| `text_call.h` | such a call as it goes from the library to the program: both sides are compiled with it |
| `dance_hangs.c` | takes the lines of a text apart that say what hangs on a dancer, how softly, and when it sways as in a clip |
| `dance_moves.c` | takes the lines of a text apart that say what the moves are: from which key pose to which, by which lead, and what the key pose tells |
| `dance_count.c` | tells section, bar, beat and frame of a moment; finds a section by its number or name |
| `place.c` | where the project's folders and the one dance in `dances/` lie, wherever a program is started from |
| `pose.c`, `space.h` | where a character's bones are at a moment of a clip or a dance |
| `bone_name.c` | what a bone is called whoever has it |
| `earlier_form.h` | how a clip begins in a character's file of the earlier project |
| `shoulder.c` | how far a shoulder goes up with its arm in the game's clips |
| `skin.c` | chooses points of her skin, clothes, soles or face, and tells where they are in a pose |
| `clothes.c` | how far out clothes and body are round her hips, and how deep an arm is in them |
| `drawn_body.c` | the surface of her body as it is drawn, and which of its triangles are seen from outside. Which bones carry the part that is meant is for the caller to say; those of trunk and arms, and how deep an arm may be in her, stand here |
| `in_body.c` | of many places in many poses at once: which are in her body as it is drawn, and where on her each is nearest to. Asks the graphics card, or all cores |
| `both_ways.h` | places, turns, triangles and lines in doubles, by the same words for C and for the graphics card, so that both give the same to the last digit |
| `bone.h` | one type for how a bone is, `union bone_matrix`: the same bytes as twelve numbers, as three rows and as three registers; two of them combined, the way back, a point carried along; for both |
| `block_frame.h` | all bones of a dancer in one frame, and how far they are from those of another dance; for both |
| `block.c` | all bones of several dancers in all frames in one piece of memory, worked out at once by the graphics card or on all cores |
| `held_off.h` | a point of long hair and the surface it lies on: whether it is too near, and how it pushes the hair off; for C and for the graphics card |
| `weighed.h`, `weighed_pose.h`, `weighed_pulls.h`, `weighed_solve.h` | dancers who are given their weight ([`src/2_weigh/`](../2_weigh/README.md)): what is known of them, where they are, what pulls at them, and by which step the pulls become weaker; for C and for the graphics card |
| `soft_chest.c` | **a chest that gives way to her own arms**: worked out for all frames of a dance at once, and given out for any moment; and how deep an arm is still in her |
| `soft_cage.c`, `soft_drawn.c` | the cage of columns round such a chest, laid once for each outfit; and the drawn triangles that it carries |
| `soft_wrap.c`, `soft_lift.c`, `soft_points.c`, `soft_bones.c`, `soft_whose.c`, `soft_arms.c` | how that is laid: where each column begins and ends and how soft she is there; how it is lifted off all that is drawn under it; which drawn points are in it; which bones carry it; what of her is trunk, chest and arm; what of her arms presses |
| `soft_solve.c` | gives the question of all frames to the card, or answers it on all cores |
| `soft_layout.h`, `soft_at.h`, `soft_deep.h`, `soft_spread.h`, `soft_behind.h`, `soft_run.h` | how the cage is laid out, all that is known of it and of the arms, how deep each column has to go, how the skin and time spread that, where an arm shows through what is drawn, and in which order it comes; for C and for the graphics card |
| `in_floats.h` | places in floats, by the same words for C and for the graphics card |
| `card.c`, `card_asks.h` | opens the library that asks the graphics card ([`src/card/`](../card/README.md)), or says why it goes on without; what can be asked |
| `touch.h` | where the middle of a palm is, when a hand is where a line `reach` has it, and which way is out there |
| `skeleton.c` | anybody's bones in doubles, by names that are the same for everybody |
| `danced.c` | how somebody dances: all her bones in all frames in one piece, as a block has them, and where they are in the room |
| `exact.h` | places and turns in doubles |
| `keep.c` | writes a dance with a section that goes otherwise, and what lies beside it and names it: its record, or for a text that text; its faces go along |
| `result.c` | which frames are asked for, the folder of its own that a result goes into, and the files beside the dance's own |
| `anew.c` | what the steps share that work out some of a dance's section anew: takes the command, opens the dancers with their dances, and writes the dance with all that goes along |
| `free_frames.c` | which frames may be made anew, and which are accepted |
| `read_frames.c` | which frames can be carried over from the readings that the text names |
| `run.c` | starts another program without a window, and has it end if we do |
| `written_lines.c` | the lines that the programs write themselves, into a record or a text, `changed`, `changed-by`, `made` and `chest-done`: read, put in, cut or taken out |
| `before.c` | the dance as it was before some frames were changed or made anew, put back |
| `movement.c` | a movement as it is stored |
| `tracks.c` | the keys of a dance, changed in place |
| `bend.c` | a pose, and an arm or leg in it that is bent so that its end comes somewhere |
| `said_words.h` | the words by which `make.exe` knows what somebody has to be told, as the steps say them |
| `small_bone.c` | how the small bones round a joint go with it, learned from many frames |
| `solve.c` | solves many equations at once |
| `reading_file.c`, `bones.c` | read a `.reading`, and say how the outlines beside it are laid out; the skeleton that GEM-X reads: what hangs on what |
| `hands_file.c` | reads a `.hands` |
| `maps_file.c` | **what the depth and facing maps of the video say of a spot**: how far away it is and which way it looks, or that nobody knows: outside the cut, or at the end of the range |
| `seen.c` | what the AI models saw of a dancer, from a `.reading` or from the earlier files: joints, how her feet go in the picture, where she is hidden |
| `read_figure.c` | the figure of the AI model that read the dancers: how high its feet are as it stands, and what lays it on the studio's floor |
| `steady.c` | makes one reading of the three ways, by how steady each is |
| `studio.c` | the camera of the rehearsal video, and where on the studio's floor a spot of its picture is |
| `camera_moves.c` | how that camera moved, from the text file that `build\tools\camera.exe` writes; and what a reading would be if it had not |
| `view.c` | from the stage to the studio, and to its camera's picture |
| `npz.c`, `inflate.c`, `npz_out.c` | read the files of numbers in which the earlier readings, the outlines and the common scale of the depth maps are stored; and write one |
| `even.c` | takes the shaking out of a row of numbers, and does other small work on rows |
| `point_ways.c` | finds the ways that one point goes, such as a hand or a knee: from where it all but stands, turns off or turns back to where it does so next |
| `way_bow.c` | how far such a way of a joint bows, and how far it would by the shortest turn round the joint that carries it |
| `png.c` | has Windows write a picture as a `.png`, with or without what one can see through it, and read one, also one of 16 bits |
| `canvas.c` | lines, rings and words in a picture |
| `filmed.c` | has ffmpeg fetch frames of the rehearsal video beside the other work, and keeps them; gives out their colors, enlarged ones smoothly |
| `line_fit.h` | which line takes the values of a depth map into distances, and what lies in the middle of many numbers; for C and for the graphics card |
| `sheet_asks.h` | what the graphics card is given to draw dancers in many frames and from several places at once |
| `light_asks.h` | what the graphics card is given to take the grain out of the light of the ray-traced stage |
| `painted.h` | the pixels of a painted picture: how much of one a figure covers, where something is drawn, and what a change makes of it, in the smaller sizes too; for C and for the graphics card |
| `on_texture.h` | which triangles of somebody lie on a pixel of her texture; for both |
| `flaws.h` | how stairs along an edge and bands go smooth, and where in a texture there are some; for both |
| `came_back.h` | what tells, tile by tile, whether a picture that came back from somewhere still lies where it did, and has the same tones and lines; for both |
| `on_pixels.c` | asks that of all pixels of a picture: the graphics card, or all cores |
| `unpack.c` | the colors of a texture as the game packs it: BC7 and BC6H |
| `sheet_measures.h` | how a row of the reference sheet is laid out, in metres |
| `colors_file.c` | the cleaned colors of one texture as a file, tied to the texture that they were made from |
| `bytes.c` | puts a file together in memory, and writes it so that nobody sees it before it is whole |
| `in_memory.c` | what the steps of `make.exe` hand on to each other without the disk: the large files of a dance, which files are whole, how long the graphics card was asked |
| `agreed.h` | numbers that several programs go by alike: the check's limits, and what else has to be the same |
| `memory.c` | gives memory, and stops the program if there is none |
| `swing.c` | works out where hair, clothes and what dangles hang, wherever her clips leave them still |
| `vertex.h` | how vertices and stuffs lie in the file and in the graphics card's memory: both C and HLSL read it |

## How a dance is said

A dance is code: a folder in [`dances/`](../../dances/README.md) with `the_dance.c`, `names.h` and a file for each stretch of its wishes, compiled into one library. Whatever it says goes through three hands:

1. The library gives it out, one thing after another from top to bottom (`dance_told.h`, `dance_call.h`). It knows nothing of the programs, and they nothing of its words.
2. `dance_told.c` takes each, and `dance_code.c` the wishes.
3. `dance_fill.c` and those beside it put it into `struct dance_text`, or say what cannot be: with the file, the line and the call.

A wrong name, a wrong kind of thing, a number that cannot be right or an option that stands there twice, the compiler refuses. What takes the dance itself to know, such as a section that leaves a gap, is said when a program reads it. The whole list is in [`dances/README.md`](../../dances/README.md).

**What a made dance is, is data.** Beside it lies its record, `<name>.made`: by which code it was made, where its dances and its movement lie, and the lines `made`, `changed`, `changed-by` and `chest-done`. The programs write it and nobody else, and never as code. The code as it was goes along, with its library: so a result that was made last week still says what made it, and the review room shows it without a compiler. If the programs have gone on so far that they cannot take that library any more, they say so, and `build\tools\into_code.exe --compile <the folder beside the record>` makes it anew.

**What is left of the text.** `dance_text.c`, `dance_moves.c`, `dance_hangs.c` and the lines `change`, `shape` and `code` in `dance_changes.c` and `dance_code.c` read a dance that is a text. The tests write theirs so; results from before the dance was code are such texts; the wishes that are no code yet are read by them (`still_as_text`); and `wish.exe` hands on calls that are only tried by a line `code`. The record needs of all that only `dance_read_line`, which takes a line apart, and `written_lines.c`.

## The files

| Kind | What it holds | What it hangs on |
|---|---|---|
| `.character` | one character in her default outfit: bones, textures, materials, parts, face shapes, the game's clips in town, in menus, of moods and faces, and poses of the story; and settings for swinging, looking and driving | nothing |
| `.outfit` | what is different in another outfit | the character's file that it was made with |
| `.reading` | a dancer of the rehearsal video as the AI models read her: joints, turns and doubts; `reading_file.h` says how it is laid out | nothing |
| `.hands` | the dancers' hands as WiLoR read them, `hands_file.h` says how it is laid out | [`src/1_hands/`](../1_hands/README.md) |
| `.colors` | the colors of one texture of her clothes once they are cleaned, in all sizes; `colors_file.h` says how it is laid out | the texture that it was made from |
| `.dance` | what moves her, frame by frame, in one outfit. That of another outfit holds only what the default one's does not move | the character's or outfit's file that it was made for |

Each says in its first bytes which kind and which version it is, and carries a checksum. A dance knows the checksum of the file it was made for, and is refused with any other. The dance of another outfit has to be as long as that of the default outfit, but does not say which one that is: so a new try at a section changes only the `.dance` file.

The settings for swinging, looking and driving are taken over from the earlier project as they are. Nothing reads those for looking yet.

## What swings

What is stored with the dance is worked out by [`src/3_swing/`](../3_swing/README.md), softer; this is what swings live.

`swing.c` takes a character, the clips she is in and her pose, and gives back the pose with what swings in it. It knows nothing of the viewer.

- **What a clip keys stays keyed.** A bone swings only if neither it nor anything that hangs from it moves in the clip. The clips for standing and being driven key all but a few: in the default outfits only `Ctr_Wis_L_Forearm` of Lindverne is left to swing, in Moonlit 7 bones of Eldreda, 30 of Lindverne and 32 of Dracaene.
- **From clip to clip.** While one clip goes over into the next, a bone that swings in the one and is keyed in the other goes over with them, and never jumps. One that is let loose goes on from where the clip had it, as fast as it was.
- **Lines and settings.** What swings hangs in lines from node to node, each with a bone along it. The game's settings say of each how heavy it is, how much it is slowed down, how firmly it keeps the shape that the clip gives it, how far it may turn, what it is kept out of, and what it is tied to. Some of it sways by itself as well.
- **Steps.** It goes on in steps of 8 ms, whatever the picture rate, and what is seen lies between the last two. In slow motion there are fewer steps, so it is slower with her.
- **Memory.** All that is carried from step to step is one piece of memory without pointers for each character. So several cores can each have a dancer of their own, and a moment can be kept and gone on from.

## How a character is driven

- **A state** is one clip and what it is for: she stands, sets out, goes on, stops, turns back or turns on the spot; walking, running or sprinting. For each of its frames it says which feet stand.
- **A move** leads from one state into another. It says in which frames of the clip it may, what she has to be asked for, where the other clip begins, and how long the one goes over into the other. Many a move may be made in one single frame only, such as when a foot lands.
- **Both outfits** of a character have the same states, by number and name. An outfit with others is refused, as she can change while she is driven.
- What the numbers say was worked out from the files of the three; `form.h` names those that are known, and those that are not.
