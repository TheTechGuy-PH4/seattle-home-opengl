# From coursework to maintained graphics project

| Revision | Change | What stays traceable |
|---|---|---|
| R01 — preservation | Move the complete 22-file baseline into `archive/coursework/`; record SHA-256 hashes | Original C++, Visual Studio metadata, reflection README, textures, resource files |
| R02 — build | Add CMake, Linux system-package instructions, and a pinned Windows vcpkg registry baseline | The old Visual Studio project remains unmodified in the archive |
| R03 — architecture | Separate scene data, camera math, options, app/input/render loop, and GPU resource owners | All original active vertex positions, normals, UVs, and pre-cleanup index values are compared by the source audit |
| R04 — rendering fixes | Correct texture routing/alignment, lamp index ownership, resource deletion, degree conversions, resize aspect ratio, and scroll field of view | Fixed behaviors are tied to original-code findings rather than an unsupported visual improvement claim |
| R05 — topology cleanup | Remove ten exact duplicate triangles at runtime | Fourteen active scene components, their original vertices and nonduplicate triangles remain |
| R06 — usability | Add camera presets, reset, mouse release, working projection selection, finite hidden runs, and PNG capture | Original WASD/QE and light-orbit controls retain their meanings |
| R07 — verification | Add geometry/camera/options assertions, error-path tests, offscreen GL smoke check, and asset/provenance audit | Smoke output is a correctness diagnostic, not a benchmark |
| R08 — presentation | Add actual application screenshots, build guides, architecture, audit, validation, notices, and citation metadata | Course origin and the distinction between original authorship and revision assistance are explicit |

The scene is intentionally not replaced with a new house, imported CAD asset, generated image, or photorealistic reconstruction. The baseline model's proportions and texture files remain the source of the maintained scene. Correct degree handling changes the displayed orientation relative to the original's unintended 50-radian transform; this change is documented rather than described as identical rendering.
