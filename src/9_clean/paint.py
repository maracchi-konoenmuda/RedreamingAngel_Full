"""paint.py: asks a picture model of Google's to paint on one cut-out at a time, and nothing more: what is asked, and whether an answer may be used, is decided in C.

In:     folders that build/tools/clean.exe --ask made: cloth.png, mask.png and ask.txt; for sending, the owner's key in the environment as GEMINI_API_KEY
Out:    in each folder returned.png, if one of at most three answers may be used, and every answer, as answer-1.png and so on; beside these folders sent.txt, what was sent when and for how many
        dollars, and what became of it, also if nothing came back
Test:   tests/test_launcher.sh

    python src/9_clean/paint.py <folder> ...                            says what would be sent and what it costs. Nothing is sent
    python src/9_clean/paint.py --send --most <dollars> <folder> ...    sends it, and stops before more than that is spent on these places in all, whatever was sent for them before included

--look, --dance and --data, each with a path, are handed on to clean.exe, which has to ask for the same thing now, or nothing is sent.
What may be sent at all: docs/adr/0007-what-a-painting-model-may-be-sent.md.
"""

import base64
import contextlib
import hashlib
import http.client
import json
import math
import os
import pathlib
import re
import struct
import subprocess
import sys
import time
import urllib.error
import urllib.request

WHERE = "https://generativelanguage.googleapis.com/v1beta/interactions"
MODEL = "gemini-nano-banana-3"
SIZES = {1024: ("1K", 0.0336), 2048: ("2K", 0.0504)}  # pixels both ways: Google's word for it, and dollars for an answer by its price list of December 2026
BESIDES = 0.02  # dollars that are counted for each answer besides: the two pictures and the words that are sent, and what the model thinks
TRIES = 3  # times that one place is sent, ever, whatever comes back and whatever its folder is called; then the game's own colors stay
RECORD = "sent.txt"  # beside the folders, so that it outlives them
SENT = "sent to"  # how a line of it begins, behind its time, for each of these times
BUSY = "sending"  # a file beside the folders, there as long as a run sends
AS_NOW = "is as it would be asked for now"  # how clean.exe --ask ends its line about a folder that holds what the text asks for (ask.c)
HANDED_ON = ("--look", "--dance", "--data")
PATIENCE = 300  # s for one answer
HEARD = 400  # letters of what is said along with a refusal: enough for its reason
LISTENS = 1 << 16  # bytes of it that are read
CLEAN = pathlib.Path(__file__).resolve().parents[2] / "build" / "tools" / "clean.exe"


class Stop(Exception):
    """What went wrong, in words for whoever started it."""


def key_of(environment):
    """The owner's key. One that cannot be a key is not shown either: what is wrong with it is said without it."""
    key = environment.get("GEMINI_API_KEY", "").strip()
    if key and not all("!" <= letter <= "~" for letter in key):
        raise Stop("GEMINI_API_KEY holds something that no key has, such as a blank or a new line within it. Nothing was sent.")
    return key


class NoWayAround(urllib.request.HTTPRedirectHandler):
    """The key goes to the one address above, and to no other that it names."""

    def redirect_request(self, *_):
        return None


def side_of(folder):
    sides = []
    for name in ("cloth.png", "mask.png"):
        head = (folder / name).read_bytes()[:24]
        if head[:8] != b"\x89PNG\r\n\x1a\n":
            raise Stop(f"{folder / name} is no .png")
        sides += struct.unpack(">II", head[16:24])
    if len(set(sides)) != 1 or sides[0] not in SIZES:
        raise Stop(f"{folder}: cloth.png and mask.png have to be of one size, {' or '.join(map(str, SIZES))} pixels both ways, as clean.exe --ask makes them")
    return sides[0]


def picture(folder, name, is_what):
    data = base64.b64encode((folder / name).read_bytes()).decode()
    return {"type": "image", "mime_type": "image/png", "data": data, "annotations": [{"type": "image_metadata", "reference_type": is_what}]}


