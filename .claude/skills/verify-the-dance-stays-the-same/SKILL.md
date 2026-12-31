---
name: verify-the-dance-stays-the-same
description: Verifies that the dance stays the same to the last bit when the way it is worked out or written down changes, and that nothing accepted was touched. Use it when a change touches src/shared/bone.h, block*, danced.*, both_ways.h, src/card/block.cu, src/2_change, src/2_weigh or src/2_wish; the words of a dance's code (src/shared/dance_*, *_words.h, text_c*), or src/9_into_code; src/6_same; and whenever a dance was made anew, before it is shown or takes the place of the accepted one.
---

# Verify that the dance stays the same

**The harm.** The owner accepts the dance section by section, after long work. Some hundred wishes work on each other, each on what the one above it made. So a last digit that comes out otherwise grows: on 31 December 2026 a change that was off by 9e-10 mm in Chorus 1, with all tests passing, was off by 2.66 mm and 0.82 degrees where wishes lie dense, and by 464 mm and 36 degrees once these dancers were given their weight. Nobody would have been told that accepted movements had become others.

Three promises are checked, each as "every bit the same", never as "close enough":

| | The promise | Checked by | Takes |
|---|---|---|---|
| 1 | **Worked out:** the programs give, bit for bit, the dance that they gave before | `sh tests/same_as_before.sh <commit>`; `test_block`, `test_danced` | 1 min once built; 1 s |
| 2 | **Written down:** a call in code says exactly what the line of text said | `test_any_words`, `test_text_and_code`, `test_dance_code`, `test_whole_dance`, `test_text_code` | 1 min |
| 3 | **Accepted:** no accepted frame is another after something was made anew | `build\tools\same.exe accepted --dance <the made dance>`; `test_same` | 3 s |

## 1. Does your change touch it?

What is checked was last seen to fit the code at commit `d1923f8`. From the project's folder, in Git Bash:

    git diff --stat d1923f8 -- src/shared src/card/block.cu src/card/kept_room.h src/2_change src/2_weigh src/2_wish src/6_same src/9_into_code build.cmd tests/dense

Nothing of the lists below in it: your change does not touch the verified code. What others changed since that commit shows up too; if they did not bring this file up to date, step 4 is still to be done for it.

**Promise 1.** `src/shared/bone.h` (`bone_make`, `bone_both`, `bone_back`, `bone_carries`, `bone_turn`), `block_frame.h` (`block_bone`, `block_follow`), `block.c`, `danced.c` (`danced_follow`, `danced_store`, `posed_of`, `posed_anew`), `both_ways.h`, `exact.h`, `skeleton.c`, `bend.c`, `steady.c`; `src/card/block.cu`; all of `src/2_change/` and `src/2_weigh/`; what the compilers are told in `build.cmd` (`FLAGS`, `CARD`: a product and a sum in one step, `-fmad`, `/arch`, `/fp`, changes last bits).

**Promise 2.** `src/shared/dance_words.h`, `dance_ways.h`, `dance_hands.h`, `dance_kinds.h`, `dance_master.h`, `dance_names.h`, `dance_call.h`, `dance_asks.h`, `faces_words.h` and the other `*_words.h` beside it, `text_call.h`: what the calls hand on. `dance_code.c` (`dance_code_number`, `settle`, `moment`, `put_words`), `dance_told.c`, `dance_open.c`, `text_code.c`: how they are read. `dance_text.c`, `dance_changes.c`, `dance_moves.c`, `dance_hangs.c`, `dance_fill*.c`: how a text is. `src/9_into_code/`: the translator, and the comparison itself.

**Promise 3.** No code of yours has to touch it: whoever makes a dance anew checks it. `src/shared/free_frames.c` says which frames are accepted, `src/6_same/accepted.c` holds them.

## 2. Run it

In Git Bash, in the project's folder. `test.cmd` builds first.

    cmd //c ".\\test.cmd test_block test_danced test_any_words test_text_and_code test_dance_code test_whole_dance test_text_code test_same"
    sh tests/same_as_before.sh            # what lies in src/ now, against the last commit
    sh tests/same_as_before.sh main       # against another one, as before the first commit of your ticket

`same_as_before.sh` builds the programs of that commit once, into `build/before/` (300 MB for each state of `src/`; delete it when your ticket closes), has both carry out `tests/dense/dense.txt`, and gives weight to Chorus 1 of what comes out. It ends with 0 and `THE SAME as ... works it out, to the last bit.`, or with 1 and by how much, whose bone and when. With 2 nothing was checked. Let no test run meanwhile in the same folder: a program that is open cannot be built. When it fails, both dances stay, 1 GB, and it says where: delete them.

After a dance was made anew, with the record beside it:

    build/tools/same.exe accepted --dance <folder>/redreaming-angel.made
    build/tools/into_code.exe --same-dance <folder>/redreaming-angel.made

