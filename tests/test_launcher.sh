#!/bin/sh
# test_launcher.sh: tries what the launchers of the AI models do by themselves, without a model. Those of the video keep to this computer, and leave no half file; that of the maps ends itself when the graphics card is too full;
#                   that of the painting model sends nothing unless it is told to, only what it is told to, and stops at its limit. A made-up server stands for the real one.
# In:     src/1_read/models.py, src/1_hands/hands.py, src/1_maps/maps.py, src/9_clean/paint.py, and any Python 3; without one it says so and passes, as nobody needs Python to build this project
# Out:    what was wrong; ends with 1 if anything was
# Run:    sh tests/test_launcher.sh

cd "$(dirname "$0" | tr '\\' '/')/.." || exit 1
python=$(command -v python || command -v python3) && "$python" -c "" 2>/dev/null || { echo "there is no Python here, so the launcher was not tried"; exit 0; }
here=build/tests/launcher
rm -rf "$here" && mkdir -p "$here" || exit 1
PYTHONDONTWRITEBYTECODE=1 "$python" - "$here" <<'END'
import os, socket, struct, sys, threading, zlib
sys.path.insert(0, "src/1_read")
import models

here, failed = sys.argv[1], 0
def check(right, what):
    global failed
    if not right:
        failed += 1
        print("FAILED:", what)

def refused(call):
    try:
        call()
    except OSError as wrong:
        return "may not reach out" in str(wrong)
    return False

models.stay_here()
check(os.environ.get("HF_HUB_OFFLINE") == "1", "the models are told that there is no network")
check(refused(lambda: socket.create_connection(("192.0.2.1", 80), 1)), "a connection to another computer is refused")
check(refused(lambda: socket.socket().connect(("192.0.2.1", 80))), "also by its number alone")
check(refused(lambda: socket.socket().connect_ex(("192.0.2.1", 80))), "also when only asked for an error's number")
check(refused(lambda: socket.getaddrinfo("example.invalid", 80)), "no name is looked up outside")
with socket.socket() as waits:
    waits.bind(("127.0.0.1", 0))
    waits.listen()
    with socket.create_connection(waits.getsockname(), 5):
        pass   # a program may talk to itself
    with socket.socket() as asks:
        check(asks.connect_ex(waits.getsockname()) == 0, "within this computer nothing is refused")

path = f"{here}/whole.people"
models.keep(path, b"SUN PEOP", b"abc", b"defg")
data = open(path, "rb").read()
check(data == struct.pack("<8sIII", b"SUN PEOP", 1, 27, zlib.crc32(b"abcdefg")) + b"abcdefg", "a file has the head that C reads, and what was put in")
try:
    models.keep(f"{here}/broken.people", b"SUN PEOP", b"abc", None)
except TypeError:
    pass
check(not os.path.exists(f"{here}/broken.people"), "a file that could not be put together is not there")

sys.path.insert(0, "src/1_hands")
import hands
cut = struct.pack("<ii3f", 7, 1, 100.5, 200.25, 64)
models.keep(f"{here}/some.cuts", b"SUN CUTS", struct.pack("<3i", 90, 20, 2), cut, cut)
check(hands.cuts_in(f"{here}/some.cuts") == (90, 20, [(7, 1, 100.5, 200.25, 64.0)] * 2), "the launcher of WiLoR reads what is to be cut out as C writes it")
open(f"{here}/half.cuts", "wb").write(open(f"{here}/some.cuts", "rb").read()[:-4])
try:
    hands.cuts_in(f"{here}/half.cuts")
    check(False, "and refuses a list that is not whole")
except SystemExit as wrong:
    check("no whole list" in str(wrong), "and refuses a list that is not whole")

sys.path.insert(0, "src/1_maps")
import maps
cuts = [(100, 384, 264, 432, 640), (104, 384, 264, 432, 640), (108, 384, 264, 432, 640), (102, 384, 264, 432, 640), (9000, 0, 0, 16, 16), (9002, 0, 0, 16, 16), (9004, 0, 0, 16, 16), (9010, 0, 0, 16, 16)]
models.keep(f"{here}/some.list", b"SUN MAPS", struct.pack("<2i", 1, len(cuts)), *(struct.pack("<5i", *cut) for cut in cuts))
check(maps.cuts_in(f"{here}/some.list") == (1, cuts), "the launcher of Marigold V2 reads what is to be made as C writes it")
open(f"{here}/half.list", "wb").write(open(f"{here}/some.list", "rb").read()[:-4])
try:
    maps.cuts_in(f"{here}/half.list")
    check(False, "and refuses a list that is not whole")
