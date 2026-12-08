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
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/linux
    ${CMAKE_SOURCE_DIR}/src/win
    ${CMAKE_SOURCE_DIR}/src/macos
    ${LIBYAML_INCLUDE_DIRS}
    ${JSON-C_INCLUDE_DIRS}
    ${LIBCURL_INCLUDE_DIRS}
)

# Source files (core library)
set(REDTEAM_SOURCES
    src/utils.c
    src/network.c
    src/config.c
    src/cli.c
    src/main.c
    ${CMAKE_SOURCE_DIR}/src/linux/linux_api.c
    ${CMAKE_SOURCE_DIR}/src/win/win_api.c
    ${CMAKE_SOURCE_DIR}/src/macos/macos_api.c
)

# Platform-specific source files conditionally
if(WIN32)
    # Windows-specific sources
elseif(APPLE)
    # macOS-specific sources
else()
    # Linux sources - they are already included
endif()

# Create main executable
add_executable(redteam ${REDTEAM_SOURCES})

target_include_directories(redteam PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(redteam
    ${LIBYAML_LIBRARIES}
    ${JSON-C_LIBRARIES}
    ${LIBCURL_LIBRARIES}
    ${PLATFORM_LIBS}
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
        tests/test_config.c
        tests/test_cli.c
        src/utils.c
        src/config.c
        src/cli.c
    )
    target_link_libraries(redteam-test
        ${LIBYAML_LIBRARIES}
        ${JSON-C_LIBRARIES}
        ${PLATFORM_LIBS}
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
