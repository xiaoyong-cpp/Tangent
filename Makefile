# Tangent Build System
# Target: Windows with MinGW GCC

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LIBS = -lstdc++fs

# Directories
SRC_DIR = .
BUILDERS_DIR = builders
OUTPUT_DIR = bin/beta/0.0.2

# Source files
MAIN_SRC = main.cpp
TGAPI_SRC = $(BUILDERS_DIR)/tgapi.cpp

# Builder sources
BUILDERS_SRC = $(BUILDERS_DIR)/gcc-g++.cpp $(BUILDERS_DIR)/copy.cpp $(BUILDERS_DIR)/msvc.cpp

# Include directories
INCLUDES = -I$(BUILDERS_DIR)

# Targets
TARGET = $(OUTPUT_DIR)/tg.exe
BUILDERS_TARGETS = $(OUTPUT_DIR)/builders/gcc-g++.dll \
                   $(OUTPUT_DIR)/builders/copy.dll \
                   $(OUTPUT_DIR)/builders/msvc.dll

# Default target
all: $(TARGET) $(BUILDERS_TARGETS)

# Create output directories (PowerShell compatible)
$(OUTPUT_DIR):
	powershell -Command "New-Item -ItemType Directory -Force -Path '$@'"

$(OUTPUT_DIR)/builders:
	powershell -Command "New-Item -ItemType Directory -Force -Path '$@'"

# Build main executable
$(TARGET): $(MAIN_SRC) $(TGAPI_SRC) | $(OUTPUT_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $(MAIN_SRC) $(TGAPI_SRC) $(LIBS)

# Build gcc-g++ builder DLL
$(OUTPUT_DIR)/builders/gcc-g++.dll: $(BUILDERS_DIR)/gcc-g++.cpp $(TGAPI_SRC) | $(OUTPUT_DIR)/builders
	$(CXX) $(CXXFLAGS) $(INCLUDES) -shared -o $@ $(BUILDERS_DIR)/gcc-g++.cpp $(TGAPI_SRC) $(LIBS)

# Build copy builder DLL
$(OUTPUT_DIR)/builders/copy.dll: $(BUILDERS_DIR)/copy.cpp $(TGAPI_SRC) | $(OUTPUT_DIR)/builders
	$(CXX) $(CXXFLAGS) $(INCLUDES) -shared -o $@ $(BUILDERS_DIR)/copy.cpp $(TGAPI_SRC) $(LIBS)

# Build msvc builder DLL
$(OUTPUT_DIR)/builders/msvc.dll: $(BUILDERS_DIR)/msvc.cpp $(TGAPI_SRC) | $(OUTPUT_DIR)/builders
	$(CXX) $(CXXFLAGS) $(INCLUDES) -shared -o $@ $(BUILDERS_DIR)/msvc.cpp $(TGAPI_SRC) $(LIBS)

# Clean build files (PowerShell compatible)
clean:
	powershell -Command "Remove-Item -Recurse -Force -Path '$(OUTPUT_DIR)' -ErrorAction SilentlyContinue"

# Phony targets
.PHONY: all clean
