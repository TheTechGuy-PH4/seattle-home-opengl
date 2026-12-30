#include "seattle_home/app.hpp"
#include <charconv>
#include <cmath>
#include <stdexcept>
#include <string_view>

namespace seattle_home {
Options parse_options(int argc,char** argv) {
    Options options;
    auto integer=[](const std::string& text,int minimum,int maximum) {
        int value=0;
        const auto result=std::from_chars(text.data(),text.data()+text.size(),value);
        if (result.ec!=std::errc() || result.ptr!=text.data()+text.size() || value<minimum || value>maximum)
            throw std::runtime_error("Integer argument out of range: " + text);
        return value;
    };
    for (int i=1;i<argc;++i) {
        const std::string key=argv[i];
        auto value=[&]() -> std::string {
            if (++i>=argc) throw std::runtime_error("Missing value for " + key);
            return argv[i];
        };
        if (key=="--help" || key=="-h") options.help=true;
        else if (key=="--assets") options.assets=value();
        else if (key=="--screenshot") options.screenshot=value();
        else if (key=="--width") options.width=integer(value(),64,4096);
        else if (key=="--height") options.height=integer(value(),64,4096);
        else if (key=="--frames") options.frames=integer(value(),1,1000000);
        else if (key=="--hidden") options.hidden=true;
        else if (key=="--orthographic") options.orthographic=true;
        else if (key=="--view") options.view=value();
        else if (key=="--fixed-time") {
            const auto text=value();std::size_t end=0;
            const double time=std::stod(text,&end);
            if (end!=text.size() || !std::isfinite(time) || time<0 || time>1000000)
                throw std::runtime_error("Invalid fixed time: " + text);
            options.fixed_time=time;
        }
        else if (key=="--smoke") { options.smoke=true; options.hidden=true; }
        else throw std::runtime_error("Unknown option: " + key);
    }
    if (options.help) return options;
    if (options.view!="overview" && options.view!="front" && options.view!="side" && options.view!="rear")
        throw std::runtime_error("View must be overview, front, side, or rear.");
    if (!options.screenshot.empty() && options.screenshot.extension()!=".png")
        throw std::runtime_error("Screenshot filename must end in .png.");
    if (options.smoke) { options.frames=3; options.fixed_time=0.0; }
    if (!options.screenshot.empty() && options.frames==0) options.frames=1;
    if (options.hidden && options.frames==0)
        throw std::runtime_error("Hidden execution requires --frames, --screenshot, or --smoke.");
    return options;
}
} // namespace seattle_home
