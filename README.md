# Tangent

一个基于 JSON 配置的自动化构建工具，支持通过插件化的构建器系统来编译和管理项目。

## 项目结构

```
tangent/
├── bin/                 # 构建输出目录
│   ├── alpha/           # Alpha 阶段版本
│   └── beta/            # Beta 阶段版本
├── builders/            # 构建器插件目录
│   ├── copy.cpp         # 文件复制构建器
│   ├── gcc-g++.cpp      # GCC/G++ 编译器构建器
│   ├── msvc.cpp         # MSVC 编译器构建器
│   ├── tgapi.cpp        # 构建器 API 实现
│   └── tgapi.h          # 构建器 API 头文件
├── main.cpp             # 主程序入口
├── easydll.h            # DLL 加载辅助库
├── tg_config.json       # 构建配置文件
└── Makefile             # 项目构建脚本
```

## 功能特性

- **插件化架构**: 支持动态加载构建器插件（DLL）
- **JSON 配置**: 使用 JSON 文件定义构建流程
- **多阶段构建**: 支持 alpha/beta 等多阶段版本管理
- **多编译器支持**: 内置 GCC/G++ 和 MSVC 编译器支持
- **文件复制支持**: 支持文件复制操作

## 配置文件

配置文件 `tg_config.json` 示例：

```json
{
    "project": "Tangent",
    "phase": "beta",
    "version": "0.0.3",
    "output": "bin",
    "build": [
        {
            "builder": "gcc-g++",
            "data": {
                "compiler": "g++",
                "source_files": "(main\\.cpp)|(tgapi\\.cpp)",
                "include_dirs": "[iI]ncludes?",
                "link_dirs": "[lL]ibs?",
                "output": "tg.exe",
                "libraries": [],
                "standard": "c++17",
                "defines": [],
                "flags": [],
                "decode": {
                    "input": "UTF-8",
                    "output": "UTF-8"
                }
            }
        }
    ]
}
```

### 配置字段说明

| 字段 | 类型 | 说明 |
|------|------|------|
| `project` | string | 项目名称 |
| `phase` | string | 构建阶段（alpha/beta） |
| `version` | string | 版本号 |
| `output` | string | 输出目录 |
| `build` | array | 构建步骤数组 |

### 构建器配置

每个构建步骤支持以下字段：

| 字段 | 类型 | 说明 |
|------|------|------|
| `builder` | string | 构建器名称（gcc-g++/copy/msvc） |
| `data.compiler` | string | 编译器路径（gcc-g++） |
| `data.source_files` | string | 源文件匹配正则表达式 |
| `data.include_dirs` | string | 头文件目录匹配正则表达式 |
| `data.link_dirs` | string | 链接库目录匹配正则表达式 |
| `data.output` | string | 输出文件路径 |
| `data.libraries` | array | 链接库列表 |
| `data.standard` | string | C++ 标准版本 |
| `data.defines` | array | 预定义宏列表 |
| `data.flags` | array | 额外编译标志 |
| `data.decode.input` | string | 输入编码 |
| `data.decode.output` | string | 输出编码 |

## 构建器类型

### gcc-g++ 构建器

使用 GCC/G++ 编译器编译 C++ 源代码。

### msvc 构建器

使用 MSVC 编译器编译 C++ 源代码。

### copy 构建器

复制文件到指定位置。

## 开发自定义 Builder 模组

Tangent 支持通过 DLL 插件方式扩展自定义构建器。以下是开发自定义 builder 的完整指南。

### Builder 接口规范
前置：
```cpp
#include "tgapi.h"
// 确保能够调用 debugPrint、debugPrintArray 等函数和 TG_API 宏
自定义 builder 必须实现以下函数签名：

```cpp
extern "C" TG_API bool build(
    std::filesystem::path root,      // 项目根目录
    std::filesystem::path output_path, // 输出目录
    nlohmann::json config             // 构建器配置参数(JSON "data"字段)
);
```

### 开发步骤

#### 1. 创建 Builder 源文件

创建一个新的 `.cpp` 文件，实现 `build` 函数：

```cpp
#include "tgapi.h"
#include <stdexcept>

