cmake_minimum_required(VERSION 3.15)
project(firing-order VERSION 1.5.0 LANGUAGES CXX)

# The simulation needs optimisation to keep up with live audio.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Let the Windows program run without the Visual C++ runtime installed.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_executable(firing-order firing-order.cpp)
target_compile_features(firing-order PRIVATE cxx_std_17)
set_target_properties(firing-order PROPERTIES CXX_EXTENSIONS OFF)

# Every file in engines/ is one engine, and its name is the id. Each build looks for new and deleted ones.
file(GLOB engines CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} engines/*.inc)
foreach(file IN LISTS engines)
  get_filename_component(id ${file} NAME_WLE)
  string(APPEND engine_list "id = \"${id}\";\n#include \"${file}\"\n")
endforeach()
file(GENERATE OUTPUT engines.inc CONTENT "${engine_list}")
# The build folder first, in case an old engines.inc is left in the source folder.
target_include_directories(firing-order PRIVATE ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
  target_compile_options(firing-order PRIVATE /utf-8 /EHsc /W3)
  target_compile_definitions(firing-order PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
  target_compile_options(firing-order PRIVATE -Wall -Wextra)
endif()

if(WIN32)
  target_link_libraries(firing-order PRIVATE winmm user32)
  if(MINGW)
    target_link_options(firing-order PRIVATE -static)
  endif()
elseif(APPLE)
  target_link_libraries(firing-order PRIVATE "-framework AudioToolbox")
else()
  find_package(Threads REQUIRED)
  target_link_libraries(firing-order PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
endif()

enable_testing()
add_test(NAME all_engines COMMAND firing-order --test)
