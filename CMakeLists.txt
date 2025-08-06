set(CMAKE_LEGACY_CYGWIN_WIN32 0)
cmake_minimum_required(VERSION 3.3)

project(ci
    VERSION 1.7.18
    LANGUAGES C CXX)

find_package(cifuzz NO_SYSTEM_ENVIRONMENT_PATH)
enable_fuzz_testing()

cmake_policy(SET CMP0054 NEW)  # set CMP0054 policy

include(GNUInstallDirs)

set(CI_VERSION_SO 1)
set(CI_UTILS_VERSION_SO 1)

set(custom_compiler_flags)

include(CheckCCompilerFlag)
option(ENABLE_CUSTOM_COMPILER_FLAGS "Enables custom compiler flags" ON)
if (ENABLE_CUSTOM_COMPILER_FLAGS)
    if (("${CMAKE_C_COMPILER_ID}" STREQUAL "Clang") OR ("${CMAKE_C_COMPILER_ID}" STREQUAL "GNU"))
        list(APPEND custom_compiler_flags
            -std=c89
            -pedantic
            -Wall
            -Wextra
            -Werror
            -Wstrict-prototypes
            -Wwrite-strings
            -Wshadow
            -Winit-self
            -Wcast-align
            -Wformat=2
            -Wmissing-prototypes
            -Wstrict-overflow=2
            -Wcast-qual
            -Wundef
            -Wswitch-default
            -Wconversion
            -Wc++-compat
            -fstack-protector-strong
            -Wcomma
            -Wdouble-promotion
            -Wparentheses
            -Wformat-overflow
            -Wunused-macros
            -Wmissing-variable-declarations
            -Wused-but-marked-unused
            -Wswitch-enum
        )
    elseif("${CMAKE_C_COMPILER_ID}" STREQUAL "MSVC")
        # Disable warning c4001 - nonstandard extension 'single line comment' was used
        # Define _CRT_SECURE_NO_WARNINGS to disable deprecation warnings for "insecure" C library functions
        list(APPEND custom_compiler_flags
            /GS
            /Za
            /sdl
            /W4
            /wd4001
            /D_CRT_SECURE_NO_WARNINGS
        )
    endif()
endif()

option(ENABLE_SANITIZERS "Enables AddressSanitizer and UndefinedBehaviorSanitizer." OFF)
if (ENABLE_SANITIZERS)
    list(APPEND custom_compiler_flags
        -fno-omit-frame-pointer
        -fsanitize=address
        -fsanitize=undefined
        -fsanitize=float-cast-overflow
        -fsanitize-address-use-after-scope
        -fsanitize=integer
        -fno-sanitize-recover
        )
endif()

option(ENABLE_SAFE_STACK "Enables the SafeStack instrumentation pass by the Code Pointer Integrity Project" OFF)
if (ENABLE_SAFE_STACK)
    if (ENABLE_SANITIZERS)
        message(FATAL_ERROR "ENABLE_SAFE_STACK cannot be used in combination with ENABLE_SANITIZERS")
    endif()
    list(APPEND custom_compiler_flags
        -fsanitize=safe-stack
        )
endif()

option(ENABLE_PUBLIC_SYMBOLS "Export library symbols." On)
if (ENABLE_PUBLIC_SYMBOLS)
    list(APPEND custom_compiler_flags -fvisibility=hidden)
    add_definitions(-DCI_EXPORT_SYMBOLS -DCI_API_VISIBILITY)
endif()
option(ENABLE_HIDDEN_SYMBOLS "Hide library symbols." Off)
if (ENABLE_HIDDEN_SYMBOLS)
    add_definitions(-DCI_HIDE_SYMBOLS -UCI_API_VISIBILITY)
endif()

# apply custom compiler flags
foreach(compiler_flag ${custom_compiler_flags})
    #remove problematic characters
    string(REGEX REPLACE "[^a-zA-Z0-9]" "" current_variable ${compiler_flag})

    CHECK_C_COMPILER_FLAG(${compiler_flag} "FLAG_SUPPORTED_${current_variable}")
    if (FLAG_SUPPORTED_${current_variable})
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${compiler_flag}")
    endif()
