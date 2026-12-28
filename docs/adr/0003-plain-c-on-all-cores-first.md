# Plain C on all cores first, the graphics card only where a measurement asks for it

The tools that carry over, clear, swing, join and check the dance are written in plain C, measured, and then spread over the processor's cores with OpenMP. The compiler may use AVX2, eight numbers at a time instead of four; viewer and tools are built with the same switches, so that the pose code they share gives both the same numbers. Only a step that a measurement still shows to be too slow goes further, and then to the graphics card: by CUDA, as [ADR 0004](0004-cuda-for-very-many-questions.md) decided later, and not by an HLSL compute shader, as it stood here first. The whole dance is about 11,450 frames for three dancers, which is little for 24 cores.

Speed must not change the dance. Accepted frames are compared bit by bit, and a C tool has to match the numbers of the Python one. So each core writes only its own frames, dancers or strands, nothing is summed up across cores, and the result is the same with one core as with all. `/fp:fast` stays off, as it lets the compiler reorder sums. The cores are of two speeds, so work is handed out in small pieces and not in 24 equal parts. In swing each frame needs the one before, so there dancers and strands are shared out, not frames.

We considered CUDA, which runs only on NVIDIA cards and is another language beside C and HLSL (ADR 0002), and turned it down here; ADR 0004 takes it after all. We also considered ISPC, a language and compiler of its own, which may be looked at again if one loop stays slow; and Intel's MKL, which is made for large matrices, while bones have small ones.

This asks for a processor with AVX2, and for Microsoft's `vcomp140.dll` where a tool that uses OpenMP runs.
