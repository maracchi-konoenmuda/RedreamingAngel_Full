# A third model reads the fingers

WiLoR reads the hands of the dancers from the rehearsal video, beside SAM 3.1 and GEM-X. It is trusted with how the fingers bend and spread, and with nothing else by itself. The owner allowed it on 30 December 2026.

**Why.** Hands in our dance closed too quickly, without anything that leads there: of 114 openings and closings that a dancer's could be found for, 29 were at least 40 % quicker than the dancer's. Lines `fingers` say where a hand gets to and in how many frames, but not how it goes there. GEM-X reads bodies, and its fingers are next to nothing. WiLoR looks at each hand by itself.

**What it is trusted with**

- How far each of the four fingers bends at its three joints, and how far they are spread. The change `read-fingers` goes by that.
- A second opinion on which way a palm looks, for whoever judges a hand by eye. No program goes by it.

**What it is not trusted with**

- **Single frames.** They flip, by 50 degrees and more. So a median over 9 frames comes first, then a bell of 2.2 frames, forwards and backwards alike, so that nothing comes late. What is misread for longer than that comes through: hands that seemed to open or curl for a moment and did not. `build\tools\check.exe` names them, as hands that go quicker than the animators have them.
- **Hands that it does not see.** It answers all the same. Each hand is therefore cut out in three sizes in every fourth frame. Where the palms of these answers lie more than 35 degrees apart, or the hand was not read, its share fades out within 12 frames, and what the lines above say holds.
- **Fingers that point at the camera, or lie behind another hand.** They come out curled though they are straight, and all three sizes agree on it, so no program notices: a finger at the cheek, two hands that make a bowl. No line `read-fingers` goes there. Whoever writes one looks at the pictures.
- **How far away a hand is**, or where: that is told by the bodies.
- **The last bit of a fist.** It stops at some 80 to 85 degrees a joint, where ours go to 90 or 95. So what is beyond 45 degrees is stretched by 1.3.
- **The thumb.** Its bones are laid out otherwise than ours. Tried in the first pictures, a thumb that the dancer holds square to the pointing finger stood too close to it. The lines above keep it.

**How it is kept.** The model, its Python and its weights lie in `data/`, and `src/1_hands/hands.py` only starts it ([ADR 0002](0002-everything-in-c-but-the-models.md)). It is refused any connection. WiLoR may be used by CC BY-NC-ND, and the hand model in it, MANO, only by those who registered: both are used privately here, for nothing that is sold, and nothing of them is handed on. No commit holds any of it.
