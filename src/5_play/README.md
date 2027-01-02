# 5_play: the review room

- **In:** the dance's text from `dances/`, the files of the three, of their Moonlit outfits and of their dance in both, of a further outfit that has none, the song, the rehearsal video and the files of the ray-traced stage from `data/` (of the other private files only whether they are there), keys and mouse
- **Out:** the window and the song; in a hidden run, text and pictures

The moment of the song that is heard is the one clock. `song.c` asks the sound card for it once for each picture, and once more if the picture had to wait for the rehearsal video after a jump. In the dance the pose of each of the three follows from it alone: nothing is counted from picture to picture, so dance and song cannot drift apart. Only who is [driven](#driving) goes on from step to step, and so does what swings live. Without sound, a timer goes on from that moment; in slow motion too, as the song is silent then.

A repeated section is handed to the sound card on and on, its beginning right after its end. So the song has no gap there, and the moment that is heard goes back by itself.

The rehearsal video follows from the same moment; [more on it below](#the-rehearsal-video).

All Direct3D 12 calls of the project stay in this folder ([ADR 0001](../../docs/adr/0001-direct3d-12-on-windows-first.md)).

What reads a character's files, works out her pose and reads the dance's text lies in [`src/shared/`](../shared/README.md), as other steps need it too.

| File | What it does |
|---|---|
| `main.c` | opens the window and runs picture after picture, shown or hidden |
| `controls.c` | holds the table of all keys, does what each is for, and what the mouse does; keeps the camera |
| `keys.c` | does what the table says a key is for, and shows it as a list |
| `camera.c`, `camera.hlsli` | the free camera, 9.5 m before the stage as it starts, with a lens of 45 mm before a picture 24 mm high; the lens can be changed from 14 to 200 mm; also says which way the stage lies |
| `dance.c` | has the dancers stand on their marks and dance, in the outfit each wears, by the moment of the song; goes to another moment, section or frame, slows down and repeats |
| `dancer.c` | one dancer in each of her outfits: takes her pose from the dance, from standing or from being driven, and has swing on her what her dance or her clips leave still |
| `drive.c` | one dancer driven over the stage: goes from state to state as the game does, and takes her along by their clips |
| `feet.c` | keeps a planted foot where it is, and bends her legs for it |
| `song.c` | reads and plays the song, and keeps the moment of it |
| `speaker.c` | hands sound to Windows and says what is heard; also the made-up sound card |
| `video_file.c` | decodes the rehearsal video on a thread of its own, and keeps the frames around the one that is shown; knows nothing of Direct3D |
| `video.c`, `video.hlsl` | which frame of the video belongs to the moment, and draws it; knows nothing of how it is decoded |
| `areas.c` | where in the window the video and the dance lie |
| `picture.c` | the list of all steps that make a picture, in order, each with what it reads and what it writes |
| `figure.c`, `figure.hlsl`, `figure.hlsli` | draws the characters, one layer for each step that asks for it: their shadows, how far away they are, faces, eyes, bangs, the other colors, outlines, and what lies over them |
| `figure_paint.c`, `figure_inside.h` | what the characters are painted with on the graphics card: their materials and textures, with the game's own colors and with the cleaned ones; and what a character is there, for all files that draw her |
| `pose.hlsli`, `unit.hlsli` | puts a vertex where her joints have it, by one sum for both stages |
| `drawn.hlsli` | the drawn look as formulas, by which both stages go: light in steps, matcaps, metal, shine, the light along the edges, what bangs let through, and the color of outlines |
| `drawn_face.hlsli` | the same of faces and eyes: a map says where the light goes as the head turns; the line and the bright spot of the nose; where the hair's shadow falls |
| `outline.hlsli` | the outline as formulas for both stages: how wide it is, and where each vertex goes for it |
| `chests.c` | works out beside the picture how the dancers' chests give way to their arms, in every outfit; [more on it below](#chests-that-give-way) |
| `cheek.c` | has a cheek give way to the tip of an index finger that is in it: the skin lies round the fingertip, and swells a little beside it |
| `dent.c` | lays the points of a chest and of the clothes on it as that says, and which way they face |
| `shadow.hlsl`, `shadow.hlsli` | how far everything is from the light, and so where the light does not reach |
| `disc.hlsli` | places spread evenly over a disc, for the soft edges of shadows and of the hair's shade on a face |
| `hall.c` | the ray-traced stage beside the plain floor: which of the two is seen, reading it at the first F8, and why there is none; [more on it below](#the-ray-traced-stage) |
| `hall_set.c`, `hall_list.h` | puts the hall together: which part stands where, what it is made of, which picture lies on which screen |
| `hall_people.c`, `hall_chance.c`, `hall_shapes.c` | who stands in the hall, where, and with which color of light stick; by the same chance as in the accepted design; and the simple shapes that they are made of |
| `hall_crowd.c` | moves the crowd to the beat, by the moment of the song alone |
| `hall_part.c`, `hall_text.c` | reads one part of the set, an `.obj`, and turns it into the dance's axes |
| `hall_rig.c` | reads where the game has the lamps, speakers and audience of its stage, and turns them too |
| `hall_lamps.c` | puts up all lamps: the game's, and ours |
| `hall_pictures.c` | reads the hall's textures, and makes their smaller sizes |
| `hall_draw.c` | has the graphics card draw the hall, says what a picture takes from those before it, and gathers samples while nothing changes |
| `hall_dancers.c`, `hall_place.hlsl` | puts the dancers on the ray-traced stage: finishes the vertices of all of them for a picture, and has the card sort them for rays |
| `hall_dancers.hlsli` | what a ray sees of a dancer's body, hair and clothes: the drawn look, and what is different there from the plain floor |
| `hall_face.hlsli` | the same of her face with the hair's shade on it, her eyes, both seen through her bangs, what is laid over her, and her outline |
| `hall_dancers_layout.h` | what C hands to the shaders of the dancers. Both read it |
| `hall_reach.hlsl` | finds out once how much light each lamp brings into which part of the hall |
| `hall_light.hlsli` | the ways of the light along one way from the eye; with `hall.hlsli`, which holds chance and rays, `hall_surface.hlsli`, what surfaces do with light, and `hall_haze.hlsli`, how the beams are seen |
| `hall_trace.hlsl` | that light for each pixel, as our own cleaning takes it |
| `hall_handed.hlsl` | the same as DLSS takes it, and beside it what tells DLSS what is seen there |
| `gpu_dlss.c` | NVIDIA DLSS: starts it, gives it the pictures that it asks for, and says why it cannot be used; without NVIDIA's kit there is none; [more on it below](#cleaned-by-nvidia-dlss) |
| `hall_motion.hlsli` | where that which a ray has met was in the picture before |
| `hall_grain.c` | has CUDA take the grain out of the light, between two steps of Direct3D; how it does that is in [`src/card/light.cu`](../card/README.md) |
| `hall_finish.hlsl` | from light to a picture: its glow, and the colors of the screen |
| `hall_layout.h` | what C hands to the shaders of the hall. Both read it |
| `glow.c`, `glow.hlsl` | spreads the light of what glows over the air around it |
| `look.hlsl` | the drawn look of bodies, hair and clothes, and the outlines |
| `face.hlsl` | the drawn look of faces and eyes on the plain floor, by `drawn_face.hlsli`, and the shadow of the hair on them |
| `look.hlsli` | what `look.hlsl` and `face.hlsl` share: `drawn.hlsli`, `outline.hlsli`, and a corner of an outline |
| `head.c` | which way a head looks |
| `layout.h` | how bones, materials, the camera, panels and marks lie in memory. C and HLSL both read it, and `vertex.h` of `src/shared/`, which it includes |
| `floor.c`, `floor.hlsl` | the floor and its dots; from below only the dots |
| `marks.c`, `marks.hlsl` | tells where everything is: the numbers, the center line, the front edge and the back wall. They are drawn before the dancers, and so never hide one |
| `axes.c`, `axes.hlsl` | the ball in the upper right corner with the axes x, y and z |
| `words.c`, `words.hlsl` | words over the picture: what is wrong with the private files, the list of keys, and what a screenshot says of itself |
| `shutter.c` | takes a screenshot when F12 is pressed, and says where it is |
| `notice.c` | a few words in the corner that go away by themselves |
| `film.c` | saves a section with its song as a video, picture after picture; [more on it below](#films) |
| `film_file.c` | writes pictures and song into an `.mp4`, by Windows' own encoders; knows nothing of the dance |
| `screenshot.c` | saves what is seen as a `.png` under a name of its own, and says what stands in its corner |
| `panel.hlsli` | what the shaders of the words and of the timeline share |
| `timeline.c`, `timeline.hlsl` | the timeline along the bottom, and which moment lies under the mouse |
| `sheet.c` | a row of the reference sheet in place of the stage: dancers side by side on plain ground, for `build\tools\sheet.exe` |
| `cleaned.c` | opens the cleaned colors of the clothes, and keeps whether they are seen or the game's own |
| `private_files.c` | which private files are missing or cannot be used |
| `gpu.c` | Direct3D 12: the device, and one picture after another in the window |
| `gpu_inside.h` | what the files `gpu*.c` share, and nobody else needs |
| `gpu_memory.c` | what lies in the graphics card's memory: buffers, textures, what each picture brings |
| `gpu_pipeline.c` | what a shader is given, and how what it draws comes into the picture: what hides what |
| `gpu_pictures.c` | the pictures that are drawn onto, and changing their size |
| `gpu_video.c` | the video's frame in the graphics card's memory |
| `gpu_rays.c` | what drawing by rays needs of Direct3D: shapes that a ray can meet, programs that send rays, and what these write |
| `gpu_file.c` | a picture as a file |
| `script.c` | plays the script of a hidden run |
| `report.c` | writes down what is shown, or why the program stops |
| `times.c` | counts pictures, and how long they take |

## Keys

All keys and mouse moves stand in one table, `KEYS` in `controls.c`. A new key needs one line in it: how the list names it, what it does in words, the key, and the function that does it. The list that F1 shows, and what a press does, both come from there. The README of the whole project lists the keys too.

## The steps of a picture

`ON_PLAIN_FLOOR` in `picture.c` lists them, and `IN_HALL` the few of the ray-traced stage. The pictures that a step names are made ready for it by `gpu_pictures.c`: nothing else changes their state. A new step needs one line in the list. A new picture to draw onto needs:

- its bit in `enum gpu_picture` of `gpu.h`, before `GPU_GLOW`, whose sizes take the last bits;
- its name in the list at the top of `gpu_pictures.c`, in the same place (the build stops if the two differ), and its line in `KINDS` there; if it holds no colors, `has_no_colors` names it too;
- if shaders read it, its view in `gpu_inside.h`, before `GPU_GLOW_VIEW`: the views have the registers from `t12` on, in that order, so the registers of the glow in `glow.hlsl` and of the video in `video.hlsl` move on by one;
- if its format or its samples are not the stage's, a way `GPU_ON_...` in `gpu.h`, which `gpu_pipeline.c` turns into both.

- **Shadows** come from one picture that the light takes of the stage: 8.0 by 5.9 m, 4096 by 3072 pixels, so 2 mm each. `shadow.hlsli` works that out from the sizes of the stage in `layout.h`: when these grow, so do the pixels. A dancer who went further out would have no shadow there. Faces and eyes take no such shadow: the drawn look of a face says itself where the light goes.
- **Glow** on the plain floor goes by the material, never by brightness. What glows writes so into the stage's fourth color, and only that is spread.
- **Edges** are drawn with four samples for each pixel. Timeline and writing come after they are put together, and stay as sharp as they are. A graphics card that cannot do this is told of at the start.

- **The dance** is drawn at the size of its part of the window. What goes into the window goes to one place there, which the list names for each step: the dance and its glow to the dance's half, the video to its own, timeline and writing all over it.

## The ray-traced stage

A concert hall, whose light is traced by rays ([ADR 0014](../../docs/adr/0014-a-second-stage-by-rays.md)). Nothing of it is read before the first F8, so who never presses it waits for nothing.

- **Reading.** Its files lie in `16_stage/` in the folder of the private files. A thread reads them while the dance goes on; then the graphics card takes over one piece for each picture. Hidden runs wait until all is there; with `card real` they go on, as the window does.
- **Axes.** Everything is turned into the dance's axes once, while it is read: `hall_part.c` does so for places and normals, `hall_rig.c` for lamps, speakers and audience. After that nobody has to think of other axes. The floor of the game's files lies at 3.31 m, `GAME_FLOOR`; ours is at 0.
- **The set** is in one list of vertices and triangles, with a material for each triangle. A ray finds the kind of what it met, `HALL_SET`, `HALL_DARK` or one of the crowd's, and by it the first triangle of that kind. What is to stand in the hall besides gets its own kind in `hall_layout.h`, its own files, and its line in `put_up` of `hall_draw.c`.
- **The crowd** is one body, one arm and a light stick in four colors, which stand there some 2000 times: 1226 where the game has its audience, the others in rows before the stage. `hall_crowd.c` says where each of them is, from the beats since bar 1 began and nothing else, so a jump, slow motion or a repeated section leaves no trace. Tempo and first bar are those of the dance's text; the word `crowd-jumps` names the bars in which they jump, and they come into it and out of it within half a bar.
- **The dancers** are the figures of the plain floor. `figures_place` brings their joints and vertices for a picture, face shapes and chests that give way in them; `hall_place.hlsl` poses them by the same `pose.hlsli`, into one buffer for all, and the card sorts them for the rays. All parts are finished side by side, and so are all shapes. In each picture one shape is sorted afresh and the others only move along in the order that they had, which takes a small part of the time; after a jump or a change of outfit all are sorted afresh. That is done only when somebody or the camera moved, or somebody changed clothes or colors: `hall_dancers_since_last` goes by a sum over bones, face shapes, the camera and what else shows. What no pose changes, the triangles and materials of every outfit, goes to the card once, with the hall. Each dancer has a bit of her own among the 8 by which a ray looks for things, so that she can throw a shadow on herself alone; that leaves room for three, and with more F8 says so.
- **Their look** is that of the plain floor, by the formulas of `drawn.hlsli`: they are lit by its drawn light, which goes round with the camera, and by nothing of the hall. Different, as the owner accepted it: all but skin is a fifth brighter; pink runs along their left edges and cyan along their right ones; and only she herself throws a shadow on her. They do stop the hall's lamps, throw shadows on its floor, and are seen in it.
- **Faces and outlines** go by the plain floor's order. Each dancer is several shapes, `HERS_...` in `hall_dancers_layout.h`. A ray goes through her eyes and only takes note of them: they are laid over her face, or over the hall where a lash sticks out, in the order in which the plain floor draws them, and never over hair or clothes. What else is laid over a dancer is met in the same way, but comes last and lies over all of her. Where the eye meets bangs, a second ray looks for what lies behind them; only if that is a brow or the like of the same dancer is it seen through them, with the eyes over it. The hair's shade is its own hidden form, moved the way its shadow falls; a ray straight through the face tells whether it lies there. The outline is her mesh a little larger, of which rays meet only the far side. Its width, the way it is pushed and the hair's shade go with the camera, so the dancers are placed anew when only the camera moves too.
- **Glow in the hall** goes by brightness, as the owner accepted it: `hall_finish.hlsl` takes what is brighter than 0.85 from the gathered light, spreads it over six smaller pictures and lays it over the picture, which only then goes into the dance's part of the window. What glows on a dancer is added to her own light as on the plain floor. The large and bright pieces shine over the air around them; the thin and darker ones, a yellow stripe on black, are lit but have hardly a halo. It is a step of its own and only reads the light: whoever cleans the light does so before `finish`.
- **Samples.** Each picture has 4 of its own for each pixel, so that edges are smooth. While something moves only 2 of them are followed on into the haze, to the lamps and from surface to surface, which takes nearly all of the time; at rest all 4 are. `hall_draw` holds what is seen against the picture before: camera, size, dancers, and how many beats the song has come. So whatever else comes to move in the hall has to be in `struct hall_frame`. While nothing changes the 4 are added to those before until there are 4096; from then on the card rests. Beyond 1024 the picture is their mean and nothing else.
- **Without grain.** While the dance plays, 4 samples are too few. So each picture builds on those before it, and on the pixels around (`light_asks.h`, `light.cu`). `hall_trace.hlsl` hands on apart what is clear, what shines or is drawn, and what is grainy, the light of lamps, mirrors and haze; and for each pixel in which one of the picture before the same thing was seen.
- **What moves is followed** by the data that it is put up with (`hall_motion.hlsli`): a dancer by her finished vertices of this picture and of the one before, all else by its matrix in both. Whoever puts something new into the hall gives it a kind, and it is followed. Only `HALL_SET` and `HALL_DARK` stand still.
- **Nothing of before** is taken after F8, in another size, after a change of outfit or colors, after half a beat or more, and after a camera that is suddenly elsewhere: `film_of` in `hall_draw.c`.
- **Direct3D and CUDA take turns** on the card by a fence that both know (`gpu_rays_give_turn`, `gpu_rays_take_turn`); the processor hands out the work and waits for neither. For that the picture's list is handed over in the middle, and what was set in it has to be set again.
- **Lamps are asked only where they reach.** The hall is cut into cubes of 2 m. Before its first picture `hall_reach.hlsl` finds out by rays what share each lamp has in the light of each cube, past the set but not past what moves. What the eye itself sees asks all lamps that have a share there: to try only some of them loses the small bright mirror images in the floor. Surfaces that only light others ask one, picked by its share. For the haze each group of 8 by 8 pixels first finds out which cones the eye can look through there, of those lamps that light any of the haze past the set (`find_beams` in `hall_haze.hlsli`). A ray goes on from a dark surface only now and then, and counts for more when it does. A share of 0 is given only where no light can come, so the light stays the same.
- **Chance is spread evenly** over the samples of a pixel, over the pictures, and over neighbors (`evenly` in `hall.hlsli`): what `light.cu` then brings together lacks nothing and has nothing twice.
- **The big screen** shows the picture that the word `big-screen` of the dance's text names, in whatever shape it has; without that word, the stage's own pattern.
- **Trouble** takes nothing with it: `hall.c` says why in the window, and the plain floor goes on. The next F8 tries again, from the files on. So it is with a file that is missing, and also when the card's memory is full: while the hall is taken over, when the window grows while it is shown, or when CUDA cannot do its part in the middle of the dance, whose picture is then drawn anew on the plain floor. What is asked of the card for the hall comes back as NULL then (`gpu_buffer_if_any` and what `gpu_rays.c` makes), `gpu_had_all` says why, and `let_go` in `hall.c` gives back all that was taken so far. Before a picture is begun `hall_fits` makes ready what goes by its size; the window's own pictures come first, and if there is no memory for these the hall makes way. Only without the graphics device itself, which is lost when a driver crashes, does the program stop.

### Cleaned by NVIDIA DLSS

F9 goes from our own cleaning to NVIDIA DLSS Ray Reconstruction, first Performance and then Quality, and back (`enum dlss_way` in `gpu_dlss.h`). Every start begins with our own. F9 is there only if the viewer was built with NVIDIA's kit: the variable `DLSS_KIT` names its folder, which lies outside the repo, and `build.cmd` lays its library `nvngx_dlssd.dll` beside the viewer. No file of theirs is ever in this repo.

- **Ray Reconstruction** takes the grain out and enlarges in one step. `hall_handed.hlsl` draws a picture of half the width and height, for Quality of two thirds, with 2 samples in each pixel. All samples of a picture lie at one place in their pixels, `dlss_aside`, and in the next picture at another; chance there is without any order (`by_chance` in `hall.hlsli`), as an even spread looks to DLSS like something in the picture. Beside the light it is told how far away everything is, where it was in the picture before, its color, what it mirrors, which way it faces and how rough it is; and for what a floor mirrors, how that moves, as if it stood behind the mirror. A dancer is told as a surface that shines by nothing but her drawn colors.
- **While the camera stands** it is told that nothing mirrors (`MIRRORS_FROM`). With the true share it let the lit floor grow darker by some levels, and brighter again as soon as the camera moved. How bright the light is on the whole that it is given, or how bright its rare specks, has no part in that.
- **Signs.** Motion is where something was, less where it is, in pixels of the small picture to the right and down. The place in the pixel is handed over with its sign turned round: to DLSS it says how far the picture was moved, and not the eye's ray. With either sign the other way round, `test_hall_dlss.c` fails: the picture is blurred, or thin lines break into pieces while the camera moves.
- **At rest** none of it is used: our own cleaning gathers its 4096 samples at full size. Until it has 64, the last picture of DLSS stays, so that no grain comes up.
- **Glow** and the colors of the screen come after it, at full size.
- **Trouble** leads back to our own cleaning, with a word in the window: a library that is missing, a driver that is too old, a card that cannot do it or whose memory is full. What DLSS needs is made before anything is drawn for it, its own part last, so that all of it can be given back at once. If it fails in a picture, our own cleaning draws that picture anew, and what DLSS had is given back before the next one, as when the window's size changes. The next F9 tries again.
- **NVIDIA's servers are asked.** Not by the viewer: it never calls what brings newer versions of DLSS, and keeps no log. But whenever a program starts DLSS, NVIDIA's driver runs `nvngx_update.exe`, which looks online for newer versions. The kit names no way to switch that off. So nothing of the kit is started before F9 first chooses DLSS.

The hall's shaders are compiled by `dxc`, all others by `fxc`; `build.cmd` has a list for each.

## The rehearsal video

The file named by `video` in the dance's text begins with the song. So the moment of the song, the same one that the dance is shown at, says which frame it is: the moment times the video's own rate, or the last frame once the video is over.

- **Decoding.** Windows' Media Foundation decodes on the processor. Only the stream of moving pictures is chosen, so the video's sound is not even read. A frame's number is worked out from its time, counted from the time of the first frame, as that is not 0.
- **Ahead and behind.** The decoding thread keeps up to 60 frames ahead, in the order in which they will be shown: where a section is repeated, its beginning follows its end. It keeps 30 behind for steps back. That takes about 300 MB for a video of 1920 by 1080. So playing, slow motion, steps and repeats do not wait. Where a video leaves frames out, the one before them stays until the next one's time.
- **The file itself** is read into memory as a whole at the start, as the song is: 94 MB more for this video. So a disk that halts for a while halts neither the picture nor the dance.
- **After a jump** the frame is not there yet, and Windows can only begin at a key frame before it. The picture waits for it, about 0.2 s, and never shows a wrong one. The song goes on meanwhile, so its moment is then taken anew, for video and dance alike (`wait_for_frame` in `main.c`). While the timeline is dragged only the latest place is gone to. In a hidden run such a wait counts as no time; with `card real`, where the song goes on by the clock, it does.
- **Into the window.** Brightness and color of a frame go to the graphics card only when another frame is shown. `video.hlsl` turns them into the window's colors (BT.709, limited range). Made smaller, each pixel is the mean of all that lies in it; at its own size, which a window of 3840 by 2160 gives a video of 1920 by 1080, it is sharp to the pixel.
- **Its place.** `areas.c` gives video and dance half of the window each. The video keeps its shape and lies above the timeline's place, also while H hides that. The camera's lens, 30 degrees from top to bottom, reaches over the height that a 16:9 picture as wide as the dance's half would have; what is above and below is seen as well.
- **Hidden by F5**, nothing is decoded, copied or drawn, and the picture is the same as without a video. The same goes for a video that is missing or cannot be used. If that turns out only while it plays, the video is shown for as long as there are frames; then the dance takes the window, and the fault is told.

## Outfits

All outfits of each dancer are read and given to the graphics card when the program starts, so a change is there in the next picture and halts nothing. An outfit's file holds only what differs from the default: its own shapes and textures, and the movement of its own bones. The rest comes from the character's file, so an outfit is refused if it was made for another version of that file.

What the dance's text says that she `takes-off` stays in her file, but it is neither drawn nor given a shadow, also while she stands or is driven. Without that line she wears it again.

The dance is a file of its own for each outfit; that of Moonlit holds only what the default outfit's dance does not move. A dance is refused if it was made for another version of the character or outfit. Without her dance a dancer is not there; without her Moonlit file or the dance for it she keeps her default outfit.

A dancer may have one more, by the line `further-outfit`: F2 to F4 go from the default outfit into Moonlit, from there into that one and back, and pass over what is not there. It has no dance of its own. She dances the one of her default outfit in it, borrowed in memory, so whatever is changed there is there at once. V knows only Moonlit and the default outfit, and takes her out of the further one too. Her chest gives way in it by itself, as other clothes lie on her. It comes out of [`src/0_dress/`](../0_dress/README.md).

What the files hold: [`src/shared/`](../shared/README.md). They come out of [`src/0_separate/`](../0_separate/README.md).

## Chests that give way

The chest of whoever has a line `chest-gives` above 0 in the dance's text gives way where her own arms press into it. [`src/shared/soft_chest.c`](../shared/README.md) works that out for all frames of the dance at once, on the graphics card if there is one, or in C. Nothing of it is stored: it is worked out anew each time the program starts, so it always fits the dance.

- **Beside the picture.** One thread does it, outfit after outfit, after all else that runs on the computer and with no more than a quarter of its cores. The outfits that are worn come first, also when they are changed meanwhile. It begins once all else is loaded and on the graphics card, as both together would need more memory than some computers have. Until hers is there a dancer is drawn as without; then her chest begins to give way over 0.4 s.
- **How long.** For the dance of 11,444 frames, two dancers and five outfits, on an RTX 5090 on 29 December 2026: what is worn after 1.5 to 1.8 s, all after 5.2 to 5.4 s. While other programs keep all cores busy it takes longer. The program says so in one line on the console from which it was started. It takes some 740 MB of memory more afterwards, and up to 1.5 GB more while it works.
- **Without memory for it** she is drawn as without, in that outfit, and all else goes on. The program says so on the console, and a hidden run in `shown.txt`.
- **In a picture.** `soft_chest_at` says how far the cage's nodes go at the moment, and `dent.c` has each point go along. That is less by as much as she has left the dance, at its end or as she is driven away. Skin and clothes there go over into the graphics card's own memory once for each picture: `gpu_read_often`. Up to nine steps of a picture draw them, and when the card fetched them out of the computer's memory in each of these it took 4 to 5 ms for a picture at 1920 by 1080, instead of 0.4. The processor takes some 1 ms for them.
- **Hidden runs** wait for the outfits that are worn before a picture is drawn, and there her chest gives way in whole at once, so each run shows the same. As the picture waits, the thread does not come after all else there. Only with `card real` it comes as at the window.
- **Leaving** meanwhile waits for up to half a second. If the thread is not done with its outfit by then, the program ends without it, and a hidden run says `left while a chest was still being worked out`.

## Driving

While the song is still or paused, `controls.c` asks the chosen dancer in each picture for what the keys say: whether she is to go, which way, and at which pace. `dancer.c` keeps for each whether she is driven. As soon as the song goes on or to another moment, nobody is any more: then the moment alone says again how each of them is, so nothing of the driving is left in the dance.

- **Which clip she is in** follows from the states and moves in her file ([`src/shared/`](../shared/README.md#how-a-character-is-driven)). While one clip goes over into the next, both play on and are mixed.
- **Where she goes** is what her clips have her go. The travel is in her hips there; it is taken off them, and added up as the spot she is at.
- **Turning** to where she is asked to go is the viewer's own: up to 240 degrees a second walking and 360 running, round the planted foot. More than 135 degrees while she runs, or 60 while she stands and is to walk, she turns by the game's clips.
- **Her feet.** Which feet stand is written in the file for each frame. Such a foot is planted: it keeps its place on the floor until it lifts, and her legs bend for it; if a leg does not reach that far, she goes down a little. Once lifted it comes back to where the clips have it, in the air. How high a foot is comes from the heights in the clips, not from the mix of their bones: halfway between a leg before her and one behind her is one straight down, and that foot would go through the floor. In the game's clips alone a planted foot moves by up to 9 cm, and where one clip goes over into the next it would skate by far more.
- **Out of the dance** she goes over from the pose and the place she is in there, in 0.35 s.
- **In steps.** She is driven in the same steps of 8 ms in which hair and clothes swing, so her way is the same at any picture rate. What is shown lies between the last two steps, and decides nothing: a foot is planted, or a clip left, only by a whole step. After a halt no more than `LONGEST_STEP` is made up for.
- **Hair and clothes** swing by [`swing.c`](../shared/README.md#what-swings), in all outfits all the time, so a change of outfit leaves them where they are.
- **While she stands**, before the dance or after its end, they go by the moment alone, as all of her does. Where there is nothing to go on from, as at the start or after a jump, it is worked out from up to 10 s before. That takes about 0.15 s once at the start, and under 0.01 s after the end of this song.
- **In the dance** hair and clothes go as they are stored with it, [`src/3_swing`](../3_swing/README.md). What is stored of nobody, as a hairpin or a collar, swings live. After a jump it is worked out from 10 seconds before, so a moment always looks the same; that takes some 50 ms, with a core for each dancer in each outfit, and for a step from frame to frame as well. Who is driven out of a paused dance begins to swing from how she is there.
- **On and on.** Nothing holds her back at the edge of the stage. But the light sees no further, so she has no shadow out there; and the camera does not follow her.

## The dance's text

Nothing that belongs to one dance stands in `src/`. [`the_dance.c`](../../dances/redreaming-angel/the_dance.c) of ReDreaming Angel is the pattern for another dance, and explains each of its words. The program plays the only dance that lies in [`dances/`](../../dances/README.md), a folder with `the_dance.c` or a `.txt`, whatever its name; if there is none, or more than one, it stops and says so. `--dance` names one: such a folder, the `.made` beside a dance that was made, or a text. What stands in code was compiled by `build.cmd`; what lies beside a made dance has its library with it. The folder is found from where the program lies, however that is started.

Times are kept in seconds and turned into frames last. At 156 beats a minute a beat is 23.077 frames long, so rounding it would drift.

## Hidden runs

    build\RedreamingAngel.exe --hidden script.txt --out folder

The window stays hidden. Each picture counts as 1/60 s, or as `rate` says, however long it takes, so a run always gives the same result; only with `card real` does it keep real time. Nothing is to be heard but then. The run ends after the script's last line. Direct3D's debug layer watches, if Windows has it.

Each line of a script is a moment in seconds, a word, and what the word needs. Moments never go back. Lines that begin with `#` are left out.

| Word | What it does |
|---|---|
| `press Up`, `release Up` | holds a key down, lets it go; `press` again meanwhile is what Windows does while a key is held |
| `key Home` | presses a key and lets it go at once |
| `drag left 200 -50` | drags with the left or right button, so many pixels to the right and down |
| `mouse to 640 680` | moves the mouse to a place in the window, in pixels from its upper left |
| `mouse down 640 680`, `mouse up 640 680` | moves it there, and presses or lets go the left button |
| `wheel 3` | turns the wheel; above 0 comes closer |
| `lens 0 1 6 0 0.9 0 27 0` | puts the camera where it says: where it is, where it looks, how high its view is and how far it is rolled, in metres and degrees. `key Home` gives the free camera back |
| `size 800 600` | gives the window another size |
| `card 1.05` | a made-up sound card runs so many times as fast as the clock; at first it is 1 |
| `card none`, `card real` | there is no sound card; the computer's own plays |
| `memory 40` | from now on the graphics card gives the ray-traced stage only so many more things, pieces of its memory or turns of CUDA and DLSS, and then refuses, as if it were full. After `memory 40 1` it refuses only one, and then gives again. `memory all` takes that back |
| `write` | writes down the moment, the camera, the song, speed and repeat, the dancers, the timeline, the rehearsal video, whether the list of keys is shown, whether the markings are, whether the clothes' colors are the cleaned ones, and which stage is seen |
| `feet` | writes down of each who is driven what she does, where the balls of her feet are, whether each is `planted` or `lifted`, which way she `faces`: 0 degrees is towards the audience, 90 towards its left; and where her `hips` are |
| `swing` | writes down of each dancer, for each bone that has settings for swinging, how much of her clips leaves it to swing, from 0 to 1, and from where to where on the stage it lies, in metres |
| `chests` | writes down of each dancer whose chest gives way by how much it does, from 0 to 1, and the how manieth it was to be worked out in what she wears, 0 if it is not there yet: `chest Eldreda gives 1.000 done as number 1` |
| `rate 144` | from now on there are so many pictures a second, 1 or more; at first it is 60 |
| `keys` | writes down the list of keys |
| `numbers` | writes down where in the picture the numbers of the stage are, and how large |
| `record heard` | from now on, every sample that the made-up sound card plays goes into `heard.raw` |
| `sections` | writes down where the timeline shows each section, what is accepted of it, and its name, whole and as shown |
| `times` | writes down how long the pictures took since the last `times`, or since the beginning, and how much of the card's memory the viewer holds |
| `sheet 255 -2- behind` | shows a row of the reference sheet instead of the stage: how bright the ground is, from 0 to 255; who stands where from left to right, by their numbers in the dance's text, `-` for nobody; and which side of them is seen, `front`, `side` or `behind`. `sheet off` brings the stage back |
| `picture above` | saves what is shown as `above.bmp` |
| `film Chorus 1`, `film 45 55` | from now on saves this section, or the song from 45 to 55 s, as a video with its song; [more on it below](#films) |

Keys: `Up`, `Down`, `Left`, `Right`, `PageUp`, `PageDown`, `Home`, `Alt`, `Shift`, `Ctrl`, `Space`, `,`, `.`, `-`, `=`, `[`, `]`, every capital letter and digit, and `F1` to `F24`.

`shown.txt` in the folder then holds, line by line: `debug layer on`; `missing` with each file that is not there; `damaged` with each that cannot be used, and why; `no sound` if Windows gives none, and why; for each `write` a line each for `moment`, `clock` (only with `card real`: the computer's, in seconds), `camera`, `title` (the window's, which is the dance's name), `song` (whether it plays, the moment that is shown, the one that is heard, and by which clock), `speed` (1 is full speed; and after `repeat` the section that is repeated, `off`, or `no section`), each dancer by name (whether she dances, stands or is missing, or, when she is driven, `walks`, `runs`, `sprints`, `stops` or `turns`; where her hips are, in metres, and whether she `wears` `default` or `Moonlit`, or a further outfit by its own name), `view` (`plain floor`, or `ray-traced stage` with how many samples each pixel of the last picture had, and which way of DLSS cleans it, if one does), `no ray-traced stage` with the reason, if F8 found none, `bar` (with beat, time, frame, where the marker is, and the section; bar 0 is outside of all bars) `under the mouse` (the section there), `video` (`shown` with the `frame` of the moment, counted from 0 at the video's own rate; `hidden`; or `none`, if there is none that can be used), `keys` and `markings` (each `shown` or `hidden`); for each `feet` a line for each who is driven; for each `swing` a line for each bone that has settings for swinging; for each `chests` a line for each dancer whose chest gives way in what she wears; `no memory for how a chest gives way` with her name in the game and her outfit's, if there is none; for each `keys` a line for each key; for each `numbers` a line for each number that is seen, with its middle, its width and the height of its letters, in pixels; for each `sections` the line `timeline from`, with the height at which it begins, and a line for each section; `picture` for each picture; for each `film` the lines `film from`, with what is filmed, and `film saved` with the name of its file, once it is done; for each F12 `screenshot says` with the words in its corner, if it has any; `notice` with what the window says for a moment, of a screenshot, of the ray-traced stage or of who cleans it; for each `times` the lines explained below; what Direct3D's debug layer said, and how many messages that were. If the program had to stop, it ends with `stopped:` and the reason, and the exit code is not 0.

## Films

The word `film` of a hidden run saves a section with its song as an `.mp4`. This script does so with the first chorus on the ray-traced stage, without timeline and rehearsal video, at 1920 by 1080:

    0 size 1920 1080
    0 key H
    0 key F5
    0 key F8
    0 film Chorus 1

    build\RedreamingAngel.exe --hidden script.txt --out screenshots

- **What is chosen.** The section by its name in the dance's text, or by two moments of the song in seconds. The size by `size`; both numbers have to be even. The view by the same keys and words as ever: F8 for the stage, `lens` or the mouse for the camera, V and F2 to F4 for outfits. Whatever is seen is in the film, so without H and F5 also timeline and rehearsal video.
- **Where it lands.** In the folder that `--out` names, where the hidden run's screenshots go too; with `screenshots`, beside those of the window. It is named as they are, after dance, time and section, and none is written over. Git takes no `.mp4` along, wherever it lies.
- **Meanwhile.** The dance goes to where the section begins, and plays from there. The script goes on too, so that camera and outfits can change on the way: a line half a second after `film` comes half a second after the film's beginning. After the script's last line the film is still made to its end.
- **In time.** There are 60 pictures a second, however long each takes. The file says of each picture when it is shown, worked out from its number; and so are the samples of the song that go with it, taken out of the song's own file. Each picture is also held against the song's moment. If that is another, as something stopped or slowed the dance, or if the window's size changes, the program stops with the reason and leaves no file. It takes neither another `rate` nor `card real`.
- **If the program stops**, for whatever reason it can tell, the half film is deleted.
- **On the ray-traced stage** a film has time: each picture has four times as many samples as in the window, and our own cleaning, whatever F9 has chosen; F9 does nothing until the film is made. Before its first picture light is gathered while the dance is stopped there. If the stage was asked for and cannot be shown, before the film or on the way, the program stops with the reason and leaves no file: the plain floor in its place is not what was to be filmed.
- **The file** is H.264, as every player knows it, with some 16 million bits a second at 1920 by 1080, fewer where little moves, and as many more as there are more pixels; the song is AAC, at the highest rate that Windows offers. The song has to have 44100 or 48000 samples a second. Without a song the film is silent.

## Measuring

This script, as a hidden run, tells how long each picture of the whole dance takes at 3840 by 2160. Nothing is seen or heard of it, and nothing else may be building or testing meanwhile.

    0 size 3840 2160
    1 key F6
    1.5 times
    191 times

For each `times`, `shown.txt` says of the pictures since the one before:

| Line | What it says |
|---|---|
| `pictures` | how many, in how many seconds, how many a second, and how many took longer than 1/60 s |
| `apart` | the time from one picture to the next. A hidden run does not wait for the screen, so this is all that a picture takes, and after a jump also the wait for the video's frame |
| `computer` | how long the program worked on a picture, without waiting for the graphics card or for the video's frame, and without handing the picture to Windows |
| `card` | how long the graphics card worked on it |
| `part rays` | and how long on a part of it: only of the ray-traced stage, whose parts are `dancers`, `rays`, `grain` and `glow`. `grain` is CUDA's, with the change to it and back |
| `holds` | how much of the graphics card's memory the viewer has at this moment, CUDA's part with it |

Each but the first and the last gives the average, the longest, and when the longest was, in seconds since the counting began. For 60 pictures a second, `apart` has to stay below 16.7 ms. The debug layer watches meanwhile, so the program itself is rather faster than this. With `card real` a hidden run waits for the clock, and `apart` then says nothing of the work.
