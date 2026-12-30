#include "seattle_home/app.hpp"
#include "seattle_home/camera.hpp"
#include "seattle_home/gl_resources.hpp"
#include "seattle_home/build_config.hpp"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>

namespace seattle_home {
namespace {
class Window {
public:
    GLFWwindow* handle=nullptr;
    explicit Window(const Options& options) {
        glfwSetErrorCallback([](int code,const char* message) {
            std::cerr << "GLFW " << code << ": " << message << '\n';
        });
        if (!glfwInit()) throw std::runtime_error("GLFW initialization failed; check the graphics/display setup.");
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
        glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT,GL_TRUE);
#endif
        glfwWindowHint(GLFW_VISIBLE,options.hidden ? GLFW_FALSE : GLFW_TRUE);
        glfwWindowHint(GLFW_SAMPLES,4);
        handle=glfwCreateWindow(options.width,options.height,"Seattle Home | OpenGL Architectural Scene",nullptr,nullptr);
        if (!handle) { glfwTerminate(); throw std::runtime_error("Cannot create an OpenGL 3.3 core window."); }
        glfwMakeContextCurrent(handle);
        glewExperimental=GL_TRUE;
        const auto status=glewInit();
        if (status!=GLEW_OK) {
            glfwDestroyWindow(handle);glfwTerminate();handle=nullptr;
            throw std::runtime_error("GLEW initialization failed.");
        }
        // GLEW may probe an unsupported extension enum during core-context setup.
        while (glGetError()!=GL_NO_ERROR) {}
        glfwSwapInterval(options.hidden ? 0 : 1);
        std::cout << "OpenGL: " << glGetString(GL_VERSION) << "\nRenderer: " << glGetString(GL_RENDERER) << '\n';
    }
    ~Window() { if (handle) glfwDestroyWindow(handle);glfwTerminate(); }
    Window(const Window&)=delete;
    Window& operator=(const Window&)=delete;
};

std::filesystem::path find_assets(const Options& options,const std::filesystem::path& executable) {
    if (!options.assets.empty()) {
        if (!std::filesystem::is_directory(options.assets))
            throw std::runtime_error("Asset directory does not exist: " + options.assets.string());
        return std::filesystem::absolute(options.assets);
    }
    for (const auto& path : {std::filesystem::absolute(executable).parent_path()/"assets",
                            std::filesystem::current_path()/"assets",
                            std::filesystem::path(SEATTLE_HOME_SOURCE_ASSETS)}) {
        if (std::filesystem::is_regular_file(path/"shaders/scene.vert")) return path;
    }
    throw std::runtime_error("Cannot find assets. Supply --assets /path/to/assets.");
}

Camera preset(const std::string& name) {
    const glm::mat4 rotation=glm::rotate(glm::mat4(1),glm::radians(50.0f),glm::vec3(0,1,0));
    const glm::vec3 target=glm::vec3(scene_transform()*glm::vec4(-.65f,.6f,-.35f,1));
    glm::vec3 offset(5.0f,3.5f,7.2f);
    if (name=="front") offset=glm::vec3(0,1.0f,8.0f);
    if (name=="side") offset=glm::vec3(8,2,0);
    if (name=="rear") offset=glm::vec3(0,2,-8);
    Camera camera;
    camera.position=target+glm::vec3(rotation*glm::vec4(offset,0));
    camera.look_at(target);
    return camera;
}
struct Input {
    Camera camera;
    std::string initial_view;
    bool orthographic=false,orbit=true,captured=true,first_mouse=true;
    double last_x=0,last_y=0;
};
void callbacks(GLFWwindow* window,Input& input) {
    glfwSetWindowUserPointer(window,&input);
    glfwSetInputMode(window,GLFW_CURSOR,input.captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    glfwSetCursorPosCallback(window,[](GLFWwindow* w,double x,double y) {
        auto& state=*static_cast<Input*>(glfwGetWindowUserPointer(w));
        if (!state.captured) return;
        if (state.first_mouse) { state.last_x=x;state.last_y=y;state.first_mouse=false; }
        state.camera.turn(static_cast<float>(x-state.last_x),static_cast<float>(state.last_y-y));
        state.last_x=x;state.last_y=y;
    });
    glfwSetScrollCallback(window,[](GLFWwindow* w,double,double y) {
        static_cast<Input*>(glfwGetWindowUserPointer(w))->camera.zoom(static_cast<float>(y));
    });
    glfwSetKeyCallback(window,[](GLFWwindow* w,int key,int,int action,int) {
        if (action!=GLFW_PRESS) return;
        auto& state=*static_cast<Input*>(glfwGetWindowUserPointer(w));
        if (key==GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(w,true);
        if (key==GLFW_KEY_L) state.orbit=true;
        if (key==GLFW_KEY_K) state.orbit=false;
        if (key==GLFW_KEY_O) state.orthographic=true;
        if (key==GLFW_KEY_P) state.orthographic=false;
        if (key==GLFW_KEY_R) state.camera=preset(state.initial_view);
        if (key==GLFW_KEY_M) {
            state.captured=!state.captured;state.first_mouse=true;
            glfwSetInputMode(w,GLFW_CURSOR,state.captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        }
    });
}
void movement(GLFWwindow* window,Input& input,float dt) {
    auto held=[&](int key) { return glfwGetKey(window,key)==GLFW_PRESS ? 1.0f : 0.0f; };
    input.camera.move((held(GLFW_KEY_W)-held(GLFW_KEY_S))*dt*3.0f,
                      (held(GLFW_KEY_D)-held(GLFW_KEY_A))*dt*3.0f,
                      (held(GLFW_KEY_Q)-held(GLFW_KEY_E))*dt*3.0f);
}
} // namespace

int run_app(const Options& options,const std::filesystem::path& executable) {
    const auto assets=find_assets(options,executable);
    const auto scene=build_scene();
    Window window(options);
    // Every GPU owner below leaves scope before its OpenGL context is destroyed.
    {
        Program program(assets/"shaders/scene.vert",assets/"shaders/scene.frag");
        Program lamp(assets/"shaders/lamp.vert",assets/"shaders/lamp.frag");
        std::vector<std::unique_ptr<GpuMesh>> meshes;
        std::map<std::string,std::unique_ptr<Texture>> textures;
        for (const auto& mesh : scene.meshes) {
            meshes.push_back(std::make_unique<GpuMesh>(mesh));
            if (textures.find(mesh.texture)==textures.end())
                textures[mesh.texture]=std::make_unique<Texture>(assets/"textures"/mesh.texture);
        }
        GpuMesh marker(light_marker());
        std::unique_ptr<OffscreenTarget> target;
        if (options.hidden) target=std::make_unique<OffscreenTarget>(options.width,options.height);
        Input input{preset(options.view),options.view,options.orthographic,true,!options.hidden,true,0,0};
        callbacks(window.handle,input);
        glEnable(GL_DEPTH_TEST);
        program.use();program.set("uTexture",0);
        check_gl("scene initialization");
        std::cout << "Scene: " << scene.meshes.size() << " meshes, " << textures.size()
                  << " textures; removed " << scene.duplicate_triangles_removed << " exact duplicate triangles.\n";
        int frame=0;
        double previous=glfwGetTime(),elapsed=0;
        while (!glfwWindowShouldClose(window.handle) && (options.frames==0 || frame<options.frames)) {
            glfwPollEvents();
            const double now=glfwGetTime();
            const float dt=static_cast<float>(std::clamp(now-previous,0.0,0.1));previous=now;
            if (input.orbit) elapsed+=dt;
            if (!options.hidden) movement(window.handle,input,dt);
            int width=options.width,height=options.height;
            if (target) target->bind();
            else { glBindFramebuffer(GL_FRAMEBUFFER,0);glfwGetFramebufferSize(window.handle,&width,&height); }
            if (width==0 || height==0) { glfwWaitEventsTimeout(0.05);continue; }
            glViewport(0,0,width,height);
            glClearColor(.196078f,.6f,.8f,1);
            glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
            const double light_time=options.fixed_time.value_or(elapsed);
            const auto light=glm::vec3(glm::rotate(glm::mat4(1),glm::radians(45.0f)*static_cast<float>(light_time),glm::vec3(0,1,0))*glm::vec4(-8,6,6,1));
            const auto view=input.camera.view();
            const auto proj=projection(input.camera,width,height,input.orthographic);
            program.use();
            program.set("view",view);program.set("projection",proj);program.set("model",scene_transform());
            program.set("lightColor",glm::vec3(1));program.set("lightPos",light);program.set("viewPosition",input.camera.position);
            for (std::size_t i=0;i<meshes.size();++i) {
                textures.at(scene.meshes[i].texture)->bind();
                program.set("uvScale",scene.meshes[i].uv_scale);
                meshes[i]->draw();
            }
            lamp.use();lamp.set("view",view);lamp.set("projection",proj);
            lamp.set("model",glm::translate(glm::mat4(1),light)*glm::scale(glm::mat4(1),glm::vec3(.3f)));
            marker.draw();
            glBindVertexArray(0);glUseProgram(0);
            check_gl("frame rendering");
            ++frame;
            if (frame==options.frames && (options.smoke || !options.screenshot.empty())) {
                const auto pixels=read_pixels(width,height);
                if (options.smoke) {
                    std::size_t foreground=0;
                    for (std::size_t i=0;i<pixels.size();i+=3)
                        if (std::abs(int(pixels[i])-50)>3 || std::abs(int(pixels[i+1])-153)>3 || std::abs(int(pixels[i+2])-204)>3) ++foreground;
                    if (foreground<50) throw std::runtime_error("Smoke render contains no visible scene geometry.");
                    std::cout << "Smoke pixel check: " << foreground << " non-background pixels.\n";
                }
                if (!options.screenshot.empty()) {
                    save_png(options.screenshot,width,height,pixels);
                    std::cout << "Screenshot: " << options.screenshot.string() << '\n';
                }
            }
            if (!options.hidden) glfwSwapBuffers(window.handle);
        }
        glBindFramebuffer(GL_FRAMEBUFFER,0);
        std::cout << "Rendered " << frame << " frames successfully.\n";
    }
    check_gl("resource cleanup");
    return 0;
}
} // namespace seattle_home
