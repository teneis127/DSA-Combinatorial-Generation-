cmake_minimum_required(VERSION 3.16)
project(combgen CXX)

# Dung C++20 (can cho <bit>: countr_zero, popcount)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Mac dinh build kieu Release neu khong chon kieu nao
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Kieu build" FORCE)
endif()

if(MSVC)
  set(WARN_FLAGS /W4)
else()
  set(WARN_FLAGS -Wall -Wextra)
  set(CMAKE_CXX_FLAGS_RELEASE "-O2")  # giong lenh g++ -O2 dung tu truoc den gio
endif()

# Cac file .hpp nam trong thu muc include: moi chuong trinh deu dung chung
add_library(combgen_headers INTERFACE)
target_include_directories(combgen_headers INTERFACE ${CMAKE_SOURCE_DIR}/include)

# Ham nho: tao mot chuong trinh tu mot file nguon
#   them_chuong_trinh(<ten> <file nguon> [DEM_PHEP_TOAN])
# Co DEM_PHEP_TOAN thi bien dich voi -DCOMBGEN_STATS (bat bo dem phep toan)
function(them_chuong_trinh ten nguon)
  add_executable(${ten} ${nguon})
  target_link_libraries(${ten} PRIVATE combgen_headers)
  target_compile_options(${ten} PRIVATE ${WARN_FLAGS})
  if("DEM_PHEP_TOAN" IN_LIST ARGN)
    target_compile_definitions(${ten} PRIVATE COMBGEN_STATS)
  endif()
endfunction()

# 1) Chuong trinh dong lenh (CLI), co bo dem phep toan de lenh "cost" chay duoc
them_chuong_trinh(combgen src/main.cpp DEM_PHEP_TOAN)

# 2) Kiem thu
them_chuong_trinh(test_all tests/test_all.cpp)
them_chuong_trinh(test_extra tests/test_extra.cpp)

# 3) Benchmark: bench.cpp dung chung, hai kieu bien dich
them_chuong_trinh(bench_ops bench/bench.cpp DEM_PHEP_TOAN)   # dem so phep toan
them_chuong_trinh(bench_time bench/bench.cpp)                # do thoi gian (khong dem)
them_chuong_trinh(theory_check bench/theory_check.cpp)       # tu bat bo dem trong file
them_chuong_trinh(compare_perm bench/compare_perm.cpp)       # so sanh Algorithm L voi plain changes

# 4) Nghien cuu va ung dung
them_chuong_trinh(plain_changes research/plain_changes.cpp)
them_chuong_trinh(knapsack_gray app/knapsack_gray.cpp)

# Chay "ctest" de chay cac kiem thu tu dong
enable_testing()
add_test(NAME test_all COMMAND test_all)
add_test(NAME test_extra COMMAND test_extra)
add_test(NAME verify_cli COMMAND combgen verify)
add_test(NAME theory_check COMMAND theory_check ${CMAKE_BINARY_DIR}/ctest_results)
add_test(NAME plain_changes COMMAND plain_changes)