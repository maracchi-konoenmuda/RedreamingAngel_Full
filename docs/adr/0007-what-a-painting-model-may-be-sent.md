# What a painting model may be sent

All models and pictures of this project stay on this computer, but for what [ADR 0006](0006-gemini-as-a-second-pair-of-eyes.md) lets a model look at, which is set aside since 31 December 2026. The owner asked for a second exception on 28 December 2026: Google's picture model Nano Banana 3 may paint finer detail into the clothes' colors where the graphics card cannot work it out ([ticket #76](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/76)). This says what may go there and how.

**Nothing has been sent so far.** Each round needs the owner's yes of its own: which places, how many pictures, how many dollars at most. A yes to one round is none to the next.

**What may be sent**

- One rectangle cut out of one piece of cloth on a texture, its mask, and the words of what to paint. It is a quarter of the texture at most. Never a whole texture, a figure, a face, or anything of the rehearsal video.
- Skin, also where its color goes on into the gap beside a piece, hair, faces, and all that the text of the clothes leaves alone, such as what is worn on the hips, are covered with plain grey before the picture is written. So are other pieces that lie in the rectangle, and all that lies beside it. What the texts in `dances/` leave alone stays covered in every trial too, whichever dance's text it names.
- `clean.exe --ask` puts this together in a folder, and everybody can look at it before anything goes out. `paint.py` sends the three files of that folder and nothing else, and only if the text would ask for exactly that at this moment: a place that was closed since then does not go out from an old folder.

**How**

- With a paid key of the owner's: for these Google's terms say that prompts and answers are not used to improve its products. The request asks Google to keep nothing. The key is read from the environment and stands in no file, log or commit; it goes to one address, and is not taken along if that one leads elsewhere.
- `paint.py` says what would be sent and what it costs, and sends only with `--send` and a limit in dollars. The limit is for these places in all, however often it is started. It sends one place three times at most, whatever comes back and whatever its folder is called, and never from two runs at a time.
- What was sent when, and what became of it, stands in `sent.txt` beside the folders, and every answer in the folder it is for. All of it stays in `data/`.

**The model paints and does not judge.** An answer is taken only inside the mask, going over into the old colors within its last 3 pixels, and only if `clean.exe --judge` finds that nothing has moved, no light was painted on, the palette is the same, the lines are as sharp, and nothing is changed where nobody asked. Else the game's own colors stay. It is never pushed into place. Whether it is any good says the owner, old beside new.

**Why at all.** The survey of all clothes found stairs along edges, which the card takes out, and next to no banding. A weave or a stitch that was never in the texture cannot be worked out, it can only be painted. Whether that is wanted, on which clothes, is for the owner to say after seeing what the card alone makes.

What this cannot promise: no one here has seen what Google does with a picture beyond what it says. Whoever minds that for a piece of clothing leaves its line out of the text.
