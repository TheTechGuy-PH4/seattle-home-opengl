# Authorship, dependencies, and preserved materials

Phillip Hogan created the original CS330 house scene for undergraduate Computer Graphics and Visualization coursework at Southern New Hampshire University. The repository's original four commits date to 2022-06-23. The user identifies the modeled building as his former Seattle home; no street address or surveyed dimensions are added.

The original source references externally located camera and stb image headers that were not committed. Its organization and API style resemble common course/LearnOpenGL examples. The original repository does not establish a complete starter-code attribution history; this project does not claim that general graphics techniques or third-party libraries were invented by the author. The maintained camera is a new implementation rather than a reconstruction of the missing header.

ChatGPT assisted with the audit, maintained code, tests, documentation, and validation workflow. Screenshots were rendered by the compiled application; they are not AI-generated illustrations.

## Third-party libraries

- **GLFW**, OpenGL window/context/input library: https://www.glfw.org/ ; zlib/libpng-style upstream license.
- **GLEW**, OpenGL function loading: https://glew.sourceforge.net/ ; upstream license notices apply.
- **GLM**, graphics mathematics: https://github.com/g-truc/glm ; upstream license notices apply.
- **stb_image 2.34** and **stb_image_write 1.19**, https://github.com/nothings/stb ; vendored at commit `21866938dc8288aec83f31bb02e655a0d3847cd7`. Original dual MIT/public-domain license is retained in `third_party/stb/LICENSE`; file hashes are in `third_party/stb/PROVENANCE.json`.

GLFW, GLEW, and GLM are installed through the operating system or vcpkg and are not copied into this source repository. Keep their license notices when distributing binaries. The Windows manifest pins a vcpkg registry baseline rather than claiming to reproduce the original coursework environment.

## Texture assets and repository license

The house, window, door, lawn, driveway, and fence images are preserved from the original repository. Their upstream sources and redistribution terms were not recorded. They are not newly attributed as the author's photography, assigned a stock-image license, or relabeled public domain. The source audit records bytes and usage, not legal clearance.

No repository-wide license is selected by this maintenance update. Third-party licenses retain their own scope; publication on GitHub does not by itself grant additional permissions for the author's code or unverified texture assets.
