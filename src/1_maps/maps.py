"""maps.py: starts Marigold V2, the AI model that draws depth and facing maps, and nothing more: which frames it is shown and which part of each is decided in C.

In:     the folder of the model, the video, a list of cuts (files.h), and the folder that the maps go into
Out:    of each frame in the list a depth map or a facing map. files.h says what they are called, src/shared/maps_file.h how they hold their values
Test:   tests/test_launcher.sh

    <model>/env/Scripts/python.exe maps.py <model> <video> <list> <into>

build/tools/maps.exe calls it. Nothing goes out: the model lies on this computer, and a connection to any other is refused.
It can be stopped at any time: a map gets its name only when it is whole, and the next list leaves out what is there.
"""

import atexit
import os
import pathlib
import queue
import struct
import subprocess
import sys
import threading
import time
import zlib

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent / "1_read"))
from models import HEAD, VERSION, say, stay_here

HIGH, WIDE = 1080, 1920  # a picture of the video
FRAMES_A_SECOND = 60
KINDS = ("depth", "normals")  # as the model calls them, by the number in the list
FOLDERS = ("depth", "facing")  # as we do
SEED = 2025  # the same noise in every picture, so that the maps of two frames differ only as the frames do
CARD_LIMIT = 30.5 * 1024  # MiB that all programs together may hold of the graphics card; the owner's rule
CARD_FULL = 3  # what this program ends with then
LOOKS_EVERY = 500  # ms, at the memory of the card
SILENT = 10  # s; if the card's memory is not told for so long, nobody watches it, and that must not go on
CARD_SHARE = 0.7  # of the card's memory, for the model alone
MEMORY_LIMIT = 24e9  # bytes of the computer's own memory; it takes some 2
REST = 0.5  # s after each picture, so that the card can draw the owner's screen
WRITERS = 5  # maps that are packed and written at a time, while the model draws the next
WAITING = 16  # maps that may wait for that


def cuts_in(path):
    """Which kind of map, and of each: its frame, and the left, top, width and height of what the model is shown."""
    data = pathlib.Path(path).read_bytes()
    mark, version, length, checksum = struct.unpack_from(HEAD, data)
    at = struct.calcsize(HEAD)
    if mark != b"SUN MAPS" or version != VERSION or length != len(data) or checksum != zlib.crc32(data[at:]):
        sys.exit(f"{path} is no whole list of maps.")
    kind, count = struct.unpack_from("<2i", data, at)
    return kind, [struct.unpack_from("<5i", data, at + 8 + 20 * i) for i in range(count)]


def in_stretches(cuts):
    """The list in pieces whose frames follow one another evenly: so many can be fetched from the video in one go."""
    pieces = []
    for cut in cuts:
        piece = pieces[-1] if pieces else None
        step = cut[0] - piece[-1][0] if piece else 0
        if piece and 0 < step <= 8 and (len(piece) == 1 or step == piece[1][0] - piece[0][0]):
            piece.append(cut)
        else:
            pieces.append([cut])
    return pieces


def watch(told, ends):
    """Ends the run as soon as the card holds too much, or as soon as nobody tells any more. told: lines with a number of MiB."""
    lines = queue.Queue()

    def listen():
        for line in told:
            lines.put(line)
        lines.put("nothing more is told")

    threading.Thread(target=listen, daemon=True).start()
    while True:
        try:
            line = lines.get(timeout=SILENT)
        except queue.Empty:
            return ends(f"for {SILENT} s nobody has told how much memory of the graphics card is in use")
        try:
            used = int(line)
        except ValueError:
            return ends(f"the graphics card does not tell how much of its memory is in use: {line.strip()}")
        watch.most = max(watch.most, used)
        if used > CARD_LIMIT:
            return ends(f"all programs together hold {used / 1024:.1f} GB of the graphics card, and {CARD_LIMIT / 1024} is the most")


watch.most = 0
children = []  # programs that have to end with this one