def request_of(folder):
    words = (folder / "ask.txt").read_text(encoding="utf-8")
    return {
        "model": MODEL,
        "store": False,
        "input": [picture(folder, "cloth.png", "base_image"), picture(folder, "mask.png", "mask"), {"type": "text", "text": words}],
        "response_format": {"type": "image", "mime_type": "image/png", "aspect_ratio": "1:1", "image_size": SIZES[side_of(folder)][0]},
        "generation_config": {"thinking_level": "minimal"},
    }


def send(asked, key):
    """The answer's picture. What the model thought up on its way lies in steps of another type."""
    headers = {"x-goog-api-key": key, "Content-Type": "application/json"}
    call = urllib.request.Request(WHERE, json.dumps(asked).encode(), headers, method="POST")
    try:
        with urllib.request.build_opener(NoWayAround).open(call, timeout=PATIENCE) as came:
            answer = json.load(came)
    except urllib.error.HTTPError as wrong:
        said = wrong.read(LISTENS).decode("utf-8", "replace").replace(key, "<the key>")  # before it is cut off: of a key that lies across the cut a part would stay
        raise Stop(f"it was turned down with {wrong.code}: {said[:HEARD]}") from None
    except (OSError, ValueError, http.client.HTTPException) as wrong:
        raise Stop(f"no answer came: {wrong}") from None
    if answer.get("status") != "completed":
        raise Stop(f"it did not paint: {answer.get('status')} {json.dumps(answer.get('errors', ''))}")
    blocks = [block for step in answer.get("steps", []) if step.get("type") == "model_output" for block in step.get("content", [])]
    pictures = [block["data"] for block in blocks if block.get("type") == "image" and block.get("mime_type") == "image/png"]
    if not pictures:
        raise Stop("the answer holds no .png")
    return base64.b64decode(pictures[-1])


