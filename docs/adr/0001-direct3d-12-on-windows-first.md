# Direct3D 12 on Windows first

The dance should one day run on Windows, Mac, Linux, Android, iOS and in a browser, but the viewer is built with Direct3D 12 and HLSL, for Windows only. The owner judges the dance on Windows, and other platforms count only once the final result is to be shipped.

We considered sokol_gfx with GLSL, which covers all those platforms from C but uses Direct3D 11 on Windows, and Direct3D 12 with translated GLSL, which adds build steps and makes shader errors harder to trace.

Shipping elsewhere will mean writing the drawing again and translating the shaders. So all Direct3D 12 calls stay in `src/5_play/`, and nothing else depends on them. No layer for other platforms is built before it is needed.
