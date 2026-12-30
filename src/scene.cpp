// Vertex coordinates, artist normals and UVs transcribed from the preserved course source.
// Only exact duplicate index triples (irrespective of winding) are removed.
#include "seattle_home/scene.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <set>
#include <stdexcept>
#include <glm/gtc/matrix_transform.hpp>

namespace seattle_home {
namespace {
void append_mesh(Scene& scene, MeshData mesh) {
    validate_mesh(mesh);
    std::set<std::array<std::uint16_t, 3>> seen;
    std::vector<std::uint16_t> clean;
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        std::array<std::uint16_t, 3> key{mesh.indices[i], mesh.indices[i+1], mesh.indices[i+2]};
        std::sort(key.begin(), key.end());
        if (seen.insert(key).second) {
            clean.insert(clean.end(), mesh.indices.begin() + i, mesh.indices.begin() + i + 3);
        } else {
            ++scene.duplicate_triangles_removed;
        }
    }
    mesh.indices = std::move(clean);
    scene.meshes.push_back(std::move(mesh));
}
} // namespace

void validate_mesh(const MeshData& mesh) {
    if (mesh.vertices.empty() || mesh.indices.empty() || mesh.indices.size() % 3 != 0)
        throw std::runtime_error("Invalid triangle mesh: " + mesh.name);
    for (const auto& v : mesh.vertices) {
        for (float x : {v.position.x, v.position.y, v.position.z, v.normal.x,
                        v.normal.y, v.normal.z, v.uv.x, v.uv.y}) {
            if (!std::isfinite(x)) throw std::runtime_error("Non-finite vertex: " + mesh.name);
        }
        if (glm::dot(v.normal, v.normal) < 1e-8f)
            throw std::runtime_error("Zero normal: " + mesh.name);
    }
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        for (std::size_t j = i; j < i+3; ++j)
            if (mesh.indices[j] >= mesh.vertices.size())
                throw std::runtime_error("Out-of-range index: " + mesh.name);
        const auto ab = mesh.vertices[mesh.indices[i+1]].position - mesh.vertices[mesh.indices[i]].position;
        const auto ac = mesh.vertices[mesh.indices[i+2]].position - mesh.vertices[mesh.indices[i]].position;
        if (glm::dot(glm::cross(ab, ac), glm::cross(ab, ac)) < 1e-12f)
            throw std::runtime_error("Degenerate triangle: " + mesh.name);
    }
}

glm::mat4 scene_transform() {
    return glm::rotate(glm::mat4(1.0f), glm::radians(50.0f), glm::vec3(0, 1, 0))
         * glm::scale(glm::mat4(1.0f), glm::vec3(2.0f));
}