except SystemExit as wrong:
    check("no whole list" in str(wrong), "and refuses a list that is not whole")
pieces = maps.in_stretches(cuts)
check([[cut[0] for cut in piece] for piece in pieces] == [[100, 104, 108], [102], [9000, 9002, 9004], [9010]], "it fetches in one go what follows one another evenly, and jumps over what is there already")

def ended_by(lines):
    ends = []
    maps.watch.most = 0
    maps.watch(lines, ends.append)
    return ends
check("31.0 GB" in ended_by(["9000\n", "31232\n", "31744\n", "9000\n"])[0] and maps.watch.most == 31744, "it ends itself when all programs together hold more than 30.5 GB of the graphics card, and not at 30.5")
check("does not tell" in ended_by(["9000\n", "[Unknown Error]\n"])[0], "also when the card tells no number")
check(len(ended_by(["9000\n"])) == 1, "and when the watch itself has ended")
maps.SILENT = 0.2
quiet = threading.Event()
def says_no_more():
    yield "9000\n"
    quiet.wait(20)
check("nobody has told" in ended_by(says_no_more())[0], "and when nothing is told any more")
quiet.set()

real = os.fsync
def dies(_):
    raise KeyboardInterrupt
os.fsync = dies
try:
    models.keep(f"{here}/cut.people", b"SUN PEOP", b"abc")
except KeyboardInterrupt:
    pass
os.fsync = real
check(not os.path.exists(f"{here}/cut.people") and os.path.exists(f"{here}/cut.people.part"), "a file that was broken off has another name")
print("the launcher: %d failed" % failed)
sys.exit(failed != 0)
END
first=$?
mkdir -p "$here/paint" || exit 1
PYTHONDONTWRITEBYTECODE=1 "$python" - "$here/paint" <<'END'
import base64, contextlib, http.server, io, json, os, pathlib, struct, sys, threading
sys.path.insert(0, "src/9_clean")
import paint

here, failed = pathlib.Path(sys.argv[1]), 0
def check(right, what):
    global failed
    if not right:
        failed += 1
        print("FAILED:", what)

came, elsewhere, answers = [], [], []    # what the made-up server was asked, what was asked at another address, and what it answers next
class Server(http.server.BaseHTTPRequestHandler):
    def log_message(self, *_):
        pass
    def do_GET(self):
        elsewhere.append(self.path)
        self.send_response(200); self.end_headers()
    def do_POST(self):
        body = json.loads(self.rfile.read(int(self.headers["Content-Length"])))
        if self.path != "/paints":
            elsewhere.append(self.path)
        came.append((self.path, dict(self.headers), body))
        code, answer = answers.pop(0)
        said = json.dumps(answer).encode()
        self.send_response(code)
        if code == 302:
            self.send_header("Location", "/somewhere-else")
        self.send_header("Content-Length", str(len(said)))
        self.end_headers()
        self.wfile.write(said)

server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Server)
threading.Thread(target=server.serve_forever, daemon=True).start()
paint.WHERE = f"http://127.0.0.1:{server.server_address[1]}/paints"
KEY = "made-up-key-4711"

def png(side, last=b""):
    return b"\x89PNG\r\n\x1a\n" + struct.pack(">I4sII", 13, b"IHDR", side, side) + last
def folder_of(name, side=1024, place=None):
    folder = here / name
    folder.mkdir()
    (folder / "cloth.png").write_bytes(png(side, (place or name).encode()))
    (folder / "mask.png").write_bytes(png(side, b"mask"))
    (folder / "ask.txt").write_text("a finer weave", encoding="utf-8")
    return folder
def picture(data, kind="image/png"):
    return {"type": "image", "mime_type": kind, "data": base64.b64encode(data).decode()}
