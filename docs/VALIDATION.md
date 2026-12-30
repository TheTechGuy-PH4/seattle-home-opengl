# Validation evidence

Validation date: 2026-12-29. The original course program could not be built unchanged because its referenced camera and image headers are absent. This record describes the maintained edition, not a reproduction of the historical executable.

## Local build and checks

- Debian 13, GCC 14.2.0, CMake 4.5.2, C++17 Release build.
- GLFW 3.4, GLEW 2.2.0, GLM 0.9.9.8; development packages extracted into a local test prefix without modifying the project build instructions.
- Actual render context: OpenGL 4.5 core, Mesa 25.0.7, llvmpipe / LLVM 19.1.7 software rendering. The application requests an OpenGL 3.3 core minimum.
- **Five CTest cases passed:** geometry/camera/options assertions, help, invalid arguments, missing assets, and offscreen OpenGL smoke rendering.
- The core executable passed **45 explicit assertions**, including all mesh vertex counts, index bounds, degeneracy rejection, finite coordinates, material routing, light-marker size, radians/aspect math, camera clamps, and malformed options.
- The smoke test compiled/linked both shader programs, decoded all ten used textures, uploaded all meshes, rendered three frames, checked for visible scene pixels, read back a PNG, and completed OpenGL cleanup without a reported GL error.
- An additional **801 x 603** capture exercised odd-width RGB readback and asset discovery while launched from another working directory.
- An intentionally invalid fragment-shader fixture returned a clear compilation error and nonzero exit code.
- The source audit verified all **22 original files**, all active vertex/normal/UV/index transcription, and texture bytes. It derived **129 original / 119 maintained** house triangles with ten exact duplicates removed.

The local Xvfb server used TCP because the execution environment restricts local Unix sockets. Standard `xvfb-run` is used by the Linux GitHub runner. This is a test-infrastructure difference, not a special rendering path in the application.

The detailed command/output record is [local-validation-record.json](local-validation-record.json). Paths there use `$WORKSPACE` for the local test root. No frame-rate or GPU-speed claim is inferred from these smoke runs.

## GitHub checks

The [build workflow](../.github/workflows/build.yml) runs on pushes and pull requests:

| Job | Checks |
|---|---|
| Linux / Ubuntu 24.04 | Original/source/asset audit; CMake Release build; four non-rendering checks plus Xvfb software OpenGL smoke test |
| Windows / Visual Studio 2022 | Original/source/asset audit; x64 CMake/vcpkg build; four non-rendering checks |

Check the repository's Actions page for run-specific commit identities and conclusions. Windows graphics-driver execution and macOS are not claimed by the non-rendering CI tests.

## Visual inspection and limits

The overview, front, side, and orthographic screenshots were inspected as actual application output. All show the maintained course model with its original texture images. The default light can illuminate different sides over time; fixed-time captures are used to avoid selecting a transient lighting state unknowingly.

A smoke test does not establish a bug-free renderer, cross-driver pixel equality, leak-free driver internals, architectural accuracy, or desktop interaction quality on every platform. Keyboard/mouse interaction should also be checked on the user's WSLg/Windows display. Remaining geometric/normal/texture approximations are listed in the scene guide.
