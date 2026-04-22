# We'll change this later to "*/.cpp" when all games are implemented
file(GLOB DEMO_SOURCES 
    "ttt_infinity_demo.cpp"
    "ttt_word_demo.cpp"
    "ttt_misere_demo.cpp"
    "sus_demo.cpp"
    "ttt_num_demo.cpp"
    "ttt_pyramid_demo.cpp"
    "ttt_diamond_demo.cpp"
    "ttt_5x5_demo.cpp"
    "connect4_demo.cpp"
    "ttt_4x4_demo.cpp"
    "ttt_memory_demo.cpp"
    "ttt_obstacles_demo.cpp"
    "ttt_ultimate_demo.cpp"
)

foreach(DEMO_FILE ${DEMO_SOURCES})
    get_filename_component(EXE_NAME ${DEMO_FILE} NAME_WE)

    add_executable(${EXE_NAME} ${DEMO_FILE})

    target_link_libraries(${EXE_NAME}
        PRIVATE GameFramework
    )

    # We'll add this later when we're done with all the games
    # add_test(NAME ${EXE_NAME}_Test COMMAND ${EXE_NAME})
endforeach()