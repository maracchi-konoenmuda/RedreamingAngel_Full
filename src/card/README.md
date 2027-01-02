# card: what is asked of the graphics card

- **In:** very many questions that do not wait for one another, such as which of a million places are in a dancer's body, and where on her each of these is nearest to
- **Out:** the answers, the same to the last digit as C gives them

This is CUDA, NVIDIA's language for its cards ([ADR 0004](../../docs/adr/0004-cuda-for-very-many-questions.md)). What goes over the frames of a dance is asked for all of them at once ([ADR 0010](../../docs/adr/0010-all-frames-at-once-as-matrices.md)). `build.cmd` makes one library of it, `build\card.dll`, if NVIDIA's CUDA toolkit is there, and the tools open that the first time they have such questions. If there is no toolkit, no library, no card or no fitting driver, or if the card fails on the way, the tool says so in one line, `It goes on without the graphics card, in C: ...`, and does the same on all cores. The variable `WITHOUT_CARD` leaves the card out, whatever it is set to:

    $env:WITHOUT_CARD = 1; .\build\tools\clear.exe --chest "Intro"; $env:WITHOUT_CARD = $null

Who asks so far: [`src/2_change/`](../2_change/README.md), where all bones are before the first line is carried out, [`src/6_same/`](../6_same/README.md), whether two dances are the same, [`src/3_clear/`](../3_clear/README.md), for the arms in the chest, [`src/3_swing/`](../3_swing/README.md), for long hair that is moved off her once more, [`src/2_weigh/`](../2_weigh/README.md), which gives all dancers their weight in all frames at once, [`src/9_clean/`](../9_clean/README.md), which looks at every pixel of the clothes, [`src/9_sheet/`](../9_sheet/README.md), which cuts the figures out of what is drawn, [`src/1_maps/`](../1_maps/README.md), which puts the depth maps of the whole song on one scale, and [`src/shared/soft_chest.c`](../shared/README.md), which has a chest give way to arms in all frames of a dance at once. The review room, [`src/5_play/`](../5_play/README.md), asks too, in each picture of the ray-traced stage: `light.cu` takes the grain out of its light. That alone is never done in C: where a tool would go on without the card, there is no ray-traced stage, F8 says why, and the plain floor goes on.

## The files

| File | What it does |
|---|---|
| `block.cu` | where all bones of all dancers are in all frames, by one launch; and how far those of two dances are apart |
| `library.cu` | says whether there is a card, and gives out the table of all questions |
| `in_body.cu` | which of many places are in somebody's body, and which triangle of her surface each is nearest to |
| `hair.cu` | pushes long hair off the surfaces that it lies on, in many frames at once |
| `weighing.cu` | gives dancers their weight: one stage of that work after another, all frames at once |
| `painting.cu` | goes over all pixels of a picture: which triangles lie on them, what is smoothed, what may be a fault, whether something has moved |
| `chest.cu` | has a soft chest give way to arms: one stage of that work for some two thousand frames in one launch |
| `drawing.cu` | draws dancers in up to some hundred frames, each from several places: where their points are, what is nearest at every spot, and its color, one launch each |
| `level.cu` | puts the depth maps of all frames on one scale: a team of threads fits a line to one frame, all frames at once |
| `light.cu` | takes the grain out of the light of the ray-traced stage, in buffers that Direct3D works in too |
| `nearest.h` | which triangle of a surface is nearest to a place, for one thread: both questions go by it |
| `groups.cu` | puts triangles into groups of such that lie side by side, so that a whole group can be passed over at once |
| `kept_room.h` | room on the card and beside it, which is kept from one question to the next |

And on the side of C, in [`src/shared/`](../shared/README.md):

| File | What it does |
|---|---|
| `card_asks.h` | what can be asked, as a table of functions: read by both sides |
| `light_asks.h` | what the card is given to take the grain out of the light of the ray-traced stage |
| `card.c` | opens the library, or says why it goes on without |
| `both_ways.h`, `held_off.h`, `weighed*.h` | what decides, written once for both: read by both sides |
| `bone.h`, `block_frame.h` | the same for bones: the type `union bone_matrix`, and what is done in each frame of a block |
| `block.c` | gives the block to the card, or works it out on all cores |
| `painted.h`, `on_texture.h`, `flaws.h`, `came_back.h` | the same for pictures: what a pixel becomes, which triangles lie on it, what is counted of a tile |
| `soft_at.h`, `soft_deep.h`, `soft_spread.h`, `soft_behind.h`, `soft_run.h`, `soft_layout.h`, `in_floats.h` | how a soft chest gives way in all frames at once: all that is known of it, the stages, and their order; in floats |
| `line_fit.h` | which line takes a depth map into metres, and what lies in the middle of many numbers |
| `soft_solve.c` | gives the question of such a chest to the card, or answers it on all cores: for the review room and the check |
| `on_pixels.c` | gives the questions about pictures to the card, or answers them on all cores |
| `in_body.c` | gives the question to the card, or answers it on all cores. No tool asks the card that by itself |

