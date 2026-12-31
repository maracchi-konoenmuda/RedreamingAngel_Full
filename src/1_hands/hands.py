"""hands.py: starts WiLoR, the AI model that reads hands from pictures, and nothing more: which hands it is shown and what becomes of them is decided in C.

In:     the folder of the model, the video, and a file that says what is to be cut out of which of its frames
Out:    of each cut-out the 21 joints of the hand in it. files.h says how both files are laid out
Test:   tests/test_launcher.sh

    <model>/env/Scripts/python.exe hands.py <model> <video> <cuts> <out>

build/tools/hands.exe calls it. Nothing goes out: the model lies on this computer, and a connection to any other is refused.
"""

import pathlib
import queue
import struct
import subprocess
import sys
import threading
import zlib

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent / "1_read"))
from models import HEAD, VERSION, keep, say, stay_here

HIGH, WIDE = 1080, 1920  # a picture of the video
SIDE = 256  # pixels each way that the model is shown
PICTURES = 16  # that lie on the graphics card at a time
AT_ONCE = 160  # hands that the model reads at a time; more is not quicker, and takes more of the card
CARD_SHARE = 0.45  # of the graphics card's memory, as others use it too
FRAMES_A_SECOND = 60


def cuts_in(path):
    """Which frames, and of each cut-out: its frame, whether it is a left hand, its middle and its width."""
    data = pathlib.Path(path).read_bytes()
    mark, version, length, checksum = struct.unpack_from(HEAD, data)
    at = struct.calcsize(HEAD)
    if mark != b"SUN CUTS" or version != VERSION or length != len(data) or checksum != zlib.crc32(data[at:]):
        sys.exit(f"{path} is no whole list of cut-outs.")
    first, frames, count = struct.unpack_from("<3i", data, at)
    return first, frames, [struct.unpack_from("<ii3f", data, at + 12 + 20 * i) for i in range(count)]


def pictures_of(video, first, frames):
    """The frames of the video, so many at a time, while the model is busy with those before; what went wrong comes out here too."""
    import numpy as np
    import torch

    waiting = queue.Queue(6)

    def decode():
        try:
            begins = first / FRAMES_A_SECOND + 0.004  # s; a little into the frame, or rounding would give the one before
            command = ["ffmpeg", "-v", "error", "-nostdin", "-hwaccel", "cuda", "-ss", f"{begins:.4f}", "-i", video, "-frames:v", str(frames), "-f", "rawvideo", "-pix_fmt", "bgr24", "-"]
            size, done = HIGH * WIDE * 3, 0
            with subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, bufsize=1 << 24) as ffmpeg:
                while done < frames:
                    data = ffmpeg.stdout.read(size * min(PICTURES, frames - done))
                    count = len(data) // size
                    if not count:
                        raise EOFError(f"the video ends after {done} of these {frames} frames")
                    some = np.frombuffer(data[: count * size], np.uint8).reshape(count, HIGH, WIDE, 3).copy()
                    waiting.put((done, torch.from_numpy(some).pin_memory()))
                    done += count
            waiting.put(None)
        except Exception as wrong:
            waiting.put(wrong)

    threading.Thread(target=decode, daemon=True).start()
    while (got := waiting.get()) is not None:
        if isinstance(got, Exception):
            raise got
        yield got


def cut_out(pictures, which, some):
    """The hands as the model is shown them, cut on the card: between four pixels each, black beyond the edge, left hands mirrored."""
    import torch

    left, x, y, wide = (torch.tensor([cut[i] for cut in some], device="cuda", dtype=torch.float32) for i in range(1, 5))
    steps = torch.arange(SIDE, device="cuda", dtype=torch.float32) - SIDE / 2
    one = wide / SIDE
    across = ((torch.where(left > 0, -one, one)[:, None] * steps + x[:, None])[:, None, :]).expand(-1, SIDE, -1)
    down = ((one[:, None] * steps + y[:, None])[:, :, None]).expand(-1, -1, SIDE)
    x0, y0 = across.floor(), down.floor()
    to_x, to_y = (across - x0)[..., None], (down - y0)[..., None]
    of = torch.tensor(which, device="cuda")[:, None, None].expand_as(across)

    def pixel(u, v):
        inside = (u >= 0) & (u < WIDE) & (v >= 0) & (v < HIGH)
        return pictures[of, v.clamp(0, HIGH - 1).long(), u.clamp(0, WIDE - 1).long()].float() * inside[..., None]

    above = pixel(x0, y0) * (1 - to_x) + pixel(x0 + 1, y0) * to_x
    below = pixel(x0, y0 + 1) * (1 - to_x) + pixel(x0 + 1, y0 + 1) * to_x
    return (above * (1 - to_y) + below * to_y).round()


def read(model, video, cuts, out):
    first, frames, all_cuts = cuts_in(cuts)
    sys.path.insert(0, str(pathlib.Path(model) / "code/WiLoR-mini"))
    import torch
    from wilor_mini.models.wilor import WiLor

    torch.cuda.set_per_process_memory_fraction(CARD_SHARE)
    torch.backends.cudnn.benchmark = True
    weights = f"{model}/weights/pretrained_models"
    wilor = WiLor(mano_model_path=f"{weights}/MANO_RIGHT.pkl", mano_mean_path=f"{weights}/mano_mean_params.npz", focal_length=5000, image_size=SIDE)
    missing = wilor.load_state_dict(torch.load(f"{weights}/wilor_final.ckpt", map_location="cpu", weights_only=False)["state_dict"], strict=False).missing_keys
    if missing:
        sys.exit(f"The weights lack {missing[:3]}.")
    wilor.eval().cuda()
    say("WiLoR is ready")
    read_so_far, at = [], 0
    for begins, pictures in pictures_of(video, first, frames):
        pictures = pictures.cuda(non_blocking=True)
        until = at
        while until < len(all_cuts) and all_cuts[until][0] < begins + len(pictures):
            until += 1
        for i in range(at, until, AT_ONCE):
            some = all_cuts[i : min(i + AT_ONCE, until)]
            with torch.no_grad(), torch.autocast("cuda", torch.float16):
                seen = wilor(cut_out(pictures, [cut[0] - begins for cut in some], some))
            read_so_far.append(seen["pred_keypoints_3d"].float())
        at = until
    joints = torch.cat(read_so_far).cpu().numpy().astype("<f4")
    if joints.shape != (len(all_cuts), 21, 3):
        sys.exit(f"{joints.shape} came back for {len(all_cuts)} hands.")
    keep(out, b"SUN CUTR", struct.pack("<i", len(joints)), joints.tobytes())
    say(f"{len(joints)} cut-outs are read; the graphics card held {torch.cuda.max_memory_allocated() / 1e9:.1f} GB at most")


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    stay_here()
    read(*sys.argv[1:])
