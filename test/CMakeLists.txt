add_executable(roboflex_core_tests
    test_main.cpp
    test_node.cpp
    test_universal_data_player.cpp
)

target_link_libraries(roboflex_core_tests PRIVATE
    roboflex_core
    flatbuffers_util
    xtensor
    xsimd
    xtl
    eigen
)

target_include_directories(roboflex_core_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
