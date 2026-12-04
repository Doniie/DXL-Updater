cmake_minimum_required(VERSION 3.24)
project(DXL_Updater VERSION 1.0.0 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "DXL-Updater currently supports Windows only.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(CURL CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(DXL-Updater
    Updater/main.cpp
    Updater/security.cpp
    Updater/updater.cpp
)

target_include_directories(DXL-Updater PRIVATE Updater)
target_link_libraries(DXL-Updater PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
    bcrypt
    wintrust
    crypt32
)
target_compile_definitions(DXL-Updater PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
if(MSVC)
    target_compile_options(DXL-Updater PRIVATE /W4 /permissive- /EHsc)
endif()
