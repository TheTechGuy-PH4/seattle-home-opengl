#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <glm/glm.hpp>

namespace seattle_home {
struct Vertex { glm::vec3 position; glm::vec3 normal; glm::vec2 uv; };
struct MeshData {
    std::string name;
    std::string texture;
    std::vector<Vertex> vertices;
    std::vector<std::uint16_t> indices;
    glm::vec2 uv_scale{1.0f};
};
struct Scene {
    std::vector<MeshData> meshes;
    std::size_t duplicate_triangles_removed = 0;
};
Scene build_scene();
MeshData light_marker();
void validate_mesh(const MeshData& mesh);
glm::mat4 scene_transform();
} // namespace seattle_home
