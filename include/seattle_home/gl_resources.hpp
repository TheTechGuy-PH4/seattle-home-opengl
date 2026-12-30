#pragma once
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>
#include <GL/glew.h>
#include "seattle_home/scene.hpp"

namespace seattle_home {
class Program {
public:
    Program(const std::filesystem::path& vertex, const std::filesystem::path& fragment);
    ~Program();
    Program(const Program&) = delete;
    Program& operator=(const Program&) = delete;
    void use() const;
    GLint uniform(const std::string& name);
    void set(const std::string& name, const glm::mat4& value);
    void set(const std::string& name, const glm::vec3& value);
    void set(const std::string& name, const glm::vec2& value);
    void set(const std::string& name, int value);
private:
    GLuint id_ = 0;
    std::unordered_map<std::string, GLint> uniforms_;
};
class GpuMesh {
public:
    explicit GpuMesh(const MeshData& mesh);
    ~GpuMesh();
    GpuMesh(const GpuMesh&) = delete;
    GpuMesh& operator=(const GpuMesh&) = delete;
    void draw() const;
private:
    GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;
    GLsizei count_ = 0;
};
class Texture {
public:
    explicit Texture(const std::filesystem::path& path);
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    void bind() const;
private:
    GLuint id_ = 0;
};
class OffscreenTarget {
public:
    OffscreenTarget(int width, int height);
    ~OffscreenTarget();
    OffscreenTarget(const OffscreenTarget&) = delete;
    OffscreenTarget& operator=(const OffscreenTarget&) = delete;
    void bind() const;
private:
    GLuint framebuffer_ = 0, color_ = 0, depth_ = 0;
};
std::vector<unsigned char> read_pixels(int width, int height);
void save_png(const std::filesystem::path& path, int width, int height,
              const std::vector<unsigned char>& pixels);
void check_gl(const std::string& stage);
} // namespace seattle_home
