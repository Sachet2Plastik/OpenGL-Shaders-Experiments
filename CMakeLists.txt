# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.8)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -fno-omit-frame-pointer")


# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()


set(PROJECT_NAME lab)

find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(gl3w CONFIG REQUIRED)


file(GLOB_RECURSE SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/source/*.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/source/models/*.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/source/models/*.h"
)
include_directories( "${CMAKE_CURRENT_SOURCE_DIR}/source")

# Add source to this project's executable.
add_executable(${PROJECT_NAME} ${SOURCES}
        source/stbimageimpl.cpp
        source/cow.cpp
        source/bunny.cpp
        source/checkedFloor.cpp
        source/checkedFloor.h
        source/HalfEdgeMesh.h
        source/SpotLight.cpp
        source/SpotLight.h
        source/models/viking_room.cpp
        source/models/Ogre.cpp
        source/models/Wall.cpp
        source/models/Wall.h
        source/SkyBox.cpp
        source/SkyBox.h)

target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm glfw unofficial::gl3w::gl3w)






