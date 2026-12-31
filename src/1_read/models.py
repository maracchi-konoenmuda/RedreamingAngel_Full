"""models.py: starts the two AI models that read the video, and nothing more: what they are given and what becomes of it is decided in C.

In:     people: the folder of the models, and a folder of pictures. bodies: the folder of the models, and for each reading a task and the pictures
Out:    people: who SAM 3.1 follows, and their outlines. bodies: for each task the joints that GEM-X reads. files.h says how all of them are laid out
Test:   tests/test_launcher.sh

    <models>/env-sam3/Scripts/python.exe models.py people <models> <pictures> <out>
    <models>/env/Scripts/python.exe      models.py bodies <models> <pictures> <task> <out> [<task> <out> ...]

build/tools/read.exe calls both. Nothing goes out: the models lie on this computer, and a connection to any other is refused.
"""

import os
import pathlib
import socket
import struct
import sys
import time
import zlib

VERSION = 1
NAME_ROOM = 64  # letters of a joint's name in a file
HEAD = "<8sIII"  # file_head in src/shared/form.h: mark, version, length, checksum
HIGH, WIDE = 540, 960  # an outline, which is half of a picture each way
AT_ONCE = 8  # pictures that GEM-X reads at a time, as in the earlier readings
IN_MEMORY = 64  # pictures that are held at a time; a multiple of AT_ONCE, so that they are read in the same lots
LOT = 4  # pictures that SAM 3.1 takes at a time; with Meta's 16 it needs nearly the whole graphics card
PAINT = (124, 116, 104)  # over the other dancers: the mean color of the pictures that such models learn from
SMOOTH = 9  # frames over which the box round a dancer is evened out, as in the earlier readings
HERE = ("127.0.0.1", "::1", "localhost")
begun = time.time()


def say(*words):
    print(*words, f"({time.time() - begun:.0f} s)", flush=True)


def stay_here():
    """No connection to another computer, whatever a library tries."""
    os.environ["HF_HUB_OFFLINE"] = "1"
    look_up = socket.getaddrinfo

    def checked(host):
        if host not in HERE:
            raise OSError("The models may not reach out of this computer.")

    def only_here(call):
        def connect(self, address):
            if isinstance(address, tuple):
                checked(address[0])
            return call(self, address)

        return connect

    def look_up_here(host, *rest, **more):
        checked(host)
        return look_up(host, *rest, **more)

    socket.socket.connect, socket.socket.connect_ex = only_here(socket.socket.connect), only_here(socket.socket.connect_ex)
    socket.getaddrinfo = look_up_here


def keep(path, mark, *parts):
    """The file, which gets its name only when it is whole."""
    body = b"".join(parts)
    part = f"{path}.part"
    with open(part, "wb") as file:
        file.write(struct.pack(HEAD, mark, VERSION, struct.calcsize(HEAD) + len(body), zlib.crc32(body)) + body)
        file.flush()
        os.fsync(file.fileno())
    os.replace(part, path)


def runs_of(mask):
    """An outline as mask.h has it: how many runs, and their lengths; the first is of pixels outside."""
    import numpy as np

    flat = np.concatenate(([False], mask.reshape(-1).astype(bool)))
    lengths = np.diff(np.concatenate((np.flatnonzero(flat[1:] != flat[:-1]), [flat.size - 1])), prepend=0).astype("<u4")
    return struct.pack("<I", lengths.size) + lengths.tobytes()


