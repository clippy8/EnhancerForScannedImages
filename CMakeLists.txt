cmake_minimum_required(VERSION 3.20)
project(EnhancerForScannedImages VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)

option(USE_OPENMP   "Enable OpenMP parallelization" ON)
option(USE_STB      "Enable stb_image[_write] (optional PNG/JPEG)" OFF)
option(USE_OPENCV   "Enable OpenCV homography/perspective rectify" OFF)
option(ENABLE_NLM   "Build Non-Local Means denoiser" ON)
option(BUILD_TESTING "Build tests" ON)

# Version-Header erzeugen (build-dir)
configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/include/docenhancer/version.hpp.in
        ${CMAKE_CURRENT_BINARY_DIR}/generated/docenhancer/version.hpp
        @ONLY
)

add_subdirectory(src)

if (BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

# ---- Install (Headers + generated Header) ----
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/docenhancer
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/generated/docenhancer/version.hpp
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/docenhancer)

# Targets exportieren (optional, aber „sauber“)
install(TARGETS docenhancer docenhancer_cli
        EXPORT docenhancerTargets
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(EXPORT docenhancerTargets
        NAMESPACE docenhancer::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/docenhancer
)

# Benchmark executable
add_executable(bench_perf
        bench/bench.cpp
)
target_link_libraries(bench_perf PRIVATE docenhancer)
