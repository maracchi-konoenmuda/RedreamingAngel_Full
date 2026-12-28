# The animators' clips are the golden standard, and we learn from them first

The whole dance shall be as alive as what the game's animators made for the Sunbringers. For quick moments that is Drop 1. For calm ones it is their other clips: standing, moods, posing for a photo. There are some five minutes of them for each of the three, and each is held against their own. The owner decided it on 27 December 2026.

**Who decides what.** The video says which pose, where, and on which beat. The clips say how alive it is. The owner's eye stands above both. "Calm" means as calm as the standing clips, and not motionless.

**What is taken from where.** Fingers, faces, breathing and sway may be copied from the clips. Body, arms and feet come from the video. A hand shape may be borrowed from another Sunbringer; a face or a way of standing never, as that is the character. Clips of combat only teach how hair and ornaments swing. The two accepted drops stay as they are, but for how lively a face is, the animators' clip counts.

**Why.** We measured all three. In the Intro and in Verse 1 every finger stood still. In the clips of moods, with the body about as quick as in the Intro, fingers turn at 56 to 122 degrees a second. Lindverne hardly moved at all while standing. Eight researchers had looked for new models, and none of them proposed to learn from the calm clips.

**Considered**

- *Another model to read the video:* none was shown to be better for us. SAM 3.1 and GEM-X stay.
- *Models that invent movement* (Kimodo, MotionBricks): none is shown to make sharp dance. They are tried on moves of Drop 1 that we know. What beats a plain curve there may be used wherever in the dance a dancer is hidden, and on the ways into and out of the game's dance (#59).
- *Bringing every section to the speed of Drop 1:* refused. Shaking hands would pass and calm would be punished. The numbers are an alarm, never the goal.

**What it costs**

- Python may now also learn: it reads the clips, finds numbers and writes them into a text file. The dance itself is still made by C and CUDA alone. This changes [ADR 0002](0002-everything-in-c-but-the-models.md) in that one point.
- Hands and a simple face come with each section, from #23 on. Only the singing is left for #36.
- What is copied from the clips belongs to the game. It lies in `data/` and never in the repo.
