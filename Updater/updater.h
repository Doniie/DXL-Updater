#pragma once

#include <filesystem>
#include <string>

namespace dxl {
struct UpdateConfig {
    std::string manifestUrl;
    std::filesystem::path targetDll;
    std::string currentVersion;
};

int RunUpdate(const UpdateConfig& config);
}
