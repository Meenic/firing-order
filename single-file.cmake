# Writes build/firing-order.cpp, the whole program in one file:  cmake -P single-file.cmake
cmake_minimum_required(VERSION 3.15)
set(root ${CMAKE_CURRENT_LIST_DIR})

file(GLOB files ${root}/engines/*.inc)
foreach(file IN LISTS files)
  get_filename_component(id ${file} NAME_WLE)
  file(READ ${file} text)
  string(REGEX REPLACE "^[^\t-~]+" "" text "${text}")    # a byte order mark would end up mid-file
  string(APPEND engines "    id = \"${id}\";\n${text}\n")
endforeach()

# Put the engines where firing-order.cpp includes them.
file(READ ${root}/firing-order.cpp code)
string(FIND "${code}" "    #if !__has_include(<engines.inc>)\n" from)
string(FIND "${code}" "    auto place = " to)
if(from EQUAL -1 OR to LESS from)
  message(FATAL_ERROR "single-file.cmake cannot find where firing-order.cpp includes engines.inc")
endif()
string(SUBSTRING "${code}" 0 ${from} before)
string(SUBSTRING "${code}" ${to} -1 after)
file(WRITE ${root}/build/firing-order.cpp "${before}${engines}${after}")
message("Wrote build/firing-order.cpp")
