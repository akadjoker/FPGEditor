project(imgui_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

find_path(RAYLIB_INCLUDE_DIR raylib.h PATHS /usr/local/include /usr/include)
find_library(RAYLIB_LIBRARY NAMES raylib PATHS /usr/local/lib /usr/lib)

if(NOT RAYLIB_INCLUDE_DIR OR NOT RAYLIB_LIBRARY)
    message(FATAL_ERROR "raylib not found. Install raylib or set RAYLIB_INCLUDE_DIR / RAYLIB_LIBRARY.")
endif()

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/rlImGui.cpp
    src/GifRecorder.cpp
    src/ImGuiFileDialog.cpp
    src/StbImpl.cpp
    src/FpgTypes.cpp
    src/FpgLoader.cpp
    src/FpgPreview.cpp
    src/RectPacker.cpp
    src/AtlasExporter.cpp
    src/Editor.cpp
    src/panels/SpriteListPanel.cpp
    src/panels/SpritePreviewPanel.cpp
    src/panels/SpritePropertiesPanel.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    src
    ${RAYLIB_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/vendor/imgui
    ${CMAKE_SOURCE_DIR}/vendor/stb
)

target_link_libraries(${PROJECT_NAME} PRIVATE imgui ${RAYLIB_LIBRARY})

# rlImGui.cpp's Font Awesome icon support needs a vendored
# FA6FreeSolidFontData.h this repo doesn't have - NO_FONT_AWESOME is
# rlImGui's own escape hatch, skips loading the icon glyph range and
# falls back to plain text/labels everywhere.
target_compile_definitions(${PROJECT_NAME} PRIVATE NO_FONT_AWESOME)

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE Winmm.lib)
elseif(UNIX)
    target_link_libraries(${PROJECT_NAME} PRIVATE m dl pthread)
    find_package(OpenGL REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE OpenGL::GL)
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_link_libraries(${PROJECT_NAME} PRIVATE X11)
    endif()
endif()
