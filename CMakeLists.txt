cmake_minimum_required(VERSION 3.16)
project(redteam-si
    VERSION 1.0.0
    DESCRIPTION "RED TEAM PLATFORM - C Implementation"
    HOMEPAGE_URL "https://github.com/yourorg/redteam-si"
    LANGUAGES C
)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Optimization flags
set(CMAKE_C_FLAGS_RELEASE "-O2")
set(CMAKE_C_FLAGS_DEBUG "-g -O0")

# Platform specific
if(WIN32)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    add_compile_definitions(_WIN32_WINNT=0x0600)
    add_compile_definitions(_WINSOCK_DEPRECATED_NO_WARNINGS)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    find_package(CURL REQUIRED)
    find_package(OpenSSL REQUIRED)
    set(PLATFORM_LIBS ws2_32 winmm)
elseif(APPLE)
    find_library(CORE_FOUNDATION CoreFoundation REQUIRED)
    set(PLATFORM_LIBS "${CORE_FOUNDATION}")
    set(PLATFORM_FLAGS -framework CoreFoundation)
else()
    set(PLATFORM_LIBS pthread)
    set(PLATFORM_FLAGS)
endif()

# Find dependencies
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBYAML yaml-0.1)
pkg_check_modules(JSON-C json-c)
pkg_check_modules(LIBCURL libcurl)
find_package(OpenSSL REQUIRED)

if(NOT LIBYAML_FOUND)
    message(FATAL_ERROR "Install libyaml-dev (Debian) or libyaml-devel (RHEL)")
endif()

if(NOT JSON-C_FOUND)
    message(FATAL_ERROR "Install libjson-c-dev (Debian) or json-c-devel (RHEL)")
endif()

if(NOT LIBCURL_FOUND)
    message(NOTICE "libcurl not found - some network functions may be limited")
    set(LIBCURL_CFLAGS --)
    set(LIBCURL_LIBRARIES --)
endif()

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/cli
    ${CMAKE_SOURCE_DIR}/src/platform
    ${LIBYAML_INCLUDE_DIRS}
    ${JSON-C_INCLUDE_DIRS}
    ${LIBCURL_INCLUDE_DIRS}
)

# Source files - recursively collect all .c and .h files
file(GLOB REDTEAM_SOURCES
    ${CMAKE_SOURCE_DIR}/src/core/*.c
    ${CMAKE_SOURCE_DIR}/src/cli/*.c
    ${CMAKE_SOURCE_DIR}/src/platform/*.c
    ${CMAKE_SOURCE_DIR}/src/recon/*.c
    ${CMAKE_SOURCE_DIR}/src/offensive/*.c
    ${CMAKE_SOURCE_DIR}/src/vuln_mgmt/*.c
    ${CMAKE_SOURCE_DIR}/src/ai_agents/*.c
    ${CMAKE_SOURCE_DIR}/src/infra/*.c
    ${CMAKE_SOURCE_DIR}/src/intel/*.c
    ${CMAKE_SOURCE_DIR}/src/post_exploit/*.c
    ${CMAKE_SOURCE_DIR}/src/agent_tools/*.c
)

# Create main executable
add_executable(redteam
    ${REDTEAM_SOURCES}
)

target_include_directories(redteam PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(redteam
    ${LIBYAML_LIBRARIES}
    ${JSON-C_LIBRARIES}
    ${LIBCURL_LIBRARIES}
    ${PLATFORM_LIBS}
    OpenSSL::Crypto
    OpenSSL::SSL
)

# Compiler flags
target_compile_options(redteam PRIVATE
    -Wall -Wextra -Wpedantic
)

# Install targets
install(TARGETS redteam
    RUNTIME DESTINATION bin
)

# Install example config
install(FILES resources/conf/config.yaml.example
    DESTINATION etc/redteam
    RENAME config.yaml
)

# Test executable
option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_executable(redteam-test
        tests/test_utils.c
        src/core/utils.c
        src/core/config.c
        src/core/logger.c
        src/cli/parser.c
        src/cli/commands.c
        src/recon/openosint.c
        src/offensive/attacks.c
        src/platform/platform.c
    )
    target_link_libraries(redteam-test
        ${LIBYAML_LIBRARIES}
        ${JSON-C_LIBRARIES}
        ${LIBCURL_LIBRARIES}
        ${PLATFORM_LIBS}
        OpenSSL::Crypto
    )
    target_compile_options(redteam-test PRIVATE -Wno-unused-parameter)
    add_test(NAME redteam-test COMMAND redteam-test)
endif()

# Package configuration
include(CPack)
set(CPACK_PACKAGE_NAME "redteam-si")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_VENDOR "Red Team")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "RED TEAM PLATFORM - C Implementation")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libyaml-dev, libjson-c-dev, libcurl4-openssl-dev")
set(CPACK_RPM_PACKAGE_REQUIRES "yaml-devel, json-c-devel, curl-devel")

# Print configuration summary
message(STATUS "Red Team Platform (C) Configuration Summary:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "  CMake version: ${CMAKE_VERSION}")
message(STATUS "  Target: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Found libraries:")
message(STATUS "    libyaml: ${LIBYAML_FOUND}")
message(STATUS "    json-c: ${JSON-C_FOUND}")
message(STATUS "    libcurl: ${LIBCURL_FOUND}")
message(STATUS "    OpenSSL: ${OpenSSL_FOUND}")
