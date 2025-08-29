# Bibliothek
set(DOCENHANCER_SOURCES
        io/image.cpp
        io/ppm.cpp
        step1_denoise/gaussian.cpp
        step2_deskew/skew.cpp
        step3_background/background.cpp
        step4_contrast/unsharp.cpp
        step4_contrast/clahe.cpp
        step5_binarization/otsu.cpp
        step5_binarization/sauvola.cpp
        step5_binarization/nick.cpp
        step5_binarization/threshold_utils.cpp
        cli.cpp
)
if (ENABLE_NLM)
    list(APPEND DOCENHANCER_SOURCES step1_denoise/nlm.cpp)
endif()

add_library(docenhancer ${DOCENHANCER_SOURCES})
add_library(docenhancer::docenhancer ALIAS docenhancer)

# Öffentliche Includes: Source-Tree + generated Header (build-tree)
target_include_directories(docenhancer
        PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/generated>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(docenhancer PUBLIC cxx_std_17)

# Warnings: target-spezifisch (empfohlen), nicht global
if (MSVC)
    target_compile_options(docenhancer PRIVATE /W4 /permissive-)
else()
    target_compile_options(docenhancer PRIVATE -Wall -Wextra -Wpedantic)
endif()

# OpenMP (portabel einbinden)
if (USE_OPENMP)
    find_package(OpenMP)
    if (OpenMP_CXX_FOUND)
        target_link_libraries(docenhancer PUBLIC OpenMP::OpenMP_CXX)
        target_compile_definitions(docenhancer PUBLIC DOCENHANCER_USE_OPENMP=1)
    endif()
endif()

# stb (optional)
if (USE_STB)
    add_library(stb INTERFACE)
    target_include_directories(stb SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/../external/stb)
    target_link_libraries(docenhancer PUBLIC stb)
    target_compile_definitions(docenhancer PUBLIC DOCENHANCER_USE_STB=1)
endif()

# OpenCV (optional)
if (USE_OPENCV)
    find_package(OpenCV REQUIRED core imgproc)
    target_link_libraries(docenhancer PUBLIC ${OpenCV_LIBS})
    target_compile_definitions(docenhancer PUBLIC DOCENHANCER_USE_OPENCV=1)
endif()

# CLI-Executable
add_executable(docenhancer_cli main.cpp)
target_link_libraries(docenhancer_cli PRIVATE docenhancer)

option(DOCENHANCER_FAST_GAUSS "Use 3x Box-Blur approximation for large sigma" ON)

if(DOCENHANCER_FAST_GAUSS)
    add_compile_definitions(DOCENHANCER_FAST_GAUSS)
endif()

