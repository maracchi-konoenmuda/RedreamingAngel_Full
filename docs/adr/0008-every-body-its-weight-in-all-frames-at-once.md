# Every body its weight, in all frames at once

A step of its own, `weigh.exe`, gives the dancers their weight, after what is read from the video is carried over and changed, and before arms, hair and clothes are worked out from the body. It looks at all dancers and all frames of a stretch at once: who jumps flies, who stands does so over their feet, feet stay where they stand, and nothing goes through anything. On 28 December 2026 the owner wished for the dance to be made great, and for CUDA to be used greatly.

One camera sees badly how far away somebody is. So a body in the video leaned and jumped rightly, and ours was pulled back in the air by 20 cm, stood behind its feet, or had both feet leap in two frames. Each of these had been mended by hand, one place after another, and each mend had to be found by somebody's eye first.

**A limit, and no taste.** Nothing pulls as long as a body can do it. So whatever is sound stays to the last bit, accents and stops too. The limits come from what the game's animators made, Drop 1 first ([ADR 0005](0005-the-animators-clips-are-the-golden-standard.md)), and from how things fall. `weigh.exe --measure` says for any draft where it is beyond them. By it Drop 1 has one fault, which `check.exe` finds there too: the tips of a shoe 1.3 cm in the floor for two frames.

**All frames at once, and not one after another.** To fly rightly at the top of a jump she has to leave the floor otherwise a third of a second before. Whoever goes from frame to frame finds that out too late, and whoever evens out afterwards takes the accent along. Here all frames and all faults are one question: which are the least changes by which all springs together pull the least. It is the method of least squares, with conjugate gradients in each round; what each number would have to be if it were alone is solved for all frames beforehand, so that a change goes through the whole stretch in one round. Simpler ways that let each frame give way to its neighbours need thousands of rounds for that.

**Standing goes by time.** To ask in each frame whether the weight is over the feet calls every step a fault; the animators' own dance is beyond that in many frames. Whoever stands is a pendulum the wrong way up, and may be beyond their feet for a moment if a foot comes in time. So where her feet are counts over some half a second, most in the frame itself.

**What it costs.** Limits are no understanding: what is possible and dull, or possible and not in the video, it does not see. The pose of a limb that was read wrongly is still for the lines `change`. The round pieces that a body is taken for are coarse; `clear.exe` still looks at each triangle afterwards. What is accepted is not touched. And there is one more step, some seconds with the graphics card and the longer without it, with the same bytes ([ADR 0004](0004-cuda-for-very-many-questions.md)).

What was turned down: a model learned from clips, as it cannot say why it changes something, and nobody can hold it to staying bit by bit; and a game's physics engine, as its bodies fall where the forces take them, and a dancer goes where the dance does.

How it is done: [`src/2_weigh/README.md`](../../src/2_weigh/README.md).
