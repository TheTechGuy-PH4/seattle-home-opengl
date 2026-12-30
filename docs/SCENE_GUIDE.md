# Understanding the scene

The project asks a graphics question: how can a recognizable house exterior be assembled from simple geometry, given surface appearance, illuminated, and explored interactively?

## From triangles to a house

The original source contains fourteen active component meshes. These include the garage and entry shells, lower roof, upper house, left/right upper structures, upper roof and windows, front steps, front door, garage door, office windows, lawn, and driveway. Mesh names describe code components, not measured building parts or construction specifications.

A vertex carries a 3D position, an artist-provided normal used for lighting, and two texture coordinates. Indices group vertices into triangles. The maintained renderer transcribes the original arrays and removes ten exact duplicate triangles. It draws 119 house/landscape triangles plus a separate 12-triangle light marker. The [derived scene inventory](scene-audit.json) lists component counts and texture hashes.

## What the lighting settings mean

| Setting | Meaning in the rendered scene |
|---|---|
| Ambient strength 0.3 | Keeps surfaces visible even when the point light is not facing them |
| Diffuse response | Makes a surface brighter when its normal points toward the light |
| Specular intensity 0.8 | Controls the strength of highlights |
| Highlight exponent 16 | Controls the concentration of those highlights |
| Light orbit 45 degrees/second | Moves the original point-light position around the vertical axis |
| Roof texture scale 2 | Tiles the lower roof image more often; other active components use scale 1 |

These are visual rendering parameters, not measured illumination, material reflectance, or physical light-transport calibration. The fragment shader retains the course project's Phong-style model. It does not calculate cast shadows, occlusion, reflections, or physically based materials.

## Camera and projection

Perspective makes farther objects appear smaller; orthographic projection keeps parallel directions parallel. The camera uses a 45-degree default vertical field of view, with wheel zoom limited to 15–75 degrees. Mouse pitch is limited to avoid an up-direction singularity. The framebuffer's actual width and height determine aspect ratio, including high-DPI windows and resizing. When minimized, rendering waits rather than dividing by a zero height.

Camera preset positions are chosen to reveal the existing scene; they are not views recovered from reference photography. The house uses the original factor-two model scale and the intended 50-degree rotation. Units are arbitrary scene coordinates.

## Screenshots

- [Overview](screenshots/overview.png)
- [Front](screenshots/front.png)
- [Side](screenshots/side.png)
- [Orthographic](screenshots/orthographic.png)

These files come from the maintained application using `--hidden --frames 3 --fixed-time 2` and the named view. A dedicated framebuffer provides the capture dimensions independently of hidden-window behavior. Software OpenGL rendering makes the images reproducible enough for inspection; exact pixel equality across different drivers is not promised.

## Limitations

The model is a simplified exterior. It has approximate/shared vertex normals, stretched or low-resolution textures, and some overlapping/non-manifold surfaces. Removing exact duplicate index triples does not repair every geometric overlap. The archived fence is commented-out code and is not an active feature. The downstairs-bathroom texture is not used by an active mesh. A file called `House Texture.png` in the archive actually contains the same JPEG bytes as `House Texture.jpg` and is not used as a second material.

There is no interior, collision detection, physics, measured-scale survey, BIM/CAD export, real building verification, or demonstrated FPS target. The revised screenshots are not evidence of a measured improvement over a reconstructed original runtime, which was not available.
