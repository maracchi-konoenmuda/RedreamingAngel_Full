# RedreamingAngel_Full

## File access

Do not look into any other files or folders in `C:\Users\zhipe\Desktop\Claude` unless the user instructs you to. Only this project's own folder, `C:\Users\zhipe\Desktop\Claude\12-26-2026 RedreamingAngel_Full`, is in scope. This covers reading, listing and searching, by any tool, shell command or subagent.

## Keeping the repo clean

- Work on one ticket per session. Its branch and worktree are both named `issue-<number>-<short-name>`, such as `issue-12-status-bar`.
- Keep one current version of each file. Experiments go outside the repo and are deleted when their ticket closes.
- Our own code is C and HLSL, and CUDA in `src/card/`, for what is asked of the graphics card (`docs/adr/0004-cuda-for-very-many-questions.md`). Only the launchers of the AI models are Python (`docs/adr/0002-everything-in-c-but-the-models.md`).
- Every code file opens with what it does, `In:`, `Out:` and `Test:`. Every folder in `src/` has a `README.md`.
- `data/` is private and `build/` can be made again; neither is ever committed. A new result in `data/` gets its line in `docs/data-list.md`: what made it, and whether the owner accepted it.
- `.githooks/pre-commit` checks this. Never go around it. In a new clone, switch it on with `git config core.hooksPath .githooks`.

## Working here

- Before you build, run, measure or merge, or brief a subagent: `docs/agents/working-on-a-ticket.md`.
- Before you change a movement, judge one, or show one to the owner: `docs/how-the-three-dance.md`, what the owner has settled about hands, feet, gaze and faces, and the ten rules of `docs/adr/0011-held-against-the-dancer-before-the-owner-sees-it.md`.
- Compute on the graphics card, an NVIDIA RTX 5090, and not on the processor alone: whatever asks the same of many frames, points, pixels or poses goes to it in CUDA, and large matrix products to its tensor cores. The processor keeps what is small or goes step by step. This holds for trials and measurements too. How: `docs/adr/0004-cuda-for-very-many-questions.md` and `docs/adr/0010-all-frames-at-once-as-matrices.md`.
- Before you review a change: `CODING_STANDARDS.md`.
- Whenever you judge something by eye: look yourself, enlarged and frame by frame, and ask no outside service. How far a dancer reaches and which way a part faces, take from the depth and facing maps, in the order of `docs/adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md`.
- Whatever is heavy on the graphics card watches its memory and ends itself when all programs together hold more than 30.5 GB.
- To compare look or swing with the earlier viewer: `docs/agents/earlier-viewer.md`.

## Agent skills

### Issue tracker

Issues and specs live as GitHub Issues in `maracchi-konoenmuda/RedreamingAngel_Full`, via the `gh` CLI. See `docs/agents/issue-tracker.md`.

### Triage labels

The five default labels: `needs-triage`, `needs-info`, `ready-for-agent`, `ready-for-human`, `wontfix`. See `docs/agents/triage-labels.md`.

### Domain docs

Single-context: one `GLOSSARY.md` and `docs/adr/` at the repo root. See `docs/agents/domain.md`.
