#ifndef TGAPI_H
#define TGAPI_H

#include <string>
#include <iostream>
#include <cstdlib>
#include <nlohmann/json.hpp>
// #include <libgccjit.h>
#include <fstream>
#include <typeinfo>
#include <type_traits>
#include <string>
#include <vector>
#include <iostream>
#include <regex>
#include <filesystem>
#include "../easydll.h"
#include <limits.h>

    #ifdef _WIN32
    #include <Windows.h>
    #else
    #include <unistd.h>
    #endif


#define TG_API __declspec(dllexport)

#define PATH_TO_STRING(x) [&x]() { \
    std::vector<std::string> strings; \
    for(auto to_string_item: x) strings.push_back(to_string_item.string());  \
    return strings; \
}()

using namespace nlohmann;

int runCommand(std::string command);

template<typename T>
void debugPrintArray(std::string prefix, std::string title, std::vector<T> array) {
    std::cout << "[" << prefix << "] " << title << ' ';
    std::cout << "[";
    if(array.empty()) {
        std::cout << "]" << std::endl;
        return;
    }
    else std::cout << std::endl;
    if constexpr(std::is_same_v<T, std::string>) {
        for(int i = 0; i < array.size(); i++) std::cout << "\t\"" << array[i] << "\"" << ", "[i == array.size() - 1] << std::endl;
    } else {
        for(int i = 0; i < array.size(); i++) std::cout << "\t" << array[i] << ", "[i == array.size() - 1] << std::endl;
    }
    std::cout << "]" << std::endl;
}

void debugPrint(std::string prefix, std::string message);

bool runBuilder(json data, std::filesystem::path output_path, std::string builder);

std::vector<std::filesystem::path> findFilesByRegex(const std::string& pattern);

#endif