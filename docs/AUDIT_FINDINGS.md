# CS330 source audit

Audited baseline: `2add512b623e79a763c33147e88869a9258befce` (2022-06-23). Audit/revision date: 2026-12-29. Original source references below use `archive/coursework/CS330 Project.cpp` line numbers.

## Findings and implemented corrections

| Finding | Original evidence | Consequence | Maintained correction |
|---|---|---|---|
| Missing headers and machine-specific build | Lines 6, 11 include `Debug/stb_image.h` and `Debug/camera.h`; Visual Studio includes/libraries point at `C:\Users\Phill\OneDrive\SNHU\...` | A clean checkout does not contain the referenced camera/image headers or portable dependency setup | CMake; system packages on Linux; pinned vcpkg manifest on Windows; new camera implementation; pinned stb headers |
| Office window overwrites door texture handle | OfficeWindow load passes `frontDoorTextureId`, around lines 292–299 | Door material is replaced, the old door texture is leaked, and the office-window draw uses its never-loaded, zero-initialized texture handle | Texture registry keyed by asset name; each component explicitly selects its own material |
| Texture destruction allocates instead of deleting | `UDestroyTexture`, lines 1924–1927, calls `glGenTextures` | Original texture objects are not released; new unused handles are allocated | Texture owner calls `glDeleteTextures` |
| Mesh cleanup covers only one mesh | `UDestroyMesh`, lines 1876–1879 | Other allocated vertex arrays and buffers remain live until process teardown | Each mesh owns and deletes its own VAO, vertex buffer, and index buffer |
| Lamp uses the previous VAO with the wrong count | Lamp draw around line 1069 uses `nIndices` without binding its own mesh; the last active VAO is the office-window mesh | Requests 36 indices from an 18-index element buffer: out-of-bounds GPU index fetch | Dedicated eight-vertex / 36-index light-marker mesh |
| Three-channel texture upload alignment | Around lines 1898–1907, RGB images are uploaded without changing the default unpack alignment | Several image row byte lengths are not multiples of four, risking distorted texture reads | Decoder requests RGBA output for a naturally aligned four-byte pixel layout |
| Degree/radian mix-up | `glm::rotate(50.0f,...)` near line 538; `glm::perspective(45.0f,...)` near line 555 | Current GLM interprets these values in radians, producing unintended transforms and field of view | Explicit `glm::radians` conversions; camera/math regression checks |
| Projection does not follow resize or wheel zoom | Resize only changes viewport; perspective uses fixed width/height and 45 | Stretching after resize and disconnected scroll field of view | Live framebuffer size and current camera field of view feed projection |
| Shader objects/error paths not fully released | Shader creation near lines 1930–1988 | Compiled shaders persist; early errors skip normal cleanup | Checked compile/link errors and scoped shader/program owners |
| GLFW teardown and partial-init cleanup missing | Success path calls `exit`; some failure paths return without destroying context | Cleanup depends on process termination | Scoped window/context lifetime; GPU resources are destroyed while context is live |
| Repeated draw-state code | Fourteen near-identical blocks in `URender` | Material/index mismatches are easier to introduce and harder to inspect | One draw loop over named mesh/material records; shared uniforms set once per frame |
| Exact duplicate triangles | Ten duplicate index triples across six mesh arrays | Unnecessary overdraw and ambiguous duplicate winding | Preserve vertex data and initial index transcription, remove duplicate triples at scene construction |
| Asset and feature ambiguity | Fence creation/drawing is commented out; downstairs bathroom texture and duplicated JPEG-in-PNG file are not active | README could incorrectly claim features based on filenames alone | Document only active meshes; retain unused original files as historical evidence |

## What has not been established

The baseline cannot be rebuilt directly from its checkout because its two referenced headers are missing. No original executable or original screenshot was present, so this audit does not claim a pixel-identical before/after comparison or measured performance improvement. The maintained edition is tested separately; its screenshots are identified as maintained application output.

The mesh retains artist-provided normals and approximate surfaces. Exact duplicate removal is not a general manifold repair or a solution to every overlapping triangle. Original texture-source licenses, real building measurements, and historical driver/package versions remain unverified.
