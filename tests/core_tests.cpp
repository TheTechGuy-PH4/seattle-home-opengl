#include "seattle_home/scene.hpp"
#include "seattle_home/camera.hpp"
#include "seattle_home/app.hpp"
#include <cmath>
#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int checks=0;
void require(bool condition,const std::string& message) {
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
void rejects(const std::function<void()>& operation,const std::string& message) {
    bool rejected=false;
    try { operation(); } catch (const std::exception&) { rejected=true; }
    require(rejected,message);
}
seattle_home::Options options(std::vector<std::string> args) {
    args.insert(args.begin(),"seattle-home");
    std::vector<char*> raw;
    for (auto& arg : args) raw.push_back(arg.data());
    return seattle_home::parse_options(static_cast<int>(raw.size()),raw.data());
}
bool near(float a,float b) { return std::abs(a-b)<1e-5f; }
}
int main() {
    using namespace seattle_home;
    try {
        const auto scene=build_scene();
        require(scene.meshes.size()==14,"All 14 active coursework components must be retained.");
        require(scene.duplicate_triangles_removed==10,"Only the 10 exact duplicate triangles should be removed.");
        const std::vector<std::size_t> expected_vertices{8,6,4,4,8,8,10,10,12,8,14,4,4,8};
        for (std::size_t i=0;i<scene.meshes.size();++i) {
            validate_mesh(scene.meshes[i]);
            require(scene.meshes[i].vertices.size()==expected_vertices[i],"Original vertex count changed.");
        }
        require(scene.meshes[11].texture=="FrontDoor.jpg","Front door material changed.");
        require(scene.meshes[13].texture=="OfficeWindow.jpg","Office texture must have its own binding.");
        auto marker=light_marker();
        require(marker.indices.size()==36 && marker.vertices.size()==8,"Lamp must own a correctly sized cube.");
        auto broken=scene.meshes.front();broken.indices[0]=65000;
        rejects([&]{validate_mesh(broken);},"Out-of-range index was accepted.");
        broken=scene.meshes.front();broken.indices.pop_back();
        rejects([&]{validate_mesh(broken);},"Incomplete triangle was accepted.");
        broken=scene.meshes.front();broken.vertices[0].position.x=std::numeric_limits<float>::quiet_NaN();
        rejects([&]{validate_mesh(broken);},"Non-finite geometry was accepted.");
        broken=scene.meshes.front();broken.indices[1]=broken.indices[0];
        rejects([&]{validate_mesh(broken);},"Degenerate triangle was accepted.");
        const auto transformed=scene_transform()*glm::vec4(1,0,0,1);
        require(near(transformed.x,2*std::cos(glm::radians(50.0f))),"Model rotation must convert degrees to radians.");
        Camera camera;camera.position={0,0,3};camera.look_at({0,0,0});
        require(near(camera.forward().z,-1),"Camera must face the target.");
        camera.move(1,0,0);require(near(camera.position.z,2),"Forward navigation is incorrect.");
        camera.turn(0,10000);require(camera.pitch==89,"Pitch must avoid a singular up direction.");
        camera.zoom(10000);require(camera.fov==15,"Minimum field of view is incorrect.");
        camera.zoom(-10000);require(camera.fov==75,"Maximum field of view is incorrect.");
        camera.fov=45;
        const auto narrow=projection(camera,800,600,false),wide=projection(camera,1600,600,false);
        require(near(narrow[0][0],2*wide[0][0]),"Projection must follow the live framebuffer aspect ratio.");
        require(near(narrow[1][1],1/std::tan(glm::radians(22.5f))),"Field of view must use radians.");
        const auto smoke=options({"--smoke"});
        require(smoke.hidden && smoke.frames==3 && smoke.fixed_time==0,"Smoke mode must be finite and deterministic.");
        const auto capture=options({"--screenshot","frame.png"});
        require(capture.frames==1,"Standalone screenshot mode must terminate.");
        const auto sized=options({"--width","801","--height","603","--view","front","--orthographic"});
        require(sized.width==801 && sized.height==603 && sized.orthographic,"Options did not preserve the requested view.");
        for (const auto& args : std::vector<std::vector<std::string>>{
            {"--frames","0"},{"--frames","3oops"},{"--width","99999"},{"--height","0"},
            {"--hidden"},{"--view","invalid"},{"--fixed-time","nan"},{"--fixed-time","-1"},
            {"--assets"},{"--unknown"},{"--screenshot","frame.jpg"}}) {
            rejects([&]{options(args);},"Malformed command line was accepted.");
        }
        std::cout << "Passed " << checks << " geometry, camera, and command-line assertions.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';return 1;
    }
}
