# Working on a ticket

For whoever builds, reviews or merges a ticket. A subagent does not see the session's memory: its brief points here, and adds only the ticket, the worktree and what is special about it. What the owner asks for in a request goes before this file.

## Private files

- `data\` lies in the main folder alone. From a worktree, give the viewer `--data "<main folder>\data"`, and only read there.
- The repo is public and the material is not: pictures of the dance and of the rehearsal video stay on this computer, out of commits, issues and pull requests. There is one exception: only after the owner's yes to that round, a cut-out of cloth for a model that paints ([ADR 0007](../adr/0007-what-a-painting-model-may-be-sent.md)).
- Pictures for the owner go into `build\pictures\issue-<number>\` of the worktree, and into the main folder's `build\pictures\` before the worktree is removed.
- Throw-away scripts lie in the session's scratchpad.

## Running the viewer

The owner works on this computer meanwhile.

- Every run is a hidden one (`src/5_play/README.md`, "Hidden runs"). An option that the viewer does not know opens an error box on the owner's screen, so give it only those of the README.
- If only a visible window can show something, ask the owner first.
- Speed is measured as "Measuring" there says, one run at a time. Look first whether a game, a build or a test is running, in other sessions too, and wait for it to end.
- One single long halt in a measurement: see how busy the SSD is before looking for the fault in the viewer. That was the cause once.
- Stop only programs that you started, by their process id.

## Judging by eye

- Look yourself, enlarged and frame by frame, from the front, the side and behind. No outside service is asked ([ADR 0006](../adr/0006-gemini-as-a-second-pair-of-eyes.md) is set aside).
- How far something reaches and which way it faces: the depth and facing maps, by [ADR 0013](../adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md). How to read them: [`docs/data-list.md`](../data-list.md#the-depth-and-facing-maps). What the owner asked for and what the picture shows come before them.

## Before the first line of a section

The owner reads the hands once, before a section is made, and not after it:

1. `build\tools\poses.exe "<section>" --into "build\pictures\issue-<number>\<section>"` finds the poses that the dancers hold, and cuts out their hands.
2. Look at every cut, and fill in `poses.txt` beside them from the pictures alone. Where it cannot be told, write that.
3. The same command with `--words "build\pictures\issue-<number>\<section>\poses.txt"` lays out the pages `poses 1.png` and so on. Show them to the owner.
4. Put the answer into `poses.txt`. Only then write the first line of the section, and hold each hand against that text.

The pages show the rehearsal video and stay on this computer. More: `src/1_poses/README.md`.

## Changing a movement

By the ten rules of [ADR 0011](../adr/0011-held-against-the-dancer-before-the-owner-sees-it.md), towards what [`how-the-three-dance.md`](../how-the-three-dance.md) says. Before you show the owner anything, for each dancer:

- Knees, hips over the feet, facing of head and chest, and spread of the feet were held against the dancer's by numbers, and what differs was mended or is told.
- No knee or elbow bends to and fro where the dancer's does not.
- `build\tools\check.exe <section> --against <the accepted dance> --dance <the file .made of yours>` ends with 0: nothing is new. What is new was mended, or is told to the owner with the result. `make.exe` asks for it by itself, against the dance that it was given; if that was not the accepted one, ask again.
- You looked at each part of the body once, from the front and from the side.
- You went down `how-the-three-dance.md` line by line, and each holds in the frames you changed or is told.

## Writing and trying a wish

- The dance lies in `dances/redreaming-angel/`, as code ([ADR 0015](../adr/0015-a-dance-is-code-and-its-bones-are-one-block.md), [`dances/README.md`](../../dances/README.md)): `the_dance.c` says all of it from top to bottom, and has the files with the wishes carried out in its order. A wish is a call in one of them, such as `turn(ELDREDA, RIGHT_ARM, frames(2953, 3003), about(LEFT, 14), ease(15, 29));`. All kinds with their words: [`src/9_into_code/README.md`](../../src/9_into_code/README.md); how far each goes: [`src/2_change/README.md`](../../src/2_change/README.md).
- Write a wish as it comes; `build\tools\into_code.exe --tidy dances\redreaming-angel` then lays all of them in columns, and nobody does that by hand; `test.cmd` wants them so.
- `done(<a wish>);` keeps a wish that is in the dance already and accepted: it is there to be read, and nobody carries it out again.
- Put the owner's words as a remark above the wish that they asked for. A new file of wishes begins with `WISHES(<its name>)` and has to be named in two more: `wishes(<its name>);` in `the_dance.c`, in its place, and `void wishes_of_<its name>(struct dance_asks *asks);` in `names.h`.
- To try: `build\tools\wish.exe --open --text dances\redreaming-angel --dance <the dance that was carried over> "<section>"` once, then save the file and call `build\tools\wish.exe --text dances\redreaming-angel --pictures <file.png>`. It compiles what was changed by itself. A call that is only tried goes behind `--line`, with `'` for `"`; one with a `?` for a number behind `--solve`.
- The programs take the library that was compiled, and refuse one that is older than its code. So after a change run `build.cmd`, or for the dance alone `build\tools\into_code.exe --compile dances\redreaming-angel`.
- Beside a made dance lie its record, `<name>.made`, which is what `--dance` and `--against` take, and its code as it was then. Nobody writes in either.
- A path from the data folder may have at most 127 letters. So make a dance into a short one: `--into build\try\<name>`, or a short folder in the scratchpad.