def painted(data):    # of several pictures the last counts, and none that was only thought
    return 200, {"status": "completed", "steps": [{"type": "model_output", "content": [{"type": "text", "text": "here"}, picture(b"first"), picture(data)]}, {"type": "thought", "content": [picture(b"thought")]}]}
def asks_all(*_):    # as clean.exe says it of every folder that is there
    return True, "\n".join(f"  some_texture          paint/{folder.name} {paint.AS_NOW}" for folder in here.iterdir() if folder.is_dir())
asks_now = asks_all
def record():
    return (here / "sent.txt").read_text(encoding="utf-8") if (here / "sent.txt").exists() else ""
def run(*words, key=KEY, takes=()):
    """What it said, and whether it stopped with a word of why. takes: the answers that are judged to be of use."""
    came.clear()
    os.environ.pop("GEMINI_API_KEY", None)
    if key:
        os.environ["GEMINI_API_KEY"] = key
    paint.clean = lambda *words: ((words[1] / "returned.png").read_bytes() in takes, "as the made-up judge says") if words[0] == "--judge" else asks_now(*words[1:])
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        try:
            paint.main([str(word) for word in words])
            return out.getvalue(), None
        except paint.Stop as why:
            return out.getvalue(), str(why)

one = folder_of("one")
said, why = run(one)
check(not came and why is None and "Nothing was sent" in said and "0.16 dollars" in said, "without --send it says what there is and what it costs, and sends nothing")
check(run("--send", "--most", "1", one, key=None)[1] and not came, "without a key nothing is sent")
check(run("--send", one)[1] and not came, "nor without a limit")

said, why = run("--send", "--most", "1", one, key="made-up\nkey-4711")
check(why and not came and "4711" not in why and "made-up" not in why, "a key with a new line in it is not sent, and not shown either")
answers[:] = [painted(b"no"), painted(b"yes")]
said, why = run("--send", "--most", "1", one, key=KEY + "\r\n", takes=(b"yes",))
check(why is None and len(came) == 2 and (one / "returned.png").read_bytes() == b"yes", "an answer that may not be used is asked for again")
check((one / "answer-1.png").read_bytes() == b"no" and (one / "answer-2.png").read_bytes() == b"yes", "and all answers are kept")
path, heads, body = came[0]; heads = {name.lower(): said for name, said in heads.items()}
whole = {name: base64.b64encode((one / name).read_bytes()).decode() for name in ("cloth.png", "mask.png")}
sent = [(part.get("annotations", [{}])[0].get("reference_type"), part.get("data") or part.get("text")) for part in body["input"]]
check(sent == [("base_image", whole["cloth.png"]), ("mask", whole["mask.png"]), (None, "a finer weave")], "it sends the cut-out, its mask and the words, and nothing else")
check(body["store"] is False and body["response_format"]["image_size"] == "1K" and set(body) == {"model", "store", "input", "response_format", "generation_config"}, "it asks for a picture of the same size, and that nothing is kept there")
check(heads.get("x-goog-api-key") == KEY and KEY not in path and KEY not in json.dumps(body), "the key goes along in its own line alone")
check(record().count("sent to ") == 2 and "for 0.0536 dollars" in record() and "one, answer-1.png: as the made-up judge says" in record(), "what was sent, for how much, and what became of it, is written down")
check(not (here / paint.BUSY).exists(), "and when it is over the next run may send")
run("--send", "--most", "1", one)
check(not came, "what has its answer is not asked for again")

never = folder_of("never", 2048)
answers[:] = [painted(b"no")] * 5
run("--send", "--most", "1", never)
check(len(came) == 3 and not (never / "returned.png").exists() and came[0][2]["response_format"]["image_size"] == "2K", "after it was sent three times it ends, and the old colors stay")
run("--send", "--most", "1", never)
check(not came, "also when it is started once more")

again = folder_of("never-again", 2048, place="never")
said, why = run("--send", "--most", "1", again)
check(not came and "was sent 3 times" in said, "nor from another folder: it is the place that counts")