Scene build_scene() {
    Scene scene;
    append_mesh(scene, MeshData{"garage shell", "House Texture.jpg", {
        {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{0.5f, -0.2f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.2f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{0.5f, -0.2f, -0.6f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{0.5f, 0.5f, -0.6f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-0.5f, 0.5f, -0.6f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.2f, -0.6f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
    }, {0, 1, 3, 1, 2, 3, 0, 1, 4, 0, 4, 5, 0, 5, 6, 0, 3, 6, 4, 5, 6, 4, 6, 7, 2, 3, 6, 2, 6, 7, 1, 4, 7, 1, 2, 7}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"lower roof", "Roof Tile.jpg", {
        {{0.0f, 1.0f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{-1.49f, 1.0f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{0.6f, 0.5f, 0.1f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{0.6f, 0.5f, -0.7f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-1.49f, 0.5f, 0.1f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.49f, 0.5f, -0.7f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
    }, {0, 2, 3, 3, 0, 2, 0, 4, 2, 4, 1, 5, 1, 5, 4, 1, 0, 4, 1, 0, 5, 5, 3, 0, 3, 4, 5, 3, 2, 4}, glm::vec2(2.0f)});
    append_mesh(scene, MeshData{"lawn", "Kentucky Bluegrass Lawn.jpg", {
        {{-2.0f, -0.2f, 2.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{1.5f, -0.2f, 2.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{1.5f, -0.2f, -2.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-2.0f, -0.2f, -2.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 0}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"driveway", "Driveway.jpg", {
        {{0.3f, -0.19f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.3f, -0.19f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{0.3f, -0.19f, 2.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.3f, -0.19f, 2.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
    }, {0, 1, 3, 2, 0, 3, 3, 2, 0}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"entrance shell", "House Texture.jpg", {
        {{-1.49f, 0.5f, -0.2f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.49f, -0.2f, -0.2f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.2f, -0.2f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, -0.2f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.49f, 0.5f, -0.6f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-1.49f, -0.2f, -0.6f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.2f, -0.6f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f, 0.5f, -0.6f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
    }, {0, 1, 3, 1, 2, 3, 0, 1, 4, 0, 4, 5, 0, 5, 6, 0, 3, 6, 4, 5, 6, 4, 6, 7, 2, 3, 6, 2, 6, 7, 1, 4, 7, 1, 2, 7, 4, 5, 1}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"upper house", "Side House Texture.jpg", {
        {{-1.5f, 1.3f, -0.21f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.5f, -0.2f, -0.21f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{0.0f, -0.2f, -0.21f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{0.0f, 1.3f, -0.21f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.5f, 1.3f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-1.5f, -0.2f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{0.0f, -0.2f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{0.0f, 1.3f, -1.0f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 6, 6, 3, 7, 7, 6, 5, 5, 7, 4, 4, 5, 1, 1, 0, 5, 5, 4, 0, 0, 7, 4, 3, 7, 0}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"right wall", "RightLeftHouseTexture.jpg", {
        {{-0.01f, 1.3f, -0.15f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.01f, 0.7f, -0.15f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.51f, 0.7f, -0.15f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.51f, 1.3f, -0.15f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.26f, 1.5f, -0.15f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.01f, 1.3f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-0.01f, 0.7f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.51f, 0.7f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{-0.51f, 1.3f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{-0.26f, 1.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 7, 7, 3, 8, 8, 7, 6, 6, 8, 5, 5, 6, 1, 1, 5, 0, 0, 4, 3, 3, 4, 8, 8, 9, 4, 4, 5, 9, 5, 4, 0, 3, 0, 4, 8, 9, 5, 5, 8, 9}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"left wall", "RightLeftHouseTexture.jpg", {
        {{-1.49f, 1.3f, -0.15f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.49f, 0.7f, -0.15f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.99f, 0.7f, -0.15f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.99f, 1.3f, -0.15f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.24f, 1.5f, -0.15f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.49f, 1.3f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{-1.49f, 0.7f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.99f, 0.7f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{-0.99f, 1.3f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{-1.24f, 1.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 7, 7, 3, 8, 8, 7, 6, 6, 8, 5, 5, 6, 1, 1, 5, 0, 0, 4, 3, 3, 4, 8, 8, 9, 4, 4, 5, 9, 5, 4, 0, 3, 0, 4, 8, 9, 5, 5, 8, 9}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"upper roof", "Roof Tile.jpg", {
        {{0.01f, 1.31f, -0.13f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{0.01f, 1.31f, -1.01f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.26f, 1.51f, -0.15f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.53f, 1.31f, -0.13f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.53f, 1.31f, -0.14f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.26f, 1.51f, -0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.51f, 1.31f, -0.13f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.51f, 1.31f, -1.01f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-1.24f, 1.51f, -0.13f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.97f, 1.31f, -0.13f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.97f, 1.31f, -0.14f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.24f, 1.51f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
    }, {0, 1, 2, 0, 2, 5, 2, 5, 1, 5, 4, 2, 4, 3, 2, 1, 7, 5, 7, 11, 5, 11, 10, 5, 10, 4, 5, 10, 9, 8, 8, 10, 11, 11, 8, 7, 7, 6, 8}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"upper windows", "TopHouseWindowTexture.jpg", {
        {{-0.04f, 1.2f, -0.14f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.04f, 0.9f, -0.14f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.48f, 0.9f, -0.14f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.48f, 1.2f, -0.14f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.46f, 1.2f, -0.14f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.46f, 0.9f, -0.14f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-1.02f, 0.9f, -0.14f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-1.02f, 1.2f, -0.14f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 1, 4, 5, 6, 6, 4, 7, 7, 6, 5}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"front steps", "Driveway.jpg", {
        {{-0.5f, -0.2f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.1f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.5f, -0.1f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-1.5f, -0.2f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.2f, -0.2f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f, -0.1f, -0.2f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.5f, -0.1f, -0.2f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-1.5f, -0.2f, -0.2f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.9f, -0.19f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.7f, -0.19f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.9f, -0.19f, 0.3f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.7f, -0.19f, 0.1f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-0.3f, -0.19f, 0.1f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.3f, -0.19f, 0.3f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 7, 7, 6, 2, 2, 3, 7, 7, 4, 0, 1, 5, 6, 6, 1, 2, 2, 6, 5, 8, 9, 10, 10, 11, 9, 9, 8, 10, 10, 13, 11, 11, 12, 13}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"front door", "FrontDoor.jpg", {
        {{-0.9f, -0.1f, -0.19f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.9f, 0.35f, -0.19f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.7f, 0.35f, -0.19f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.7f, -0.1f, -0.19f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 1}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"garage door", "Garage.jpg", {
        {{0.3f, 0.4f, 0.01f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{0.3f, -0.2f, 0.01f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-0.3f, -0.2f, 0.01f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-0.3f, 0.4f, 0.01f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 1}, glm::vec2(1.0f)});
    append_mesh(scene, MeshData{"office windows", "OfficeWindow.jpg", {
        {{-1.05f, 0.4f, -0.19f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.05f, 0.1f, -0.19f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-1.2f, 0.1f, -0.19f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-1.2f, 0.4f, -0.19f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
        {{-1.3f, 0.4f, -0.19f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-1.3f, 0.1f, -0.19f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{-1.45f, 0.1f, -0.19f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{-1.45f, 0.4f, -0.19f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
    }, {0, 1, 2, 2, 0, 3, 3, 2, 1, 4, 5, 6, 6, 4, 7, 7, 6, 5}, glm::vec2(1.0f)});
    return scene;
}

MeshData light_marker() {
    MeshData mesh{"light marker", "", {
        {{-.5f,-.5f,-.5f},{0,0,-1},{0,0}}, {{.5f,-.5f,-.5f},{0,0,-1},{0,0}},
        {{.5f,.5f,-.5f},{0,0,-1},{0,0}}, {{-.5f,.5f,-.5f},{0,0,-1},{0,0}},
        {{-.5f,-.5f,.5f},{0,0,1},{0,0}}, {{.5f,-.5f,.5f},{0,0,1},{0,0}},
        {{.5f,.5f,.5f},{0,0,1},{0,0}}, {{-.5f,.5f,.5f},{0,0,1},{0,0}}
    }, {0,1,2,0,2,3,4,5,6,4,6,7,0,1,5,0,5,4,2,3,7,2,7,6,1,2,6,1,6,5,0,3,7,0,7,4}};
    validate_mesh(mesh);
    return mesh;
}
} // namespace seattle_home
