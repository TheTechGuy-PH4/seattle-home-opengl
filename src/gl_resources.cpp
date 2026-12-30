#include "seattle_home/gl_resources.hpp"
#include <algorithm>
#include <cstddef>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <glm/gtc/type_ptr.hpp>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace seattle_home {
namespace {
std::string read_text(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Cannot read shader: " + path.string());
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}
GLuint compile(GLenum type, const std::filesystem::path& path) {
    const auto text = read_text(path);
    const char* source = text.c_str();
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint size = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &size);
        std::string log(static_cast<std::size_t>(std::max(size, 1)), '\0');
        glGetShaderInfoLog(shader, size, nullptr, log.data());
        glDeleteShader(shader);
        throw std::runtime_error("Shader compilation failed: " + path.string() + "\n" + log);
    }
    return shader;
}
} // namespace

Program::Program(const std::filesystem::path& vertex, const std::filesystem::path& fragment) {
    const auto v = compile(GL_VERTEX_SHADER, vertex);
    GLuint f = 0;
    try { f = compile(GL_FRAGMENT_SHADER, fragment); }
    catch (...) { glDeleteShader(v); throw; }
    id_ = glCreateProgram();
    glAttachShader(id_, v);
    glAttachShader(id_, f);
    glLinkProgram(id_);
    glDetachShader(id_, v);
    glDetachShader(id_, f);
    glDeleteShader(v);
    glDeleteShader(f);
    GLint success = 0;
    glGetProgramiv(id_, GL_LINK_STATUS, &success);
    if (!success) {
        GLint size = 0;
        glGetProgramiv(id_, GL_INFO_LOG_LENGTH, &size);
        std::string log(static_cast<std::size_t>(std::max(size, 1)), '\0');
        glGetProgramInfoLog(id_, size, nullptr, log.data());
        glDeleteProgram(id_);
        id_ = 0;
        throw std::runtime_error("Shader linking failed: " + log);
    }
}
Program::~Program() { glDeleteProgram(id_); }
void Program::use() const { glUseProgram(id_); }
GLint Program::uniform(const std::string& name) {
    const auto found = uniforms_.find(name);
    if (found != uniforms_.end()) return found->second;
    const GLint location = glGetUniformLocation(id_, name.c_str());
    if (location < 0) throw std::runtime_error("Missing shader uniform: " + name);
    uniforms_[name] = location;
    return location;
}
void Program::set(const std::string& n, const glm::mat4& v) { glUniformMatrix4fv(uniform(n),1,GL_FALSE,glm::value_ptr(v)); }
void Program::set(const std::string& n, const glm::vec3& v) { glUniform3fv(uniform(n),1,glm::value_ptr(v)); }
void Program::set(const std::string& n, const glm::vec2& v) { glUniform2fv(uniform(n),1,glm::value_ptr(v)); }
void Program::set(const std::string& n, int v) { glUniform1i(uniform(n),v); }

GpuMesh::GpuMesh(const MeshData& mesh) {
    validate_mesh(mesh);
    count_ = static_cast<GLsizei>(mesh.indices.size());
    glGenVertexArrays(1,&vao_);
    glGenBuffers(1,&vbo_);
    glGenBuffers(1,&ebo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER,vbo_);
    glBufferData(GL_ARRAY_BUFFER,static_cast<GLsizeiptr>(mesh.vertices.size()*sizeof(Vertex)),mesh.vertices.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,static_cast<GLsizeiptr>(mesh.indices.size()*sizeof(std::uint16_t)),mesh.indices.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(offsetof(Vertex,position)));
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(offsetof(Vertex,normal)));
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(offsetof(Vertex,uv)));
    for (GLuint i=0;i<3;++i) glEnableVertexAttribArray(i);
    glBindVertexArray(0);
}
GpuMesh::~GpuMesh() { glDeleteBuffers(1,&ebo_); glDeleteBuffers(1,&vbo_); glDeleteVertexArrays(1,&vao_); }
void GpuMesh::draw() const { glBindVertexArray(vao_); glDrawElements(GL_TRIANGLES,count_,GL_UNSIGNED_SHORT,nullptr); }

Texture::Texture(const std::filesystem::path& path) {
    int width=0,height=0,channels=0;
    stbi_set_flip_vertically_on_load(true);
    std::unique_ptr<unsigned char,decltype(&stbi_image_free)> image(
        stbi_load(path.string().c_str(),&width,&height,&channels,STBI_rgb_alpha),stbi_image_free);
    if (!image) throw std::runtime_error("Cannot load texture: " + path.string() + ": " + stbi_failure_reason());
    glGenTextures(1,&id_);
    glBindTexture(GL_TEXTURE_2D,id_);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    // Four-channel output avoids the original three-channel row-alignment bug.
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,image.get());
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,0);
}
Texture::~Texture() { glDeleteTextures(1,&id_); }
void Texture::bind() const { glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,id_); }

OffscreenTarget::OffscreenTarget(int width,int height) {
    glGenFramebuffers(1,&framebuffer_);
    glBindFramebuffer(GL_FRAMEBUFFER,framebuffer_);
    glGenTextures(1,&color_);
    glBindTexture(GL_TEXTURE_2D,color_);
    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,color_,0);
    glGenRenderbuffers(1,&depth_);
    glBindRenderbuffer(GL_RENDERBUFFER,depth_);
    glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT24,width,height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,depth_);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) {
        glDeleteRenderbuffers(1,&depth_); glDeleteTextures(1,&color_); glDeleteFramebuffers(1,&framebuffer_);
        throw std::runtime_error("Offscreen framebuffer is incomplete.");
    }
    glBindFramebuffer(GL_FRAMEBUFFER,0);
}
OffscreenTarget::~OffscreenTarget() { glDeleteRenderbuffers(1,&depth_); glDeleteTextures(1,&color_); glDeleteFramebuffers(1,&framebuffer_); }
void OffscreenTarget::bind() const { glBindFramebuffer(GL_FRAMEBUFFER,framebuffer_); }
std::vector<unsigned char> read_pixels(int width,int height) {
    std::vector<unsigned char> pixels(static_cast<std::size_t>(width)*height*3);
    glPixelStorei(GL_PACK_ALIGNMENT,1);
    glReadPixels(0,0,width,height,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
    glPixelStorei(GL_PACK_ALIGNMENT,4);
    check_gl("pixel readback");
    return pixels;
}
void save_png(const std::filesystem::path& path,int width,int height,const std::vector<unsigned char>& pixels) {
    if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path());
    stbi_flip_vertically_on_write(true);
    if (!stbi_write_png(path.string().c_str(),width,height,3,pixels.data(),width*3))
        throw std::runtime_error("Cannot write PNG: " + path.string());
}
void check_gl(const std::string& stage) {
    const GLenum error=glGetError();
    if (error!=GL_NO_ERROR) throw std::runtime_error("OpenGL error " + std::to_string(error) + " during " + stage);
}
} // namespace seattle_home
