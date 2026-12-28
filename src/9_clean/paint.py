"""paint.py: asks a picture model of Google's to paint on one cut-out at a time, and nothing more: what is asked, and whether an answer may be used, is decided in C.

In:     folders that build/clean.exe --ask made: piece.png, mask.png and ask.txt; for sending, the owner's key in the environment as GEMINI_API_KEY
Out:    in each folder returned.png, if one of at most three answers may be used; every answer, as answer-1.png and so on; sent.txt, what was sent when, and what became of it
Test:   tests/test_launcher.sh

    python src/9_clean/paint.py <folder> ...                            says what would be sent and what it costs. Nothing is sent
    python src/9_clean/paint.py --send --most <dollars> <folder> ...    sends it, and stops before more than that is spent

What may be sent at all: docs/adr/0007-what-a-painting-model-may-be-sent.md.
"""

import base64
import hashlib
import json
import os
import pathlib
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
TRIES = 3  # answers for one folder, ever; then the game's own colors stay
PATIENCE = 300  # s for one answer
CLEAN = pathlib.Path(__file__).resolve().parents[2] / "build" / "clean.exe"


class Stop(Exception):
    """What went wrong, in words for whoever started it."""


class NoWayAround(urllib.request.HTTPRedirectHandler):
    """The key goes to the one address above, and to no other that it names."""

    def redirect_request(self, *_):
        return None


def side_of(folder):
    sides = []
    for name in ("piece.png", "mask.png"):
        head = (folder / name).read_bytes()[:24]
        if head[:8] != b"\x89PNG\r\n\x1a\n":
            raise Stop(f"{folder / name} is no .png")
        sides += struct.unpack(">II", head[16:24])
    if len(set(sides)) != 1 or sides[0] not in SIZES:
        raise Stop(f"{folder}: piece.png and mask.png have to be of one size, {' or '.join(map(str, SIZES))} pixels both ways, as clean.exe --ask makes them")
    return sides[0]


def picture(folder, name, is_what):
    data = base64.b64encode((folder / name).read_bytes()).decode()
    return {"type": "image", "mime_type": "image/png", "data": data, "annotations": [{"type": "image_metadata", "reference_type": is_what}]}


def request_of(folder):
    words = (folder / "ask.txt").read_text(encoding="utf-8")
    return {
        "model": MODEL,
        "store": False,
        "input": [picture(folder, "piece.png", "base_image"), picture(folder, "mask.png", "mask"), {"type": "text", "text": words}],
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
        said = wrong.read(400).decode("utf-8", "replace").replace(key, "<the key>")
        raise Stop(f"it was turned down with {wrong.code}: {said}") from None
    except (OSError, ValueError) as wrong:
        raise Stop(f"no answer came: {wrong}") from None
    if answer.get("status") != "completed":
        raise Stop(f"it did not paint: {answer.get('status')} {json.dumps(answer.get('errors', ''))}")
    blocks = [block for step in answer.get("steps", []) if step.get("type") == "model_output" for block in step.get("content", [])]
    pictures = [block["data"] for block in blocks if block.get("type") == "image" and block.get("mime_type") == "image/png"]
    if not pictures:
        raise Stop("the answer holds no .png")
    return base64.b64decode(pictures[-1])


def judge(folder):
    """Whether returned.png may be used, and what clean.exe says of it."""
    done = subprocess.run([str(CLEAN), "--judge", str(folder)], capture_output=True, text=True, encoding="utf-8", creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    return done.returncode == 0, done.stdout.strip()


def note(folder, words):
    with open(folder / "sent.txt", "a", encoding="utf-8") as out:
        out.write(f"{time.strftime('%Y-%m-%d %H:%M:%S')}  {words}\n")


def ask(folder, key, left):
    """Asks until an answer may be used. Gives back what is left of the money."""
    asked = request_of(folder)
    costs = SIZES[side_of(folder)][1] + BESIDES
    sums = " ".join(f"{name} {hashlib.sha256((folder / name).read_bytes()).hexdigest()[:16]}" for name in ("piece.png", "mask.png", "ask.txt"))
    for number in range(answers_of(folder) + 1, TRIES + 1):
        if costs > left:
            raise Stop(f"{folder}: stopped, as one more answer would cost more than what is left of the limit")
        left -= costs
        note(folder, f"sent to {MODEL}: {sums}")
        came = send(asked, key)
        (folder / f"answer-{number}.png").write_bytes(came)
        (folder / "returned.png").write_bytes(came)
        right, says = judge(folder)
        note(folder, f"answer-{number}.png: {says}")
        print(f"{folder}: answer {number}: {says}", flush=True)
        if right:
            return left
        (folder / "returned.png").unlink()
    print(f"{folder}: none of {TRIES} answers may be used, so the game's own colors stay")
    return left


def answers_of(folder):
    return len(list(folder.glob("answer-*.png")))


def main(words):
    send_it, most, folders = False, None, []
    words = list(words)
    while words:
        word = words.pop(0)
        if word == "--send":
            send_it = True
        elif word == "--most" and words:
            most = float(words.pop(0))
        elif word.startswith("--"):
            raise Stop(__doc__)
        else:
            folders.append(pathlib.Path(word))
    if not folders:
        raise Stop(__doc__)
    open_ones = [folder for folder in folders if not (folder / "returned.png").exists() and answers_of(folder) < TRIES]
    in_all = 0
    for folder in folders:
        if folder not in open_ones:
            print(f"{folder}: has its answers already")
            continue
        side, tries = side_of(folder), TRIES - answers_of(folder)
        in_all += tries * (SIZES[side][1] + BESIDES)
        print(f"{folder}: one cut-out of {side} by {side} pixels, its mask and {len((folder / 'ask.txt').read_text(encoding='utf-8'))} letters; {tries} answers at most")
    print(f"{len(open_ones)} pictures to be painted, {in_all:.2f} dollars if every one of them needs all its answers")
    if not send_it:
        print("Nothing was sent. That takes --send and --most <dollars>, and the owner's yes.")
        return
    key = os.environ.get("GEMINI_API_KEY", "")
    if not key or most is None:
        raise Stop("To send, the key has to be in the environment as GEMINI_API_KEY, and --most has to say how many dollars may be spent. Nothing was sent.")
    for folder in open_ones:
        most = ask(folder, key, most)


if __name__ == "__main__":
    try:
        main(sys.argv[1:])
    except Stop as wrong:
        sys.exit(str(wrong))