def end_children():
    for child in children:
        child.kill()


def end_at_once(why):
    print("STOPPED:", why, flush=True)
    end_children()
    os._exit(CARD_FULL)


def begin_watch():
    asks = subprocess.Popen(["nvidia-smi", "--query-gpu=memory.used", "--format=csv,noheader,nounits", "-lms", str(LOOKS_EVERY)], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, text=True)
    children.append(asks)
    atexit.register(end_children)
    threading.Thread(target=watch, args=(asks.stdout, end_at_once), daemon=True).start()


def model_of(folder, kind, into):
    """Marigold V2 on Qwen-Image-Edit-2509 in 4 bits, as its own scripts put it together; and what its answer is called."""
    os.environ["CUBLAS_WORKSPACE_CONFIG"] = ":4096:8"  # the same sums in the same order each time
    code = pathlib.Path(folder) / "code"
    sys.path[:0] = [str(code), str(code / "scripts")]
    os.chdir(code)
    import infer
    import torch
    from accelerate import Accelerator
    from marigoldv2.core.builder import build_transforms, register_experiment_modules
    from marigoldv2.core.registry import REGISTRY
    from marigoldv2.network.change_network_mode import set_to_eval
    from marigoldv2.script.train.util import make_load_trainables_hook
    from marigoldv2.util.config_resolvers import recursive_load_config
    from omegaconf import OmegaConf

    torch.cuda.set_per_process_memory_fraction(CARD_SHARE)
    settings = into / "settings"
    settings.mkdir(parents=True, exist_ok=True)
    weights = str(infer.MODALITIES[kind]["checkpoint"])
    written = settings / f"{kind}.yaml"
    OmegaConf.save(OmegaConf.create(infer._build_config(into, settings, kind, weights, None, None, SEED)), written)
    config = recursive_load_config(str(written))
    config.paths = config.paths[config.paths.use_paths_from]
    accelerator = Accelerator(mixed_precision="bf16")
    REGISTRY["accelerator"], REGISTRY["cfg"] = accelerator, config
    register_experiment_modules(config)
    build_transforms(config.network_components, registry_category="network_components")({})
    graph = build_transforms(config.network_graph, registry_category="network_graph")
    REGISTRY["built_network_graphs"], config["device"] = {"train": graph}, "cuda"
    make_load_trainables_hook(REGISTRY, accelerator, filename="trainables.safetensors", exclude_components=[])([], weights)
    for part in REGISTRY["network_components"].values():
        if isinstance(part, torch.nn.Module):
            part.requires_grad_(False)
    set_to_eval()
    return graph, infer.MODALITIES[kind]["prediction_key"].split("/")[1]


def pictures_of(video, piece):
    """What the video shows in the cuts of a stretch, one after another."""
    import numpy as np

    first, step = piece[0][0], piece[1][0] - piece[0][0] if len(piece) > 1 else 1
    begins = max((first - 0.5) / FRAMES_A_SECOND, 0)  # s; half a frame before, or rounding might give the one after
    # The card fetches the picture, and hands it over with its colors as the video has them. The processor's way gives colors that are up to 11 levels off, and so other maps:
    # hence it may not stand in either, as ffmpeg would have it if it were not told so.
    fetches = ["-hwaccel", "cuda", "-hwaccel_output_format", "cuda", "-ss", f"{begins:.6f}", "-i", video, "-vf", f"select='not(mod(n,{step}))',hwdownload,format=nv12"]
    command = ["ffmpeg", "-v", "error", "-nostdin", *fetches, "-frames:v", str(len(piece)), "-fps_mode", "passthrough", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"]
    ffmpeg = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE)
    children.append(ffmpeg)
    for frame, left, top, wide, high in piece:
        data = ffmpeg.stdout.read(HIGH * WIDE * 3)
        if len(data) < HIGH * WIDE * 3:
            sys.exit(f"The video ends before frame {frame}.")
        yield np.frombuffer(data, np.uint8).reshape(HIGH, WIDE, 3)[top : top + high, left : left + wide].copy()
    ffmpeg.stdout.close()
    ffmpeg.wait()
    children.remove(ffmpeg)