endforeach()

option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(ENABLE_TARGET_EXPORT "Enable exporting of CMake targets. Disable when it causes problems!" ON)

#ci
set(CI_LIB cci)

file(GLOB HEADERS ci.h)
set(SOURCES ci.c)

option(BUILD_SHARED_AND_STATIC_LIBS "Build both shared and static libraries" Off)
option(CI_OVERRIDE_BUILD_SHARED_LIBS "Override BUILD_SHARED_LIBS with CI_BUILD_SHARED_LIBS" OFF)
option(CI_BUILD_SHARED_LIBS "Overrides BUILD_SHARED_LIBS if CI_OVERRIDE_BUILD_SHARED_LIBS is enabled" ON)
option(ENABLE_CI_VERSION_SO "Enables ci so version" ON)

if ((CI_OVERRIDE_BUILD_SHARED_LIBS AND CI_BUILD_SHARED_LIBS) OR ((NOT CI_OVERRIDE_BUILD_SHARED_LIBS) AND BUILD_SHARED_LIBS))
    set(CI_LIBRARY_TYPE SHARED)
else()
    set(CI_LIBRARY_TYPE STATIC)
endif()


if (NOT BUILD_SHARED_AND_STATIC_LIBS)
    add_library("${CI_LIB}" "${CI_LIBRARY_TYPE}" "${HEADERS}" "${SOURCES}")
else()
    # See https://cmake.org/Wiki/CMake_FAQ#How_do_I_make_my_shared_and_static_libraries_have_the_same_root_name.2C_but_different_suffixes.3F
    add_library("${CI_LIB}" SHARED "${HEADERS}" "${SOURCES}")
    add_library("${CI_LIB}-static" STATIC "${HEADERS}" "${SOURCES}")
    set_target_properties("${CI_LIB}-static" PROPERTIES OUTPUT_NAME "${CI_LIB}")
    set_target_properties("${CI_LIB}-static" PROPERTIES PREFIX "lib")
endif()
if (NOT WIN32)
    target_link_libraries("${CI_LIB}" m)
endif()

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/library_config/libcci.pc.in"
    "${CMAKE_CURRENT_BINARY_DIR}/libcci.pc" @ONLY)

