cmake_minimum_required(VERSION 3.20)
project(DraftingOfRunterra CXX)

# Set standard C++20 for compilation
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Source Files ─────────────────────────────────────────────────────────────
# Automatically finds main.cpp, AppEngine.cpp, Card.cpp, etc., inside src/
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

# Define our console executable
add_executable(${PROJECT_NAME} ${SOURCES})

# ── Include Directories ───────────────────────────────────────────────────────
# Points to local project folders for headers and header-only thirdparty libs
target_include_directories(${PROJECT_NAME} PRIVATE
    include
    thirdparty
)

# ── Copy Assets Post-Build ───────────────────────────────────────────────────
# Copies the 'data' folder to the execution directory so DatabaseManager can read it
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/data"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/data"
    COMMENT "Copying card dataset assets to build destination folder..."
)