cmake_minimum_required(VERSION 3.22)
project(APEX VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =========================================================================
#  1. COMPILER & WORKSPACE OUTPUT CONFIGURATION (FAST INCREMENTAL BUILDS)
# =========================================================================
add_compile_definitions(
    GLFW_INCLUDE_NONE
    SPDLOG_ACTIVE_LEVEL=0
    _CRT_SECURE_NO_WARNINGS
)

if(MSVC)
    add_compile_options(/MP /Zc:preprocessor /utf-8)
    add_link_options(/IGNORE:4099)
elseif(MINGW)
    # -pipe avoids temporary disk I/O; UTF-8 matches MSVC /utf-8
    add_compile_options(-pipe -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

# Output the final .exe directly into the root workspace
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
foreach(CONFIG_TYPE DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_TYPE} "${CMAKE_CURRENT_SOURCE_DIR}")
endforeach()

# =========================================================================
#  2. CENTRALIZED DEPENDENCY MAPPING (C:/Developer)
# =========================================================================
set(GRAPHICS_ROOT      "C:/Developer")
set(DEVELOPER_SRC_DIR  "${GRAPHICS_ROOT}/src")
set(DEVELOPER_INC_DIR  "${GRAPHICS_ROOT}/include")
set(DEVELOPER_LIB_DIR  "${GRAPHICS_ROOT}/lib")
set(DEVELOPER_BIN_DIR  "${GRAPHICS_ROOT}/bin")

# =========================================================================
#  3. AUTOMATIC SOURCE & SUBFOLDER HIERARCHY DISCOVERY
# =========================================================================
# Only compile translation units (.cpp/.c); headers are tracked automatically by PCH/Ninja
file(GLOB_RECURSE PROJECT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

file(GLOB_RECURSE VENDOR_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/*.c"
)

# Automatically collect every subfolder inside src/ and vendor/ as an include path
file(GLOB_RECURSE ALL_PROJECT_DIRS LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/*"
)
set(PROJECT_INCLUDE_DIRS
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor"
)
foreach(DIR ${ALL_PROJECT_DIRS})
    if(IS_DIRECTORY "${DIR}")
        list(APPEND PROJECT_INCLUDE_DIRS "${DIR}")
    endif()
endforeach()

# Centralized ImGui (Docking Branch) & GLAD sources
set(IMGUI_SOURCES
    "${DEVELOPER_SRC_DIR}/imgui/imgui.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/imgui_draw.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/imgui_tables.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/imgui_widgets.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/backends/imgui_impl_glfw.cpp"
    "${DEVELOPER_SRC_DIR}/imgui/backends/imgui_impl_opengl3.cpp"
)
set(GLAD_SOURCE "${DEVELOPER_SRC_DIR}/glad.c")

# Optional Windows resource file (only included if assets/res/app.rc exists)
set(APP_RESOURCE "")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets/res/app.rc")
    set(APP_RESOURCE "${CMAKE_CURRENT_SOURCE_DIR}/assets/res/app.rc")
endif()

# =========================================================================
#  4. THIRD-PARTY STATIC LIBRARY (COMPILED ONCE, CACHED ACROSS BUILDS)
# =========================================================================
add_library(APEX_ThirdParty STATIC
    ${IMGUI_SOURCES}
    ${GLAD_SOURCE}
)

target_include_directories(APEX_ThirdParty PUBLIC
    "${DEVELOPER_INC_DIR}"
    "${DEVELOPER_INC_DIR}/imgui"
    "${DEVELOPER_INC_DIR}/imgui/backends"
)

# =========================================================================
#  5. CONSTRUCT UNIFIED STANDALONE EXECUTABLE
# =========================================================================
add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
    ${VENDOR_SOURCES}
    ${APP_RESOURCE}
)

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${PROJECT_SOURCES} ${VENDOR_SOURCES})

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pch.h")
    if(VENDOR_SOURCES)
        set_source_files_properties(${VENDOR_SOURCES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    endif()
    target_precompile_headers(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/core/pch.h")
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_INCLUDE_DIRS}
)

target_link_directories(${PROJECT_NAME} PRIVATE
    "${DEVELOPER_LIB_DIR}"
)

# Smart Assimp detection
find_library(ASSIMP_LIB_RELEASE NAMES assimp assimp-vc143-mt assimp-vc142-mt PATHS "${DEVELOPER_LIB_DIR}" NO_DEFAULT_PATH)
find_library(ASSIMP_LIB_DEBUG   NAMES assimpd assimp-vc143-mtd assimp-vc142-mtd PATHS "${DEVELOPER_LIB_DIR}" NO_DEFAULT_PATH)

if(ASSIMP_LIB_RELEASE AND ASSIMP_LIB_DEBUG)
    set(ASSIMP_TARGET_LIB optimized "${ASSIMP_LIB_RELEASE}" debug "${ASSIMP_LIB_DEBUG}")
elseif(ASSIMP_LIB_RELEASE)
    set(ASSIMP_TARGET_LIB "${ASSIMP_LIB_RELEASE}")
else()
    set(ASSIMP_TARGET_LIB assimp)
endif()

set(WINDOWS_DRIVERS gdi32 user32 kernel32 shell32 winmm)
set(CORE_GRAPHICS   glfw3 opengl32 ${ASSIMP_TARGET_LIB})
set(AUDIO_ENGINE    OpenAL32)

target_link_libraries(${PROJECT_NAME} PRIVATE
    APEX_ThirdParty
    ${CORE_GRAPHICS}
    ${AUDIO_ENGINE}
    ${WINDOWS_DRIVERS}
)

# =========================================================================
#  6. AUTOMATIC DLL SYNC (ONLY IF NEEDED, ZERO ASSET COPYING)
# =========================================================================
file(GLOB RUNTIME_DLLS
    "${DEVELOPER_BIN_DIR}/*.dll"
    "${DEVELOPER_LIB_DIR}/*.dll"
)

if(RUNTIME_DLLS)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${RUNTIME_DLLS}
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMENT "Syncing required runtime DLLs to workspace root..."
    )
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
set_target_properties(${PROJECT_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

message(STATUS "========================================================")
message(STATUS " APEX_Editor Configured Successfully")
message(STATUS " Output Executable : ${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.exe")
message(STATUS " Working Directory : ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "========================================================")
