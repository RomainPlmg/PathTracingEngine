#include "Utils.hpp"

#include <cstddef>
#include <filesystem>
#include <fstream>

#include "Log.hpp"

namespace Utils {

std::optional<std::vector<std::byte>> LoadRawFile(const std::filesystem::path& filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file) {
        LOG_ERROR("Error opening file {} for reading", filePath.string());
        return std::nullopt;
    }

    const auto size = static_cast<std::streamsize>(file.tellg());
    file.seekg(0);

    std::vector<std::byte> buffer(static_cast<std::size_t>(size));
    if (size > 0 && !file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        LOG_ERROR("Invalid size {} in file {}", size, filePath.string());
        return std::nullopt;
    }

    return buffer;
}

}  // namespace Utils