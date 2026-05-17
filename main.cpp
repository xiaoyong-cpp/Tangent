#include "builders/tgapi.h"
#include "easydll.h"

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>

#include <nlohmann/json.hpp>

using namespace dll;
using namespace nlohmann;

int main() {
    try {
        std::string configPath = "tg_config.json";
        debugPrint("tangent", "Config path: " + configPath);
        std::ifstream config(configPath);
        if (!config.is_open()) {
            debugPrint("tangent", "Failed to open config file: " + configPath);
            return 1;
        }
        
        json doc;
        try {
            doc = json::parse(config);
        } catch (const json::parse_error& e) {
            debugPrint("tangent", "JSON parse error: " + std::string(e.what()));
            return 1;
        }
        debugPrint("tangent", ("Building " + std::string(doc["project"])));

        // Validate required fields
        if (!doc.contains("output") || !doc.contains("phase") || 
            !doc.contains("version") || !doc.contains("build") || doc["build"].empty()) {
            debugPrint("tangent", "Missing required fields in config file");
            return 1;
        }

        std::filesystem::path targetFolder = doc["output"];
        targetFolder /= doc["phase"];
        targetFolder /= doc["version"];

        try {
            std::filesystem::create_directories(targetFolder);
        } catch (const std::filesystem::filesystem_error& e) {
            debugPrint("tangent", "Failed to create directories: " + std::string(e.what()));
            return 1;
        }

        debugPrint("tangent", "Target folder: " + targetFolder.string());

        for(const auto& builder : doc["build"]) {
            debugPrint("tangent", std::string("Builder: ") + std::string(builder["builder"]));
            bool success = false;
            try {
                success = runBuilder(builder["data"], targetFolder, std::string(builder["builder"]));
            } catch (const std::exception& e) {
                debugPrint("tangent", "Builder exception: " + std::string(e.what()));
                return 1;
            }
            if(!success) {
                debugPrint("tangent", "Builder failed");
                return 1;
            }
        }
        
        debugPrint("tangent", "Builder success");
        return 0;
        
    } catch (const std::exception& e) {
        debugPrint("tangent", "Unexpected error: " + std::string(e.what()));
        return 1;
    } catch (...) {
        debugPrint("tangent", "Unknown error occurred");
        return 1;
    }
}