What only one step asks has its C side there: [`src/3_swing/by_card.c`](../3_swing/README.md), [`src/2_weigh/rounds.c`](../2_weigh/README.md) and [`src/1_maps/rounds.c`](../1_maps/README.md).

## Why both give the same

The dance must not depend on whose computer it is made on, so nothing here is "nearly the same":

- **What decides is written once**, in `both_ways.h`, `bone.h`, `block_frame.h`, `held_off.h`, `weighed*.h`, `line_fit.h` and the four headers for pictures, in doubles, or in whole numbers. Sums, products, quotients and roots of these are rounded to the nearest double by the card as by the processor (NVIDIA's CUDA Programming Guide, "Mathematical Functions": 0 ULP for `+ - * /` and `sqrt`). `sin`, `atan2` and the like are not: they stay in C.
- **`-fmad=false`** when it is built. Otherwise nvcc puts a product and a sum into one step, which rounds once and not twice, and that is another number.
- **Of two that are equally near a rule says which counts**, on the card as in C, as the order in which many threads come to them is another one each time: for the arms the first triangle, for hair `is_met_first`.
- **What goes one after another stays so.** What one point of the hair pushes counts for the next. So all threads look at the same time whether their point has something to push, the first that has pushes, and those behind it look again.
- **Sums of many are made of the same few in the same order.** What pulls at a dancer in a frame is gathered by the thread of that frame, one thing after another; and what is summed up over all frames is summed up over each 128 of them first, and then over these sums. Only whole numbers are added to by several threads at once, as what is counted of a tile of a picture: there the order makes no difference.
- **Pictures are only drawn on the card** (`drawing.cu`), in floats and with a simple light. They are to be looked at and decide nothing, so there is no second version in C: without a card there are none.
- **A chest that gives way is the exception** (`chest.cu`). It is worked out in floats, on the card and in C, by the same headers, and nobody holds the two against each other. But the card always gives the same bytes for the same arms: each thread writes its own number, or raises one that many raise, and only the greatest stays.
- **The light of the ray-traced stage** (`light.cu`) is only looked at too, and there is no second version in C ([ADR 0014](../../docs/adr/0014-a-second-stage-by-rays.md)).
- **Otherwise floats only pass things over.** The card is 64 times as quick in floats as in doubles, so each place first looks roughly. But something is passed over only if it surely cannot be the answer: the comment beside each such limit says how far a float can be off there, and the limit is larger. An error in floats can only cost time.
- **Needles**, triangles so thin that the rounding of doubles itself shows, are never passed over (`is_needle`).

## How to add a question

1. **See whether it is one for the card.** It answers many at once and takes some 0.2 ms each time it is asked, however little that is. So a hundred thousand places at once are for it, and four hundred at a time, one step after another, are not.
2. **Write what decides into `both_ways.h`**, or into a header of its own beside it as `held_off.h`, or use what is there: `way_to_triangle` is where on a triangle a place is nearest to, `goes_through` whether a line comes out of a surface.
3. **A module in C** that the tool calls, as `src/shared/in_body.c`: it asks `card()`, and says `card_is_asked()` and `card_has_answered()` round each question that it waits for, so that `make.exe` can tell how long that took; if that gives NULL, or if the card did not do it (`card_failed()`), it works it out on all cores. Give the card so many at a time that it takes milliseconds: it draws the owner's screen too.
4. **The functions of the question into `card_asks.h`**, at the end of `struct card_asks`, and count `CARD_ASKS_AS` up: then a library of before is not used by mistake.
5. **A `.cu` file here**, with a header beside it; its functions into the table in `library.cu`, and its name into the line of `build.cmd` that calls nvcc. `kept_room.h` gives room, `teams_for` so many teams of threads as it takes. Triangles in groups are ready to be used: `groups_begin` and `groups_sort`, then for each pose `ball_of_triangle` and `ball_of_group`, and `nearest_of` gives the nearest one.
6. **A test** as `tests/shared/test_in_body.c`: it holds the card, and C, against looking at every triangle, with two that are equally near and with a place beyond reach.
