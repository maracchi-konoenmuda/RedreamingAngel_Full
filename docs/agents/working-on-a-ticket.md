# Working on a ticket

For whoever builds, reviews or merges a ticket. A subagent does not see the session's memory: its brief points here, and adds only the ticket, the worktree and what is special about it. What the owner asks for in a request goes before this file.

## Private files

- `data\` lies in the main folder alone. From a worktree, give the viewer `--data "<main folder>\data"`, and only read there.
- The repo is public and the material is not: pictures of the dance and of the rehearsal video stay on this computer, out of commits, issues and pull requests.
- Pictures for the owner go into `build\pictures\issue-<number>\` of the worktree, and into the main folder's `build\pictures\` before the worktree is removed.
- Throw-away scripts lie in the session's scratchpad.

## Running the viewer

The owner works on this computer meanwhile.

- Every run is a hidden one (`src/5_play/README.md`, "Hidden runs"). An option that the viewer does not know opens an error box on the owner's screen, so give it only those of the README.
- If only a visible window can show something, ask the owner first.
- Speed is measured as "Measuring" there says, one run at a time. Look first whether a game, a build or a test is running, in other sessions too, and wait for it to end.
- One single long halt in a measurement: see how busy the SSD is before looking for the fault in the viewer. That was the cause once.
- Stop only programs that you started, by their process id.

## Building and testing

- A test counts once it was seen to fail: put its fault in, see it fail, take the fault out.
- Done means: unless only text files changed, `test.cmd` ends with `0 of <all> tests failed` on the very commit that is handed over, so run it again after merging something in.
- When a test fails, copy `build\tests\<test>.txt` at once: the next run writes over it. A failure that does not come back goes into #43, with the test's name.
- `build.cmd` stops at the first fault and leaves the tests after it unbuilt: a test program that is missing means that the build failed.
- The files in the working folder have CRLF. A script that edits one keeps that.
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