def people(models, pictures, out):
    import types

    import cv2
    import numpy as np
    import torch

    def distances(data):
        """What Meta's code takes from triton, which there is none of on Windows: how far each point of a mask is from its edge."""
        return torch.stack([torch.from_numpy(cv2.distanceTransform((one != 0).astype(np.uint8), cv2.DIST_L2, 0)) for one in data.cpu().numpy()]).to(data.device)

    stand_in = types.ModuleType("sam3.model.edt")
    stand_in.edt_triton = distances
    sys.modules["sam3.model.edt"] = stand_in
    import sam3.model.decoder as decoder
    from sam3.model_builder import build_sam3_multiplex_video_predictor
    from torch.nn.attention import SDPBackend, sdpa_kernel

    # torch has no flash attention on Windows; the others give the same.
    decoder.sdpa_kernel = lambda wanted: sdpa_kernel([SDPBackend.FLASH_ATTENTION, SDPBackend.EFFICIENT_ATTENTION, SDPBackend.MATH])
    checkpoint = str(pathlib.Path(models) / "models/sam3.1/sam3.1_multiplex.pt")
    model = build_sam3_multiplex_video_predictor(checkpoint_path=checkpoint, use_fa3=False, use_rope_real=False, async_loading_frames=False)
    begin = model.model.init_state
    model.model.init_state = lambda offload_state_to_cpu=None, **more: begin(**more)  # their predictor hands this on, and their model does not know it
    for module in model.model.modules():
        for name in ("batched_grounding_batch_size", "postprocess_batch_size"):
            if hasattr(module, name):
                setattr(module, name, LOT)
    say("SAM 3.1 is ready")
    session = model.handle_request(dict(type="start_session", resource_path=str(pictures), offload_video_to_cpu=True))["session_id"]
    model.handle_request(dict(type="add_prompt", session_id=session, frame_index=0, text="person"))
    found = []
    follow = dict(type="propagate_in_video", session_id=session, propagation_direction="forward", start_frame_index=0, evict_cached_frame_outputs=True)
    for each in model.handle_stream_request(follow):
        if each["outputs"] is None:
            continue
        for who, mask in zip(np.asarray(each["outputs"]["out_obj_ids"]).tolist(), each["outputs"]["out_binary_masks"]):
            small = cv2.resize(np.asarray(mask).astype(np.uint8) * 255, (WIDE, HIGH), interpolation=cv2.INTER_AREA) > 127
            found.append(struct.pack("<ii", who, each["frame_index"]) + runs_of(small))
    keep(out, b"SUN PEOP", struct.pack("<I", len(found)), *found)
    say(f"{len(found)} outlines; the graphics card held {torch.cuda.max_memory_allocated() / 1e9:.1f} GB at most")


class Task:
    """What GEM-X is to read; files.h says how it is laid out."""

    def __init__(self, path):
        import numpy as np

        data = pathlib.Path(path).read_bytes()
        mark, version, length, checksum = struct.unpack_from(HEAD, data)
        at = struct.calcsize(HEAD)
        if mark != b"SUN TASK" or version != VERSION or length != len(data) or checksum != zlib.crc32(data[at:]):
            sys.exit(f"{path} is no whole task.")
        self.frames, self.mirrored, focal, middle_x, middle_y, self.wider = struct.unpack_from("<iiffff", data, at)
        self.lens = [[focal, 0, middle_x], [0, focal, middle_y], [0, 0, 1]]
        at += struct.calcsize("<iiffff")
        self.boxes = np.frombuffer(data, "<f4", 4 * self.frames, at).reshape(-1, 4).copy()
        at += self.boxes.nbytes
        self.painted = []
        for _ in range(self.frames):
            count = struct.unpack_from("<I", data, at)[0]
            self.painted.append(np.frombuffer(data, "<u4", count, at + 4))
            at += 4 + 4 * count

    def picture(self, pictures, frame):
        import cv2
        import numpy as np

        picture = cv2.cvtColor(cv2.imread(f"{pictures}/{frame:05d}.jpg"), cv2.COLOR_BGR2RGB)
        if self.mirrored:
            picture = picture[:, ::-1].copy()
        runs = self.painted[frame]
        over = np.repeat(np.arange(runs.size) % 2 == 1, runs).reshape(HIGH, WIDE)
        picture[over.repeat(2, axis=0).repeat(2, axis=1)] = PAINT
        return picture