The first holds it against the dance in `dances/`, so **ask before that one is told to go by the new files**; later name the earlier one by `--against`. From a worktree both dances lie elsewhere: add `--data "<main folder>/data"` to the first. The second names what the two say otherwise in words, such as how something hangs: only the files' names and what the programs write themselves should be there, and the wishes that were meant to change.

To look further than the tests do every time, with other seeds: `build/tests/test_any_words.exe 1000 20` makes 20 rounds from seed 1000 on, some 10 s each. Say the seeds in your report.

## 3. It fails: a real fault, or the check's own?

First see whether it fails without your change: put that into a commit of its own, `git worktree add <short folder> <the commit before>`, and run the same there. If it fails there too, it is not your change.

| What it says | What it is |
|---|---|
| `NOT THE SAME`, and you meant only to change how something is worked out | A real fault, **however small the number is**. Do not say that nobody sees 1e-9 mm: that is how it began. Usual causes: products of matrices in the place of quaternions, another order of a sum, a product and a sum in one step, a value that is rounded or made 1 long once more or once less |
| `NOT THE SAME`, and you meant the dance to come out otherwise, by a new rule in `src/2_change` | Expected. Then say so to the owner, who decides it: accepted sections stay as they are, as nobody works them out again. Afterwards step 4 |
| `did not carry the wishes out`, with a line of `dense.txt` | The programs refuse now what they took before. A real fault, if you did not mean to refuse it. If you did: make that one line a `#` line, and hold the two commits against each other with it so |
| `did not carry the wishes out`, with a file that is not there | The check's own: a folder of `data/` that `dense.txt` names was moved, `19_build_1_by_the_dancers/`, `18_before_build_1/tables/` and `20_chorus_1/tables/` above all. Give `dense.txt` its new name |
| `cannot be built` for the earlier commit | The check's own: that commit does not go with this computer's compilers any longer. Take a later one |
| the same commit against itself is not the same (`sh tests/same_as_before.sh HEAD` with a clean `git status`) | The programs do not give the same twice. A real fault, and a bad one: look for memory that nobody filled in, and cores that write to one place |
| `the card and C give the same bytes` fails | A real fault in `bone.h`, `block_frame.h`, `both_ways.h` or `CARD` in `build.cmd` |
| `test_any_words`: `the compiler takes every call`, `every wish becomes a call` | Look at the line that is named, in `build/tests/any_words/`. If `src/2_change/README.md` lets a dance say that: a real fault. If not, a rule in `test_any_words.c` makes up what nobody may say: mend the rule |
| `test_any_words`: text and code differ | A real fault, but for how a thing is spelled: words that are no number are compared letter by letter, so `+57.2.5` is not `57.2.5` there. The rules make up no such ones |
| `numbers that are another by their last bit are found`, or `one number that is another ... is found`, fails | The comparison in `src/9_into_code` has become blind; or a rule says something twice, of which only the last counts; or the number is kept in another unit, in which two neighbours are one, as degrees in radians: that rule takes `{g:...}` |
| `WHAT WAS ACCEPTED IS ANOTHER NOW` | A real fault, unless the owner opened these frames: then `open_again(frames(...))` has to stand in the accepted dance first |

Say what you found as steps that somebody else can follow: the commit, the command, the seed, the bone and the frame. **Never widen a bound, leave a file out of the comparison or take a line away so that it passes.**

## 4. Your change is meant: bring the check up to date