twice = folder_of("twice")
check("\n1 pictures to be painted, 0.16 dollars" in run(twice, here / "." / "twice")[0], "a folder that is named twice counts once")
answers[:] = [painted(b"yes")] * 5
run("--send", "--most", "1", twice, here / "." / "twice", takes=(b"yes",))
check(len(came) == 1, "and is sent once")

(here / paint.BUSY).touch()
waits = folder_of("waits")
said, why = run("--send", "--most", "1", waits)
check(not came and "another run is sending" in (why or "") and (here / paint.BUSY).exists(), "while another run sends nothing is sent, and that one is let be")
(here / paint.BUSY).unlink()
asks_now = lambda *_: (True, f"  some_texture          paint/another {paint.AS_NOW}\n  some_texture          build/paint/waits: 1024 by 1024 pixels, for \"a finer weave\"")
check("no line of the text asks for this now" in (run("--send", "--most", "1", waits)[1] or "") and not came, "nor what the text does not ask for now")
handed = []
asks_now = lambda *words: handed.append(words) or (False, "it holds something else")
check("it holds something else" in (run("--send", "--most", "1", "--look", "a.look", waits)[1] or "") and not came and handed == [("--look", "a.look")], "nor if clean.exe says that a folder is older than the text; it is told which text that is")
asks_now = asks_all
check(not (here / paint.BUSY).exists(), "and that holds up nobody afterwards")
for wrong in ("nan", "inf", "0", "-1", "much"):
    check("needs a number of dollars" in (run("--send", "--most", wrong, waits)[1] or "") and not came, f"{wrong} is no limit")

dear = folder_of("dear")
answers[:] = [painted(b"no")] * 5
said, why = run("--send", "--most", "0.10", dear)
check(len(came) == 1 and "limit" in (why or ""), "it stops before more is spent than may be")
said, why = run("--send", "--most", "0.10", dear)
check(not came and "limit" in (why or "") and "0.05 dollars were counted" in said, "and what was spent before counts, when it is started again")
answers[:] = [painted(b"no")] * 5
run("--send", "--most", "0.11", dear)
check(len(came) == 1, "under a higher limit it goes on as far as that")

for name, answer in {"fails": (200, {"status": "failed", "errors": [{"message": "no"}]}), "words": (200, {"status": "completed", "steps": []}), "turned": (400, {"error": f"what is {KEY}"}),
                     "lossy": (200, {"status": "completed", "steps": [{"type": "model_output", "content": [picture(b"x", "image/jpeg")]}]}), "leads": (302, {})}.items():
    folder = folder_of(name)
    answers[:] = [answer]
    said, why = run("--send", "--most", "1", folder)
    check(why and len(came) == 1 and KEY not in why and not (folder / "returned.png").exists(), f"an answer without a picture ends it ({name})")
    check(f"  {name}: nothing came back: " in record(), f"and that is written down ({name})")
    answers[:] = [painted(b"no")] * 5
    run("--send", "--most", "1", folder)
    check(len(came) == 2, f"it counts as one of the three times ({name})")
for place in range(paint.HEARD - len(KEY) - 40, paint.HEARD + 4, 3):    # the key anywhere round the place where such a text is cut off
    folder = folder_of(f"cut-{place}")
    answers[:] = [(400, "x" * place + KEY + "y" * 100)]
    said, why = run("--send", "--most", "1", folder)
    check(why and not any(KEY[:length] in why + record() for length in range(len("made-up-k"), len(KEY) + 1)), f"no part of the key is left where a text is cut off ({place})")
paint.WHERE = f"http://127.0.0.1:{server.server_address[1]}/no\nway"
said, why = run("--send", "--most", "1", folder_of("odd-way"), key=KEY)
check(why and KEY not in why, "whatever goes wrong on the way, the key is not shown")
check(not elsewhere, "it follows to no other address, and so the key goes to none")

odd = folder_of("odd")
(odd / "mask.png").write_bytes(png(2048))
check(run("--send", "--most", "1", odd)[1] and not came, "a mask of another size is not sent")
check(not any(KEY.encode() in file.read_bytes() for file in here.rglob("*") if file.is_file()), "the key stands in no file")
print("the launcher of the painting model: %d failed" % failed)
sys.exit(failed != 0)
END
[ $? = 0 ] && [ $first = 0 ]
