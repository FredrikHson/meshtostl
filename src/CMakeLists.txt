cmake_minimum_required(VERSION 3.18)

project(meshtostl)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")

find_package(PkgConfig REQUIRED)
pkg_search_module(ASSIMP REQUIRED assimp)

set(COMMON_SRC
    "main.c"
    "vector.c"
    )

include_directories(
    .
    ${ASSIMP_INCLUDE_DIRS}
    )



set(CMAKE_CXX_STANDARD 11)
set(CMAKE_C_STANDARD 11)


set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
set(CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
add_executable(${CMAKE_PROJECT_NAME} ${COMMON_SRC} ${SHADER_DEPEND})
find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
set(CLANG_TIDY_COMMAND "${CLANG_TIDY_EXE}" "-checks=-*,performance-*,-performance-no-int-to-ptr,portability-*,bugprone-*,llvm-include-order,-bugprone-easily-swappable-parameters")
set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES C_CLANG_TIDY "${CLANG_TIDY_COMMAND}")
target_link_libraries(${CMAKE_PROJECT_NAME}
    ${ASSIMP_LIBRARIES}
    m
    )

target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC "GL_GLEXT_PROTOTYPES")
target_compile_options(${CMAKE_PROJECT_NAME} PUBLIC "-Werror")
target_compile_options(${CMAKE_PROJECT_NAME} PUBLIC "-Wall")
target_compile_options(${CMAKE_PROJECT_NAME} PUBLIC "-Wpedantic")
install(TARGETS ${CMAKE_PROJECT_NAME} RUNTIME DESTINATION bin)

