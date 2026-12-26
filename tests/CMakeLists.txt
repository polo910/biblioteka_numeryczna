add_executable(test_lib test_lib.cpp)
target_link_libraries(test_lib biblioteka_numeryczna)

add_test(NAME test_lib COMMAND test_lib)
