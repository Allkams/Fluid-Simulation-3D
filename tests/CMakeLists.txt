ADD_EXECUTABLE(fluidsim_tests
    test_main.cpp
)

ADD_TEST(NAME fluidsim_tests COMMAND fluidsim_tests)

TARGET_LINK_LIBRARIES(fluidsim_tests PRIVATE doctest engine)