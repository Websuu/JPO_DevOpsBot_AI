cmake_minimum_required(VERSION 3.16)
project(DevOpsBotAI VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 for the GUI
find_package(Qt6 COMPONENTS Widgets REQUIRED)

# Find CURL for REST API Communication
find_package(CURL REQUIRED)

# Add nlohmann/json (Using FetchContent to pull from Github automatically if not installed)
include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz)
FetchContent_MakeAvailable(json)

# Source files
set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/OllamaClient.cpp
    src/CommandExecutor.cpp
    src/Logger.cpp
)

# Header files
set(HEADERS
    src/MainWindow.h
    src/OllamaClient.h
    src/CommandExecutor.h
    src/Logger.h
)

# Add executable
qt_add_executable(DevOpsBotAI MANUALLY_ADDED_DEPENDENCIES ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(DevOpsBotAI PRIVATE
    Qt6::Widgets
    CURL::libcurl
    nlohmann_json::nlohmann_json
)

# Optional: GTest setup for Unit Tests (uncomment to enable when GTest is present)
# enable_testing()
# add_subdirectory(tests)
