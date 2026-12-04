#pragma once

#include <filesystem>
#include <string>

namespace dxl {
std::string Sha256FileHex(const std::filesystem::path& file);
bool VerifyAuthenticodeTrust(const std::filesystem::path& file);
bool IsHttpsUrl(const std::string& url);
}
