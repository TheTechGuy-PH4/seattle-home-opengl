#pragma once
#include <filesystem>
#include <optional>
#include <string>

namespace seattle_home {
struct Options {
    int width=1280, height=800, frames=0;
    bool hidden=false, smoke=false, orthographic=false, help=false;
    std::optional<double> fixed_time;
    std::string view="overview";
    std::filesystem::path assets, screenshot;
};
Options parse_options(int argc, char** argv);
int run_app(const Options& options, const std::filesystem::path& executable);
} // namespace seattle_home
