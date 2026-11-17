#pragma once

#include <cstddef>
#include <filesystem>
#include <optional>
#include <vector>

namespace Utils {

std::optional<std::vector<std::byte>> LoadRawFile(const std::filesystem::path& filePath);

}