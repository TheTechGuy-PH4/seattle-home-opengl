# Maintained implementation

| Component | Responsibility |
|---|---|
| `src/main.cpp` | Parse options, show help, and report fatal errors |
| `src/options.cpp` | Validate camera preset, frame/dimension bounds, fixed light time, and screenshot options before opening a window |
| `src/scene.cpp` | Preserve active vertex arrays, validate geometry, remove exact duplicate triangles, and construct the light marker |
| `include/seattle_home/camera.hpp` | New free-camera implementation and framebuffer-aware projection math |
| `src/app.cpp` | Window/context lifetime, asset discovery, input callbacks, render loop, and capture scheduling |
| `src/gl_resources.cpp` | Own and release GPU meshes, textures, programs, and offscreen framebuffers; decode images and write PNG |
| `assets/shaders/` | Inspectable GLSL 330 vertex and fragment programs |
| `scripts/audit_project.py` | Verify originals, source-array transcription, and texture bytes |

The frame loop updates input and light position, obtains framebuffer dimensions, clears color/depth, uploads shared camera/light matrices, draws each named mesh with its assigned texture, draws the light's own cube, and optionally reads the image back before swapping the visible window.

GPU objects are noncopyable owners. Their scope ends before the GLFW window/context owner. Mesh draw count comes from that mesh's uploaded index vector. Texture names provide the material registry key, so the door and office window cannot accidentally share a mutable global handle. Shader uniform locations are cached after their first lookup.

The hidden renderer owns a color texture and depth renderbuffer attached to a checked framebuffer. Texture decoding requests four channels to avoid RGB row-padding errors. PNG readback temporarily sets one-byte pack alignment, which is important for odd-width images, and restores the default afterward.

The source asset path is a development fallback; built assets live next to the executable. An explicit `--assets` argument takes precedence and must be valid. The renderer has no network runtime dependencies.
