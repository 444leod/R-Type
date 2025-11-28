cmake_minimum_required(VERSION 3.24)

project(rtype VERSION 0.0.3)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SFML 3.0.2 COMPONENTS Graphics Window System Audio REQUIRED CONFIG)
find_package(asio REQUIRED)

# add_subdirectory(client)
# add_subdirectory(server)
add_subdirectory(orchera)

# Provide compatibility aliases if conan generated sfml::sfml target instead of standard SFML:: components
if(TARGET sfml::sfml)
	if(NOT TARGET SFML::Graphics)
		add_library(SFML::Graphics ALIAS sfml::sfml)
	endif()
	if(NOT TARGET SFML::Window)
		add_library(SFML::Window ALIAS sfml::sfml)
	endif()
	if(NOT TARGET SFML::System)
		add_library(SFML::System ALIAS sfml::sfml)
	endif()
	if(NOT TARGET SFML::Audio)
		add_library(SFML::Audio ALIAS sfml::sfml)
	endif()
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-g3 -O0 -fno-omit-frame-pointer -fstandalone-debug)
endif()