def clean(*words):
    """Whether clean.exe ends well, and what it says."""
    done = subprocess.run([str(CLEAN), *map(str, words)], capture_output=True, text=True, encoding="utf-8", creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    return done.returncode == 0, done.stdout.strip()


def judge(folder):
    """Whether returned.png may be used, and what clean.exe says of it."""
    return clean("--judge", folder)


def check_as_now(folders, handed_on):
    """A folder may be older than the text: then it could hold what was closed since."""
    right, says = clean("--ask", *handed_on)
    if not right:
        raise Stop(f"clean.exe --ask: {says}\nNothing was sent.")
    asked = [line.split()[1] for line in says.splitlines() if line.rstrip().endswith(AS_NOW)]
    for folder in folders:
        if not any(folder.resolve().as_posix().endswith(f"/{name}") for name in asked):
            raise Stop(f"{folder}: no line of the text asks for this now. Nothing was sent.")


def note(folder, words):
    with open(folder.resolve().parent / RECORD, "a", encoding="utf-8") as out:
        out.write(f"{time.strftime('%Y-%m-%d %H:%M:%S')}  {words}\n")


def mark_of(folder, name="cloth.png"):
    """What a file holds, in few letters. That of the cut-out stands for its place on the clothes."""
    return hashlib.sha256((folder / name).read_bytes()).hexdigest()[:16]


def spent_on(folder):
    """The dollars that were counted for each time that this place was sent, from whichever folder."""
    record = folder.resolve().parent / RECORD
    words = record.read_text(encoding="utf-8") if record.exists() else ""
    return [float(dollars) for dollars in re.findall(rf"^\S+ \S+  {SENT} \S+ for ([\d.]+) dollars: cloth\.png {mark_of(folder)} ", words, re.MULTILINE)]


def is_done(folder):
    return (folder / "returned.png").exists() or len(spent_on(folder)) >= TRIES


@contextlib.contextmanager
def alone(folders):
    """Two runs at a time would each count without the other."""
    busy = []
    try:
        for beside in sorted({folder.resolve().parent for folder in folders}):
            try:
                os.close(os.open(beside / BUSY, os.O_CREAT | os.O_EXCL | os.O_WRONLY))
            except FileExistsError:
                raise Stop(f"{beside / BUSY} is there: another run is sending. If none is, one was broken off: delete that file. Nothing was sent.") from None
            busy.append(beside / BUSY)
        yield
    finally:
        for file in busy:
            file.unlink()


def ask(folder, key, left):
    """Asks until an answer may be used. Gives back what is left of the money."""
    asked = request_of(folder)
    costs = SIZES[side_of(folder)][1] + BESIDES
    marks = " ".join(f"{name} {mark_of(folder, name)}" for name in ("cloth.png", "mask.png", "ask.txt"))
    while not is_done(folder):
        if costs > left:
            raise Stop(f"{folder}: stopped, as one more answer would cost more than what is left of the limit")
        left -= costs
        number = len(spent_on(folder)) + 1
        note(folder, f"{SENT} {MODEL} for {costs:.4f} dollars: {marks} from {folder.name}")
        try:
            came = send(asked, key)
        except Stop as why:
            says = str(why).replace(key, "<the key>")
            note(folder, f"{folder.name}: nothing came back: {says}")
            raise Stop(f"{folder}: {says}") from None
        (folder / f"answer-{number}.png").write_bytes(came)
        (folder / "returned.png").write_bytes(came)
        right, says = judge(folder)
        note(folder, f"{folder.name}, answer-{number}.png: {says}")
        print(f"{folder}: answer {number}: {says}", flush=True)
        if right:
            return left
        (folder / "returned.png").unlink()
    print(f"{folder}: it was sent {TRIES} times, and no answer may be used. The game's own colors stay")
    return left


def dollars_of(word):
    try:
        dollars = float(word)
    except ValueError:
        dollars = math.nan
    if not 0 < dollars < math.inf:
        raise Stop(f"--most needs a number of dollars above 0, such as 1, and not \"{word}\". Nothing was sent.")
    return dollars


def main(words):
    send_it, most, folders, handed_on = False, None, [], []
    words = list(words)
    while words:
        word = words.pop(0)
        if word == "--send":
            send_it = True
        elif word == "--most" and words:
            most = dollars_of(words.pop(0))
        elif word in HANDED_ON and words:
            handed_on += [word, words.pop(0)]
        elif word.startswith("--"):
            raise Stop(__doc__)
        elif pathlib.Path(word).resolve() not in [folder.resolve() for folder in folders]:
            folders.append(pathlib.Path(word))
    if not folders:
        raise Stop(__doc__)
    in_all, open_ones = 0, [folder for folder in folders if not is_done(folder)]
    for folder in folders:
        if folder not in open_ones:
            print(f"{folder}: has its answer already, or this place was sent {TRIES} times")
            continue
        side, tries = side_of(folder), TRIES - len(spent_on(folder))
        in_all += tries * (SIZES[side][1] + BESIDES)
        print(f"{folder}: one cut-out of {side} by {side} pixels, its mask and {len((folder / 'ask.txt').read_text(encoding='utf-8'))} letters; it is sent {tries} times at most")
    before = sum(sum(spent_on(folder)) for folder in {mark_of(folder): folder for folder in folders}.values())
    print(f"{len(open_ones)} pictures to be painted, {in_all:.2f} dollars if every one of them is sent as often as that; {before:.2f} dollars were counted for these places before")
    if not send_it:
        print("Nothing was sent. That takes --send and --most <dollars>, and the owner's yes.")
        return
    key = key_of(os.environ)
    if not key or most is None:
        raise Stop("To send, the key has to be in the environment as GEMINI_API_KEY, and --most has to say how many dollars may be spent. Nothing was sent.")
    if not open_ones:
        return
    with alone(open_ones):
        check_as_now(open_ones, handed_on)
        left = most - sum(sum(spent_on(folder)) for folder in {mark_of(folder): folder for folder in folders}.values())    # counted again: another run may have ended just now
        for folder in open_ones:
            left = ask(folder, key, left)


if __name__ == "__main__":
    try:
        main(sys.argv[1:])
    except Stop as wrong:
        sys.exit(str(wrong))
