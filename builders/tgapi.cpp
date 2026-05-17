#include "tgapi.h"

void debugPrint(std::string prefix, std::string message) {
    std::cout << "[" << prefix << "] " << message << std::endl;
}

bool runBuilder(json data, std::filesystem::path output_path, std::string builder) {
    std::filesystem::path executablePath;
    #ifdef _WIN32
        wchar_t path[MAX_PATH];
        GetModuleFileNameW(nullptr, path, MAX_PATH);
        executablePath = std::filesystem::path(path);
    #else
        char result[MAX_PATH];

        ssize_t count = readlink("/proc/self/exe", result, MAX_PATH);
        executablePath = std::filesystem::path(std::string(result, (count > 0) ? count : 0));
    #endif
    executablePath = executablePath.parent_path();
    debugPrint("nil", "Calling: " + ((executablePath / "builders" / (builder + ".dll")).string()));
    dll::Library lib((executablePath / "builders" / (builder + ".dll")).string());
    auto buildFunc = lib.GetFunction<bool(std::filesystem::path, std::filesystem::path, json)>("build");
    
    return buildFunc(std::filesystem::current_path(), output_path, data);
}

std::vector<std::filesystem::path> findFilesByRegex(const std::string& pattern) {
    std::vector<std::filesystem::path> matchedFiles;
    std::regex regexPattern(pattern);
    
    // 获取程序运行目录（当前工作目录）
    std::filesystem::path currentPath = std::filesystem::current_path();
    
    try {
        // 递归遍历目录
        for (const auto& entry : std::filesystem::recursive_directory_iterator(currentPath)) {
            if (std::filesystem::is_regular_file(entry.path())) {
                std::string filename = entry.path().filename().string();
                if (std::regex_match(filename, regexPattern)) {
                    matchedFiles.push_back(entry.path());
                }
            }
        }
    } catch (const std::filesystem::filesystem_error& e) {
        // 处理权限不足等错误（可根据需要添加日志）
        // 此处简单返回已匹配的文件
    }
    
    return matchedFiles;
}