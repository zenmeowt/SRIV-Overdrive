cmake_minimum_required(VERSION 3.21)
project(SRIVOverdrive VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "SRIV Overdrive currently requires Windows")
endif()

add_executable(SRIV-Overdrive WIN32 src/main.cpp)
target_compile_features(SRIV-Overdrive PRIVATE cxx_std_20)
target_compile_definitions(SRIV-Overdrive PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(SRIV-Overdrive PRIVATE comctl32)
if(MSVC)
  target_compile_options(SRIV-Overdrive PRIVATE /W4 /permissive- /EHsc)
endif()

enable_testing()
add_executable(overdrive-tests tests/smoke.cpp)
target_compile_features(overdrive-tests PRIVATE cxx_std_20)
add_test(NAME smoke COMMAND overdrive-tests)
