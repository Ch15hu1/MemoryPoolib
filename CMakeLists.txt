cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_NAME MemoryPoolib)
project(${PROJECT_NAME} LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

add_library(${PROJECT_NAME} SHARED src/MemoryPoolib.cpp include/MemoryPoolib.h)

target_include_directories(${PROJECT_NAME}
                           PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(${PROJECT_NAME} PRIVATE MEMORYPOOLIB_EXPORTS)

install(
  TARGETS ${PROJECT_NAME}
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib)
install(FILES include/MemoryPoolib.h DESTINATION include)

# Test executables
add_executable(Particle test/Particle.cpp)
target_link_libraries(Particle PRIVATE ${PROJECT_NAME})

add_executable(Particle_no_pool test/Particle_no_pool.cpp)
target_link_libraries(Particle_no_pool PRIVATE ${PROJECT_NAME})