- **A new kind of wish, or a new option:** a line in `KINDS` of `tests/shared/test_any_words.c`, and one in `tests/dense/dense.txt` that lies over others, in bars that have many. Then the dense dance has to be the same by both programs, as far as the earlier one knows that kind: compare without the new line first.
- **A new word in the master file or the faces:** a way in `OF_DANCES` or `OF_FACES` there.
- **Words that are called otherwise:** `test_text_and_code.sh` compiles the first code that the dance ever was, `FIRST_CODE`. Its first lines say what to do.
- **Another file that works bones out:** name it in step 1.
- **A call that the compiler is to refuse:** a line in `WRONG` of `the_compiler_refuses`, in `test_dance_code.c` or, for `the_dance.c`, in `test_whole_dance.c`; and one in `RIGHT` that comes close to it. Then compile the largest file of `dances/` with the words as they were and as they are, by turns, twenty times or more: it may not take longer by more than a tenth.
- **See each new check fail once**, by `sh tests/try_fault.sh <file> '<sed expression>' <test>`. These were seen to, and the first is the fault of 31 December 2026:

  | File | Expression | Test |
  |---|---|---|
  | `src/shared/block_frame.h` | `s/if (as_built) bone_make/if (as_built \&\& h->size.x != 1) bone_make/` | `test_block`, and `same_as_before.sh` |
  | `src/shared/bone.h` | `s/_mm256_add_pd(two, _mm256_mul_pd(_mm256_set1_pd(outer->row\[i\]\[2\]), inner->registers\[2\]))/_mm256_fmadd_pd(_mm256_set1_pd(outer->row[i][2]), inner->registers[2], two)/` | `test_block` |
  | `src/shared/dance_code.c` | `s/ALWAYS = 17/ALWAYS = 16/` | `test_any_words` |
  | `src/shared/dance_words.h` | `s/? 1 : 1000/? 1 : 1/` | `test_dance_code` |
  | `src/shared/dance_words.h` | `s/__VA_OPT__(, EACH(AN_OPTION_ONCE, __VA_ARGS__))//` | `test_dance_code`, `test_whole_dance` |
  | `src/shared/dance_ways.h` | `s/struct hand_turned: 1)/struct hand_turned: 0)/` | `test_dance_code` |
  | `src/9_into_code/as_call.c` | `s/"-0\.0"/"-0"/` | `test_text_code`, `test_any_words` |
  | `src/9_into_code/whole_write.c` | `s/goes \&\& !n \&\& isdigit/goes \&\& n > 99 \&\& isdigit/` | `test_whole_dance` |
  | `src/9_into_code/into_code.c` | `s/are_numbers ? is != other_is/are_numbers ? (float)is != (float)other_is/` | `test_any_words` |
  | `src/shared/dance_ways.h` | `s/OWN_LEFT = { "own-left" }/OWN_LEFT = { "own-right" }/` | `test_text_and_code` |
  | `src/shared/faces_words.h` | `s/a_number(e.is), a_number(in.comes), a_number(in.goes)/a_number(e.is), a_number(in.goes), a_number(in.comes)/` | `test_any_words` |
  | `src/6_same/accepted.c` | `s/kept &= say_hers(/say_hers(/` | `test_same` |
  | `src/shared/free_frames.c` | `s/f <= t->open_again\[k\].last/f < t->open_again[k].last/` | `test_same` |

  Promise 3 was seen to fail on the real dance: a wish that turns Eldreda's head by 0.0001 degrees in Build 1, carried out with `--also-accepted`, was named by dancer, frame and bone. The test at 99.5 % that `same.exe "Build 1"` makes saw nothing wrong in it.
- Only once you have run all of step 2 on the new commit, and read step 1 against the code as it is there: put that commit in the place of `d1923f8`, in all three places of this file.

## What it covers, and how far

- **Every case in a stated scope:** all bones of the three in both outfits, hair and clothes too, in all 11,444 frames of the dense dance, 2,846 wishes of 33 kinds; all 888 wishes, moves, hangs, faces, look, sheet and clothes that ReDreaming Angel had when it became code; all frames that are accepted.
- **By the compiler:** how a bone lies in memory, by the static assertions in `bone.h`; calls that must not compile, in `test_dance_code`, `test_whole_dance` and `test_text_code`. What of a wrong call only a program finds, `dances/README.md` lists.
- **By made-up cases, thousands and not all:** from seed 122 3,600 wishes, a whole dance and its faces, with 300, 12 and 12 single numbers altered to see that it is noticed; a million threes of bones up to 5 m away; 1,755,000 bones of any kind, by the card and by C. A pass says that none of these failed, not that no other can.

**Not covered:**

- **The other steps**: `2_carry`, `3_clear`, `3_swing`, `4_join`. Changes there have only their own tests. How a chest gives way need not be the same on the card and in C to the last digit, and is not said to be.
- **`wish.exe`**: it works by the same code, but what it leaves out and what it solves (`--solve`) is held by `tests/2_wish` alone.
- **Weight outside Chorus 1**, and rounds without the graphics card on the dense dance (`WITHOUT_CARD=1 sh tests/same_as_before.sh` does these for both programs).
- **What is the same and wrong.** That the dance is as before says nothing of whether it was good. A fault that the earlier commit has too is not seen.
- **What the dance's code says today against yesterday**: whoever edits `dances/` means to. And what a changed word makes of the look in the viewer, but for where each stands.
- **Look, sheet and clothes** are held by lines written by hand and by the real ones, not by made-up ones.
- **Memory**: reads and writes beyond an array, and numbers beyond what an `int` holds.

**Known faults:** none. Two that these checks found on 31 December 2026 in the translator, `-0` in the faces and a name such as `-5`, were mended that day, and the made-up lines have both.

**The next step would be a verifier of C.** None is installed, and that is for the owner to decide. CBMC tries every input up to a bound on the code itself. It would be pointed first at `dance_code.c` with `dance_words.h`: the rooms `letters`, `words` and `whens`, and the buffers of 256 and 128 letters in `settle` and `put_words`, for any call at all. Then at `block_add` and `block_bone`: that no parent and no frame lies outside the block. Bit equality of floating point in long sums is too hard for it; that stays with the dense dance.
