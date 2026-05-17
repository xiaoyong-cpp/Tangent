#include "tgapi.h"
#include <stdexcept>

extern "C" {

TG_API bool build(std::filesystem::path root, std::filesystem::path output_path, json config) {
    try {
        debugPrint("msvc@builder", "Reading config...");
        
        try {
            std::string linkFlags = [&config, &root]() -> std::string {
                std::string result = "";

                for(auto flag: config["libraries"]) {
                    result += std::string(flag) + " ";
                }

                if(!config.contains("link_dirs")) return result;
                std::vector<std::filesystem::path> files = findFilesByRegex(config["link_dirs"]);
                for(auto flag: files) {
                    // 添加根目录前缀
                    std::filesystem::path fullPath = root / flag;
                    result += std::string("/libpath:\"") + std::string(fullPath.string()) + "\" ";
                }
                debugPrintArray("msvc@builder", "Link flags:", PATH_TO_STRING(files));
                return result;
            }();

            std::string headerFlags = [&config, &root]() -> std::string {
                std::string result = "";
                if(!config.contains("include_dirs")) return result;
                std::vector<std::filesystem::path> files = findFilesByRegex(config["include_dirs"]);
                
                for(auto flag: files) {
                    // 添加根目录前缀
                    std::filesystem::path fullPath = root / flag;
                    result += std::string("/I\"") + std::string(fullPath.string()) + " ";
                }
                debugPrintArray("msvc@builder", "Header flags:", PATH_TO_STRING(files));
                return result;
            }();

            std::string sourceFiles = [&config, &root]() -> std::string {
                std::string result = "";
                if(!config.contains("source_files")) {
                    debugPrint("msvc@builder", "No source files specified.");
                    throw std::runtime_error("No source files specified.");
                    return result;
                }
                std::vector<std::filesystem::path> files = findFilesByRegex(config["source_files"]);
                
                for(auto flag: files) {
                    // 添加根目录前缀
                    std::filesystem::path fullPath = root / flag;
                    result += "\"" + std::string(fullPath.string()) + "\" ";
                }
                debugPrintArray("msvc@builder", "Source files:", PATH_TO_STRING(files));
                return result;
            }();

            std::string defineFlags = [&config]() -> std::string {
                if(!config.contains("defines")) return "";
                std::string result = "";
                for(auto flag: config["defines"]) {
                    result += std::string("/D\"") + std::string(flag) + " ";
                }
                debugPrintArray("msvc@builder", "Define flags:", std::vector<std::string>(config["defines"]));
                return result;
            }();

            std::string otherFlags = [&config]() -> std::string {
                if(!config.contains("flags")) return "";
                std::string result = "";
                for(auto flag: config["flags"]) {
                    result += std::string(flag) + " ";
                }
                debugPrintArray("msvc@builder", "Other flags:", std::vector<std::string>(config["flags"]));
                return result;
            }();

            std::string compiler = config.value("compiler", "cl.exe");
            std::string version = config.value("standard", "c++17");
            if(!config.contains("output")) {
                debugPrint("msvc@builder", "No output file specified.");
                throw std::runtime_error("No output folder specified.");
                return false;
            }
            
            std::filesystem::create_directories((output_path / std::string(config["output"])).parent_path());

            std::string output = (output_path / std::string(config["output"])).string();
            std::string inputEncode = config.value("decode", json()).value("input", "UTF-8");
            std::string outputEncode = config.value("decode", json()).value("output", "UTF-8");

            std::filesystem::path outputPath = root / output;
            std::string command = compiler + " " + otherFlags + " " + linkFlags + " " + defineFlags + " " + headerFlags + " " + sourceFiles + " /Fe\"" + outputPath.string() + "\" /std:" + version + " /source-charset:" + inputEncode + " /execution-charset:" + outputEncode;
            debugPrint("msvc@builder", "Command: " + command);
            
            return system(command.c_str()) == 0;
        }
        catch (const std::exception& e) {
            debugPrint("msvc@builder", "Exception occurred: " + std::string(e.what()));
            return false;
        }
        catch (...) {
            debugPrint("msvc@builder", "Unknown exception occurred");
            return false;
        }
    }
    catch (const std::exception& e) {
        debugPrint("msvc@builder", "Outer exception: " + std::string(e.what()));
        return false;
    }
    catch (...) {
        debugPrint("msvc@builder", "Outer unknown exception occurred");
        return false;
    }
}

}