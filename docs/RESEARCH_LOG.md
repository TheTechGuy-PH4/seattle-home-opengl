# Engineering development record

Project: Seattle Home — OpenGL Architectural Scene.
Course origin: CS330: Computer Graphics and Visualization, Southern New Hampshire University.
Original repository: `TheTechGuy-PH4/CS330`.
Original baseline: `2add512b623e79a763c33147e88869a9258befce`, with four commits dated 2022-06-23.
Maintained revision date: 2026-12-29.

## Original evidence

- Twenty-two committed files: one C++ application, Visual Studio project/resource metadata, thirteen texture filenames including one duplicate JPEG stored with a `.png` extension, and a reflection README.
- Missing referenced `Debug/camera.h` and `Debug/stb_image.h` headers.
- No original executable, screenshots, performance log, dependency inventory, or measured building dimensions.
- Original scene has fourteen active mesh arrays and 129 indexed triangles. Fence code is commented out.

## Audit and implementation

- Preserved all original files under `archive/coursework/` and recorded SHA-256 hashes.
- Selected the descriptive name Seattle Home — OpenGL Architectural Scene, with repository slug `seattle-home-opengl`; avoided calling an approximate scene a digital twin or CAD model.
- Reorganized code into geometry, new camera, options, GPU ownership, and window/render-loop modules.
- Kept every active original vertex position, normal, texture coordinate and initial index value; removed ten exact duplicate triples when constructing render meshes.
- Fixed resource deletion, the door/office texture-handle mix-up, lamp index-buffer mismatch, RGB upload alignment, projection aspect ratio, radians conversion, scroll field of view, and shader/context cleanup.
- Added finite offscreen runs, four camera presets, working projection selection, camera reset/pointer release, and PNG capture.
- Added an asset/source preservation audit, tests, Linux/Windows workflow, screenshots, documentation, and dependency/license notices.

## Verification outcomes

- Initial compiler check exposed an unnecessary implicit GLU header requirement through GLEW. The maintained target defines `GLEW_NO_GLU`; no GLU API is used.
- Maintained Release build passed with GCC 14.2.0.
- All five local CTest cases passed; the core test executable passed 45 assertions.
- Software GL smoke rendering passed on Mesa/llvmpipe; shader setup, ten textures, mesh drawing, pixel content and cleanup were exercised.
- Front, overview, side, and orthographic screenshots were generated from the application at fixed light time two seconds.
- Odd-width capture and explicit invalid-shader failure behavior were checked.
- Original manifests and active-array/texture checks passed after the changes.
- Linux and Windows CI are defined in the workflow; run-specific conclusions are recorded by GitHub Actions.

## Interpretation

The revision establishes a buildable, inspectable and tested educational graphics project. It does not establish original-run pixel equivalence, measured performance improvement, building accuracy, or photorealistic rendering. The original normals and surface approximations remain documented limitations. No street address is added and no unverified texture license is invented.

## Windows CI dependency checkout correction

The first Windows workflow passed original-file and scene-data verification, then
failed during CMake configuration because the runner's preinstalled vcpkg checkout
did not contain the pinned baseline object. The workflow now explicitly fetches and
checks out the pinned vcpkg commit and bootstraps its matching tool before configuring.
This changes dependency provisioning; house geometry and rendering code are unchanged.
