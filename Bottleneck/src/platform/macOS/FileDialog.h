#pragma once
#include <filesystem>
#include <string>
#include <vector>

std::filesystem::path openMacFileDialog(
    const std::vector<std::string>& extensions = {},
    const std::filesystem::path& initialDir = {}
);

std::filesystem::path saveMacFileDialog(
    const std::string& defaultName = "Untitled",
    const std::vector<std::string>& extensions = {},
    const std::filesystem::path& initialDir = {}
);