## Building and testing

- `test.cmd test_dance` builds, and runs that test alone. If tests cannot be built, the build names each of them.
- Before you write anything that goes over the frames of a dance: all frames at once, as matrices on the card, by the seven rules of [ADR 0010](../adr/0010-all-frames-at-once-as-matrices.md).
- What the graphics card works out is trusted: no run of the tests without it, and no comparing it with C ([ADR 0004](../adr/0004-cuda-for-very-many-questions.md)).
- Whoever changes how bones are worked out, how wishes are carried out, or how a dance is written and read as code goes by the skill `verify-the-dance-stays-the-same` ([`.claude/skills/`](../../.claude/skills/verify-the-dance-stays-the-same/SKILL.md)): it says which files that is about, and what to run. `sh tests/same_as_before.sh` has the programs of the last commit and yours make a stress dance, dense in wishes over the whole song, and wants every byte the same. One section alone is too thin: a way that was 9e-10 mm off in Chorus 1 was 2.66 mm off there, and 464 mm once the dancers were given their weight.
- Whenever a dance was made anew: `build\tools\same.exe accepted --dance <its record>` ends with 0, before anybody is shown it and before `dances/` goes by its files. It holds every frame that the owner accepted, bit by bit ([`src/6_same/README.md`](../../src/6_same/README.md)).
- A test counts once it was seen to fail: `sh tests/try_fault.sh <file> '<sed expression>' <test>` puts a fault in, says whether the test saw it, and puts the file back. The test has to pass without the fault first. If the run was killed, call the script without words: until then `test.cmd` refuses. The script's first lines tell how to call it from PowerShell.
- Done means: unless only text files changed, `test.cmd` ends with `0 of <all> tests failed` on the very commit that is handed over, so run it again after merging something in.
- The last lines of a run name each failed test and the file that keeps its words.
- Files have LF, only `.cmd` files CRLF. A folder from before #46 needs this once, with a clean `git status`: `git rm -r -q --cached .`, then `git reset -q --hard`.
- An answer of the shell above some 30,000 characters is cut to its beginning. Read long files one by one with the Read tool.

## Git and GitHub

- Commit titles: `<Area>: <verb and what is different now> (#<ticket>)`, at most 70 characters, with an Area that `git log` already has. The body is a short list.
- All worktrees share one stash and one set of settings: put work aside in a commit, and leave the settings as they are.
- Subagents commit. Pushing, tickets and pull requests are the session's own.
- A pull request closes its ticket and leaves the spec, #1, open. The owner sees the result first and then says whether it may be merged.

## Merging, after the owner's yes

1. The tip of the branch is ahead of `origin/main`, and `test.cmd` passed on it.
2. `git push origin <tip>:refs/heads/main`, never by force. GitHub then marks the pull request as merged and closes its ticket. The owner wants this way, and not GitHub's own merge.
3. In the main folder: `git merge --ff-only origin/main`, then `build.cmd`, so that the owner can start the new viewer there.
4. Copy the pictures into the main folder, and compare the copy with the original.
5. If the worktree is clean, pushed and used by no other session: leave its folder, then remove it and its local branch. Windows cannot delete a folder in which a shell still stands. The branch on GitHub stays.
6. Tell the owner what was merged, updated and deleted.
