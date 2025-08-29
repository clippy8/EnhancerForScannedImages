include(FetchContent)
FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.0
)
FetchContent_MakeAvailable(Catch2)

add_executable(tests
        test_io.cpp
        test_denoise.cpp
        test_background.cpp
        test_contrast.cpp
        test_binarization.cpp
)
target_link_libraries(tests PRIVATE docenhancer Catch2::Catch2WithMain)
add_test(NAME DocEnhancerTests COMMAND tests)
