cmake_minimum_required(VERSION 3.28)
project(CPPLEARN)

set(FINAL_EXEC prog)
set(SRC_FILES prog.cpp)
set(CPP_DEPS src/slmcp.cpp src/udp.cpp src/xtestmouse.cpp)

add_executable(${FINAL_EXEC} ${SRC_FILES} ${CPP_DEPS})
target_include_directories(${FINAL_EXEC} PUBLIC src/)
target_link_libraries(${FINAL_EXEC} X11 Xtst)