def draw(graph, answer, kind, picture):
    """The model's answer in the numbers of src/shared/maps_file.h."""
    import numpy as np
    import torch

    high, wide = picture.shape[:2]
    shown = torch.from_numpy(picture).permute(2, 0, 1)[None].float().cuda() / 127.5 - 1
    torch.manual_seed(SEED)
    torch.cuda.manual_seed_all(SEED)
    batch = {"rgb_norm": shown, "out": {}}
    with torch.no_grad(), torch.amp.autocast("cuda", dtype=torch.bfloat16):
        graph(batch)
    drawn = batch["out"][answer][0].float()
    if kind == "normals":
        return ((drawn.clamp(-1, 1) + 1) * 127.5).round().byte().permute(1, 2, 0).cpu().numpy()
    return (1 + 65534 * ((drawn.reshape(-1, high, wide).mean(0) + 1.5) / 3).clamp(0, 1)).round().cpu().numpy().astype(np.uint16)


def keep(path, drawn, left, top):
    """The map in its place in a picture of the whole video, which gets its name only when it is whole."""
    import cv2
    import numpy as np

    high, wide = drawn.shape[:2]
    whole = np.zeros((HIGH, WIDE, *drawn.shape[2:]), drawn.dtype)
    whole[top : top + high, left : left + wide] = drawn[..., ::-1] if drawn.ndim == 3 else drawn
    part = f"{path}.part.png"
    if not cv2.imwrite(part, whole):
        sys.exit(f"{part} cannot be written.")
    for _ in range(40):  # a virus scanner may hold a new file for a moment
        try:
            return os.replace(part, path)
        except PermissionError:
            time.sleep(0.25)
    os.replace(part, path)


def make(model, video, cuts, into):
    from concurrent.futures import ThreadPoolExecutor

    number, wanted = cuts_in(cuts)
    kind, into = KINDS[number], pathlib.Path(into).resolve()
    folder = into / FOLDERS[number]
    folder.mkdir(parents=True, exist_ok=True)
    video = str(pathlib.Path(video).resolve())
    begin_watch()  # before the model is loaded: that is when most is asked for at once
    graph, answer = model_of(model, kind, into)
    import cv2
    import psutil
    import torch

    cv2.setNumThreads(2)
    say("Marigold V2 is ready")
    own, size, done, begun, waiting = psutil.Process(), None, 0, time.time(), []
    with ThreadPoolExecutor(WRITERS) as writers:
        for piece in in_stretches(wanted):
            for picture, (frame, left, top, wide, high) in zip(pictures_of(video, piece), piece):  # the pictures first, so that ffmpeg is waited for after the last
                if (wide, high) != size:
                    torch.cuda.empty_cache()  # what the last size of cut left lying is given back
                    size = wide, high
                waiting.append(writers.submit(keep, folder / f"{frame:05}.png", draw(graph, answer, kind, picture), left, top))
                time.sleep(REST)
                while len(waiting) > WAITING:
                    waiting.pop(0).result()
                done += 1
                if done in (5, 20) or done % 100 == 0:
                    say(f"{done} of {len(wanted)} are made, {(time.time() - begun) / done:.2f} s each; the whole graphics card held {watch.most / 1024:.1f} GB at most")
                if own.memory_info().rss > MEMORY_LIMIT:
                    sys.exit("It takes too much of the computer's memory.")
        for each in waiting:
            each.result()
    say(f"{done} maps are made; the model held {torch.cuda.max_memory_allocated() / 1e9:.1f} GB of the graphics card at most, all programs together {watch.most / 1024:.1f} GB")


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    stay_here()
    make(*sys.argv[1:])
