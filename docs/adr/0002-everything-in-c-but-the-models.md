# Everything in C but the AI models

All code of our own is C, with HLSL for shaders and, since [ADR 0004](0004-cuda-for-very-many-questions.md), CUDA for what is asked of the graphics card: carrying the movement over, hair and cloth, faces, seams, checks and the viewer. SAM 3.1 and GEM-X stay outside tools, started by a thin Python launcher that holds no dance logic and hands over files that C reads. Running the models from C would be a project of its own and would not make the dance better. Since [ADR 0005](0005-the-animators-clips-are-the-golden-standard.md) Python may also learn numbers from the animators' clips and write them into a text file that C reads.

The earlier project did these steps in Python. Its results are the starting point here and its code is not: a C tool gets the same input as the Python one and has to match its numbers. Refining the dance waits until that is done, as keeping both would mean two versions of every tool.
