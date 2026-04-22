# we haven't decided if we want one folder to handle all testing or make one per game
file(GLOB DEMO_SOURCES 
    "colosseumOfFools.cpp"
)

foreach(TEST_FILE ${DEMO_SOURCES})
    get_filename_component(EXE_NAME ${TEST_FILE} NAME_WE)

    add_executable(${EXE_NAME} ${TEST_FILE})

    target_link_libraries(${EXE_NAME}
        PRIVATE GameFramework
    )

endforeach()