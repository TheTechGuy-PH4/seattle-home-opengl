# Change record

## Maintained edition 1.0.0 — 2026-12-29

- Preserve all 22 baseline files and record their hashes and source commit.
- Establish the descriptive project name **Seattle Home — OpenGL Architectural Scene**, with proposed repository slug `seattle-home-opengl`.
- Replace the developer-specific Visual Studio build with CMake, Linux package instructions, and a pinned Windows vcpkg manifest.
- Split the application into scene, camera, options, render loop, and GPU resource modules.
- Correct office-window/door texture routing, texture upload alignment, texture/buffer cleanup, lamp index ownership, degree conversion, viewport aspect ratio, and camera scroll field of view.
- Retain active vertex/normal/UV data; remove ten exact duplicate index triples at scene construction.
- Add named camera views, reset/pointer controls, functional projection selection, finite hidden runs, offscreen PNG capture, and a render smoke check.
- Add geometry/camera/option assertions, failure-path checks, original-data audit, Linux/Windows CI, actual screenshots, technical documentation, and dependency notices.

The archived coursework remains unchanged. No original-versus-maintained performance gain, architectural measurement accuracy, or pixel-identical reconstruction claim is made.
