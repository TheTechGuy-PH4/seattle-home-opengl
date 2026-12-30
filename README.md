# Seattle Home — OpenGL Architectural Scene

**An interactive C++ reconstruction of Phillip Hogan's former Seattle home, built with OpenGL.**

Created for **CS330: Computer Graphics and Visualization** during undergraduate study at Southern New Hampshire University. The maintained edition preserves the original model and textures while replacing a machine-specific Visual Studio setup with a portable CMake build, explicit graphics-resource ownership, tests, and an auditable coursework archive.

![Seattle home rendered by the application](docs/screenshots/overview.png)

*Actual application output, captured with Mesa software OpenGL at a fixed light position. This is the existing coursework model, not a generated illustration or a measured architectural survey.*

## What the project demonstrates

The scene assembles a recognizable house exterior from hand-authored triangles: garage and entry volumes, two roof levels, upper structures and windows, front door, garage door, office windows, steps, lawn, and driveway. Texture images supply surface appearance; a moving point light changes the shading as the viewer navigates.

| Graphics concept | What it does in this scene |
|---|---|
| Indexed triangle meshes | Define the house and landscape while reusing vertex data |
| Texture coordinates | Map siding, shingles, doors, windows, grass, and driveway images onto surfaces |
| Model, view, and projection matrices | Place the house, move the camera, and determine how the 3D scene appears on screen |
| Phong-style lighting | Combine ambient illumination, directional surface response, and highlights |
| Framebuffer-aware projection | Maintain the correct aspect ratio when the window is resized |
| Resource ownership | Release every mesh, texture, shader program, and capture framebuffer before the OpenGL context closes |

**Verified scene inventory:** 14 house/landscape meshes, 10 used texture images, and 119 maintained house/landscape triangles. Ten exact duplicate triangles were removed from the original 129; the light marker uses its own separate 12-triangle cube. Vertex positions, artist-provided normals, texture coordinates, and texture bytes are checked against the preserved coursework.

Read the [scene guide](docs/SCENE_GUIDE.md), [code audit](docs/AUDIT_FINDINGS.md), [class-to-maintained changes](docs/CLASS_TO_MAINTAINED_CHANGES.md), and [validation record](docs/VALIDATION.md).

## Build on Ubuntu / WSL

Use WSLg or another working graphics display for the interactive window. The renderer needs **OpenGL 3.3 core or newer**. Linux build dependencies:

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake libgl1-mesa-dev libglew-dev libglfw3-dev libglm-dev

git clone https://github.com/TheTechGuy-PH4/CS330.git seattle-home-opengl
cd seattle-home-opengl

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/seattle-home
```

The old GitHub address redirects after the repository is renamed. This clone command deliberately gives the local folder the descriptive project name.

The build copies assets next to the executable. The application also accepts an explicit resource directory, so launching from another working directory does not depend on old Windows paths:

```bash
./build/seattle-home --assets ./assets --view front
./build/seattle-home --help
```

## Build on Windows

Install Visual Studio 2022 with **Desktop development with C++**, CMake, Git, and a bootstrapped [vcpkg](https://github.com/microsoft/vcpkg) checkout. Set `VCPKG_ROOT` to that checkout. From a developer PowerShell prompt in this repository:

```powershell
cmake -S . -B build -A x64 `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\seattle-home.exe
```

The manifest pins the vcpkg registry baseline and installs GLEW, GLFW, and GLM. Use a current/full vcpkg checkout containing that commit; an older shallow checkout may need `git fetch origin 5b8ceba742fd2e081353562aa736febf128e939e`. The CI workflow fetches and bootstraps the pinned checkout explicitly. The historical `.sln` and `.vcxproj` remain in `archive/coursework/` as evidence; the maintained build uses CMake. macOS has not been validated.

## Explore the house

| Input | Effect |
|---|---|
| W / S | Move forward / backward |
| A / D | Strafe left / right |
| Q / E | Rise / descend |
| Mouse | Look around when the pointer is captured |
| Mouse wheel | Change perspective field of view |
| L / K | Resume / pause the light orbit |
| O / P | Select orthographic / perspective projection |
| R | Reset the camera to the chosen starting view |
| M | Release / capture the pointer |
| Esc | Close the application |

Camera presets are `overview`, `front`, `side`, and `rear`. Navigation is a free camera: walls do not block movement, and there is no collision, interior, or physics simulation.

## Reproduce a screenshot or smoke check

```bash
./build/seattle-home --hidden --frames 3 --fixed-time 2 \
  --view front --screenshot build/front.png

./build/seattle-home --smoke
python3 scripts/audit_project.py
```

`--fixed-time 2` fixes the light at its two-second orbit position; it is not a performance measurement. Screenshot-only invocation defaults to one frame. Hidden runs must have a finite frame count. Captures use a dedicated offscreen framebuffer and are saved as PNG.

On a Linux machine without a display, install `xvfb` and `xauth`, then use:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DSEATTLE_HOME_GL_TESTS=ON
cmake --build build --parallel
LIBGL_ALWAYS_SOFTWARE=1 xvfb-run -a ctest --test-dir build --output-on-failure
```

The [GitHub workflow](.github/workflows/build.yml) builds on Linux and Windows. Linux also runs the software OpenGL smoke test. Windows checks build and non-rendering tests; those checks do not establish graphics-driver support on your desktop.

## Preserved work and project scope

| Path | Purpose |
|---|---|
| `src/`, `include/seattle_home/` | Maintained scene, camera, command-line handling, rendering, and GPU resources |
| `assets/` | Shader source and preserved texture images |
| `tests/` | Geometry validity, camera math, option validation, error paths, and optional GL smoke test |
| `scripts/audit_project.py` | Original-file hashes, vertex transcription, texture-byte and scene-inventory checks |
| `docs/` | Audit, engineering explanation, change ledger, validation evidence, and actual screenshots |
| `archive/coursework/` | All 22 files from the audited original commit, unchanged |
| `third_party/stb/` | Pinned image-decoding and PNG-writing headers with upstream license and provenance |

This is a low-poly educational exterior visualization. Dimensions use scene units, not surveyed measurements. Artist normals, surface construction, UV stretching, and some overlapping surfaces remain approximations. The scene has no shadows, physically based materials, CAD/BIM guarantees, photogrammetry, or demonstrated real-time performance target. See [known limitations](docs/SCENE_GUIDE.md#limitations).

Phillip Hogan created the course project. The original references missing external course/LearnOpenGL-style camera and image headers; this revision supplies a new camera implementation and explicitly pinned image dependencies. ChatGPT assisted with the audit, maintained implementation, tests, and documentation. Texture source/redistribution terms were not recorded in the original repository. No repository-wide code or asset license is invented; see [provenance and third-party notices](NOTICE.md).
