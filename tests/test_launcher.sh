#!/bin/sh
# test_launcher.sh: tries what the launcher of the AI models does by itself, without a model: it keeps to this computer, and leaves no half file.
# In:     src/1_read/models.py, and any Python 3; without one it says so and passes, as nobody needs Python to build this project
# Out:    what was wrong; ends with 1 if anything was
# Run:    sh tests/test_launcher.sh

cd "$(dirname "$0" | tr '\\' '/')/.." || exit 1
python=$(command -v python || command -v python3) && "$python" -c "" 2>/dev/null || { echo "there is no Python here, so the launcher was not tried"; exit 0; }
here=build/tests/launcher
mkdir -p "$here" && rm -f "$here"/*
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