install(FILES ci.h DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}/cci")
install (FILES "${CMAKE_CURRENT_BINARY_DIR}/libcci.pc" DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/pkgconfig")
install(TARGETS "${CI_LIB}"
    EXPORT "${CI_LIB}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_FULL_BINDIR}"
    INCLUDES DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}"
)
if (BUILD_SHARED_AND_STATIC_LIBS)
    install(TARGETS "${CI_LIB}-static"
    EXPORT "${CI_LIB}" 
    ARCHIVE DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}"
    INCLUDES DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}"
)
endif()
if(ENABLE_TARGET_EXPORT)
    # export library information for CMake projects
    install(EXPORT "${CI_LIB}" DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/cmake/ci")
endif()

if(ENABLE_CI_VERSION_SO)
    set_target_properties("${CI_LIB}"
        PROPERTIES
            SOVERSION "${CI_VERSION_SO}"
            VERSION "${PROJECT_VERSION}")
endif()

#ci_Utils
option(ENABLE_CI_UTILS "Enable building the ci_Utils library." OFF)
if(ENABLE_CI_UTILS)
    set(CI_UTILS_LIB cci_utils)

    file(GLOB HEADERS_UTILS ci_Utils.h)
    set(SOURCES_UTILS ci_Utils.c)

    if (NOT BUILD_SHARED_AND_STATIC_LIBS)
        add_library("${CI_UTILS_LIB}" "${CI_LIBRARY_TYPE}" "${HEADERS_UTILS}" "${SOURCES_UTILS}")
        target_link_libraries("${CI_UTILS_LIB}" "${CI_LIB}")
    else()
        add_library("${CI_UTILS_LIB}" SHARED "${HEADERS_UTILS}" "${SOURCES_UTILS}")
        target_link_libraries("${CI_UTILS_LIB}" "${CI_LIB}")
        add_library("${CI_UTILS_LIB}-static" STATIC "${HEADERS_UTILS}" "${SOURCES_UTILS}")
        target_link_libraries("${CI_UTILS_LIB}-static" "${CI_LIB}-static")
        set_target_properties("${CI_UTILS_LIB}-static" PROPERTIES OUTPUT_NAME "${CI_UTILS_LIB}")
        set_target_properties("${CI_UTILS_LIB}-static" PROPERTIES PREFIX "lib")
    endif()

    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/library_config/libcci_utils.pc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/libcci_utils.pc" @ONLY)

    install(TARGETS "${CI_UTILS_LIB}"
        EXPORT "${CI_UTILS_LIB}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}"
        RUNTIME DESTINATION "${CMAKE_INSTALL_FULL_BINDIR}"
        INCLUDES DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}"
    )
    if (BUILD_SHARED_AND_STATIC_LIBS)
        install(TARGETS "${CI_UTILS_LIB}-static" 
        EXPORT "${CI_UTILS_LIB}" 
        ARCHIVE DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}"
        INCLUDES DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}"
        )
    endif()
    install(FILES ci_Utils.h DESTINATION "${CMAKE_INSTALL_FULL_INCLUDEDIR}/cci")
    install (FILES "${CMAKE_CURRENT_BINARY_DIR}/libcci_utils.pc" DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/pkgconfig")
    if(ENABLE_TARGET_EXPORT)
      # export library information for CMake projects
      install(EXPORT "${CI_UTILS_LIB}" DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/cmake/ci")
    endif()

    if(ENABLE_CI_VERSION_SO)
        set_target_properties("${CI_UTILS_LIB}"
            PROPERTIES
                SOVERSION "${CI_UTILS_VERSION_SO}"
                VERSION "${PROJECT_VERSION}")
    endif()
endif()

# create the other package config files
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/library_config/ciConfig.cmake.in"
    ${PROJECT_BINARY_DIR}/ciConfig.cmake @ONLY)
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/library_config/ciConfigVersion.cmake.in"
    ${PROJECT_BINARY_DIR}/ciConfigVersion.cmake @ONLY)

if(ENABLE_TARGET_EXPORT)
    # Install package config files
    install(FILES ${PROJECT_BINARY_DIR}/ciConfig.cmake
        ${PROJECT_BINARY_DIR}/ciConfigVersion.cmake
        DESTINATION "${CMAKE_INSTALL_FULL_LIBDIR}/cmake/ci")
endif()

option(ENABLE_CI_TEST "Enable building ci test" ON)
if(ENABLE_CI_TEST)
    enable_testing()

    set(TEST_CCI ci_test)
    add_executable("${TEST_CCI}" test.c)
    target_link_libraries("${TEST_CCI}" "${CI_LIB}")

    add_test(NAME ${TEST_CCI} COMMAND "${CMAKE_CURRENT_BINARY_DIR}/${TEST_CCI}")

    # Disable -fsanitize=float-divide-by-zero for ci_test
    if (FLAG_SUPPORTED_fsanitizefloatdividebyzero)
        if ("${CMAKE_VERSION}" VERSION_LESS "2.8.12")
            set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-sanitize=float-divide-by-zero")
        else()
            target_compile_options(${TEST_CCI} PRIVATE "-fno-sanitize=float-divide-by-zero")
        endif()
    endif()

    #"check" target that automatically builds everything and runs the tests
    add_custom_target(check
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        DEPENDS ${TEST_CCI})
endif()

#Create the uninstall target
option(ENABLE_CI_UNINSTALL "Enable creating uninstall target" ON)
if(ENABLE_CI_UNINSTALL)
  add_custom_target(uninstall "${CMAKE_COMMAND}" -P
    "${PROJECT_SOURCE_DIR}/library_config/uninstall.cmake")
endif()

# Enable the use of locales
option(ENABLE_LOCALES "Enable the use of locales" ON)
if(ENABLE_LOCALES)
	add_definitions(-DENABLE_LOCALES)
endif()

add_subdirectory(tests)
add_subdirectory(fuzzing)

add_fuzz_test(fuzz fuzz.cpp)
target_link_libraries(fuzz PRIVATE ${CI_LIB})

add_subdirectory(cifuzz-spark)
