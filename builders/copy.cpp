#include "tgapi.h"

extern "C" TG_API bool build(std::filesystem::path root, std::filesystem::path targetFolder, json data) {
    if(!data.contains("source") || !data.contains("destination")) {
        debugPrint("copy@builder", "Missing required fields in config file");
        return false;
    }

    std::vector<std::filesystem::path> files;
    try {
        files = findFilesByRegex(data["source"]);
    } catch (const std::exception& e) {
        debugPrint("copy@builder", "Failed to find resources: " + std::string(e.what()));
        return false;
    }

    debugPrintArray("copy@builder", "Resources", PATH_TO_STRING(files));

    for (const auto& file : files) {
        try {
            std::filesystem::copy(file, targetFolder / data["destination"] / file.filename());
        } catch (const std::filesystem::filesystem_error& e) {
            debugPrint("copy@builder", "Failed to copy file " + file.filename().string() + ": " + std::string(e.what()));
            return false;
        }
    }

    return true;
}