extern "C" {

TG_API bool build(std::filesystem::path root, std::filesystem::path output_path, json config) {
    try {
        debugPrint("mybuilder", "Reading config...");
        
        // 获取配置参数
        std::string target = config.value("target", "default");
        
        // 执行自定义构建逻辑
        debugPrint("mybuilder", "Building target: " + target);
        
        // 创建输出目录
        std::filesystem::create_directories(output_path);
        
        // 实现你的构建逻辑...
        
        debugPrint("mybuilder", "Build completed successfully");
        return true;
        
    } catch (const std::exception& e) {
        debugPrint("mybuilder", "Exception: " + std::string(e.what()));
        return false;
    }
}

}
```

#### 2. 编译为 DLL

使用 g++ 编译生成 DLL 文件：

```bash
g++ -std=c++17 -shared -o builders/mybuilder.dll mybuilder.cpp builders/tgapi.cpp -lstdc++fs
```

或者在 Makefile 中添加新的构建目标：

```makefile
$(OUTPUT_DIR)/builders/mybuilder.dll: mybuilder.cpp $(TGAPI_SRC) | $(OUTPUT_DIR)/builders
	$(CXX) $(CXXFLAGS) $(INCLUDES) -shared -o $@ mybuilder.cpp $(TGAPI_SRC) $(LIBS)
```

#### 3. 在配置文件中使用

在 `tg_config.json` 中引用自定义 builder：

```json
{
    "project": "MyProject",
    "phase": "beta",
    "version": "1.0.0",
    "output": "bin",
    "build": [
        {
            "builder": "mybuilder",
            "data": {
                "target": "production",
                "custom_option": "value"
            }
        }
    ]
}
```

### API 参考

#### 调试输出

使用 `debugPrint` 函数输出调试信息：

```cpp
void debugPrint(std::string prefix, std::string message);
```

#### 文件查找

使用 `findFilesByRegex` 函数通过正则表达式查找文件：

```cpp
std::vector<std::filesystem::path> findFilesByRegex(const std::string& pattern);
```

#### 命令执行

使用 `runCommand` 函数执行系统命令：

```cpp
int runCommand(std::string command);
```

### 完整示例：自定义 Shell 脚本执行器

```cpp
#include "tgapi.h"
#include <stdexcept>

extern "C" {

TG_API bool build(std::filesystem::path root, std::filesystem::path output_path, json config) {
    try {
        if (!config.contains("script")) {
            debugPrint("shell", "Missing 'script' parameter");
            return false;
        }
        
        std::string script = config["script"];
        debugPrint("shell", "Executing script: " + script);
        
        int result = runCommand(script);
        if (result != 0) {
            debugPrint("shell", "Script failed with exit code: " + std::to_string(result));
            return false;
        }
        
        debugPrint("shell", "Script executed successfully");
        return true;
        
    } catch (const std::exception& e) {
        debugPrint("shell", "Exception: " + std::string(e.what()));
        return false;
    }
}

}
```

### Builder 部署

编译完成的 DLL 文件需要放置在以下目录之一：

- `bin/<phase>/<version>/builders/` - 当前版本的构建器目录

### 最佳实践

1. **错误处理**: 始终捕获并记录异常，返回明确的错误信息
2. **日志记录**: 使用 `debugPrint` 记录关键步骤，便于调试
3. **配置验证**: 在执行前验证所有必需的配置参数
4. **目录创建**: 确保输出目录存在，使用 `create_directories`
5. **编码处理**: 如果涉及文件读写，注意 UTF-8 编码处理

## 构建与运行

### 依赖

- GCC/G++ 编译器（推荐 8.0+）
- nlohmann/json 库（需安装）

### 编译项目

```bash
mingw32-make
```

### 清理构建

```bash
mingw32-make clean
```

### 运行

```bash
tg.exe
```

## 工作原理

1. 主程序读取 `tg_config.json` 配置文件
2. 解析配置并创建输出目录结构
3. 按顺序加载并执行每个构建器
4. 每个构建器通过 DLL 动态加载
5. 执行构建任务并输出结果

## 许可证

MIT License