def bodies(models, pictures, *files):
    from concurrent.futures import ThreadPoolExecutor
    from dataclasses import asdict

    import torch
    from gem.common.detectors.tracks import smooth_boxes, square_crops
    from gem.common.pose2d import load_native77_detector
    from gem.inference.body_video import body_release, extract_body_features, load_body_video_config
    from gem.inference.camera_motion import camera_motion
    from gem.inference.motion import load_predictor, run_motion
    from gem.motion.api import MotionConditionSpec
    from gem.motion.frontend.joint_sets import SOMA77_JOINT_NAMES
    from gem.motion.geometry import MotionGeometry
    from gem.pose.api import load_pose_checkpoint

    card = "cuda"
    config = load_body_video_config(str(pathlib.Path(models) / "weights/body_video_native77.yaml"))
    seen, moves = config["observations"], config["motion"]
    detector = load_native77_detector(seen["checkpoint"], release_id=seen["release_id"], device=card, batch_size=AT_ONCE)
    pose = load_pose_checkpoint(config["pose"]["checkpoint"], body_release(config), device=card)
    predictor = load_predictor(moves["checkpoint"], moves, stats_path=moves.get("stats"), device=card)
    skeleton = MotionGeometry(str(pathlib.Path(models) / "soma"), device=card, lod="low", apply_correctives=False)
    say("GEM-X is ready")

    def read(task):
        """The motion model works at 30 pictures a second, so it reads the even and the odd ones each by themselves."""
        lens = torch.tensor(task.lens)
        boxes = smooth_boxes(task.boxes, SMOOTH)
        crops = square_crops(boxes).astype("float32")
        crops[:, 2] *= task.wider
        points, features = [], []
        with ThreadPoolExecutor(AT_ONCE) as hands:
            for first in range(0, task.frames, IN_MEMORY):
                some = list(hands.map(lambda frame: task.picture(pictures, frame), range(first, min(first + IN_MEMORY, task.frames))))
                those = crops[first : first + IN_MEMORY]
                points.append(detector.predict(some, torch.from_numpy(those)))
                feature, version = extract_body_features(some, those, lens, pose, batch_size=AT_ONCE, device=card)
                features.append(feature)
        points, features = torch.cat(points), torch.cat(features)
        whole = {}
        for odd in (0, 1):
            every = slice(odd, None, 2)
            count = len(crops[every])
            sequence = dict(
                condition_spec=asdict(MotionConditionSpec(version, detector.release_id, moves["condition_spec"]["observation_joint_set"])),
                length=torch.tensor([count]),
                f_imgseq=features[every][None],
                kp2d_native77=points[every][None],
                bbx_xys=torch.from_numpy(crops)[every][None],
                K_fullimg=lens.expand(count, 3, 3)[None].clone(),
                cam_angvel=camera_motion(None, lens.numpy(), boxes[every], mode="static")["cam_angvel"][None],
                frame_times=(torch.arange(count, dtype=torch.float64) / 30)[None],
                sampling_fps=30.0,
            )
            for name, value in run_motion(predictor, sequence, device=card)["pred_soma_params_incam"].items():
                value = value.cpu()
                if value.ndim < 3:  # the same for all pictures
                    value = value[:, None].expand(-1, count, -1)
                whole.setdefault(name, torch.zeros((1, task.frames, *value.shape[2:]), dtype=value.dtype))[:, every] = value
        return points, whole

    def joints_of(parameters):
        return torch.cat([chunk["joints"] for _, chunk in skeleton.iter_chunks(parameters)], 1)[0].numpy()

    names = b"".join(name.encode().ljust(NAME_ROOM, b"\0") for name in SOMA77_JOINT_NAMES)
    for path, out in zip(files[::2], files[1::2]):
        task = Task(path)
        points, whole = read(task)
        upright = {name: value[:, :1] * (name not in ("body_pose", "global_orient", "transl")) for name, value in whole.items()}
        turns = torch.cat((whole["global_orient"][0], whole["body_pose"][0]), 1).reshape(task.frames, -1, 3).numpy()
        numbers = (joints_of(upright)[0], joints_of(whole), turns, points.numpy())
        keep(out, b"SUN GEMX", struct.pack("<ii", task.frames, len(SOMA77_JOINT_NAMES)), names, *(each.astype("<f4").tobytes() for each in numbers))
        say(f"{pathlib.Path(out).name} is read; the graphics card held {torch.cuda.max_memory_allocated() / 1e9:.1f} GB at most")


if __name__ == "__main__":
    if len(sys.argv) < 5 or sys.argv[1] not in ("people", "bodies"):
        sys.exit(__doc__)
    stay_here()
    {"people": people, "bodies": bodies}[sys.argv[1]](*sys.argv[2:])
