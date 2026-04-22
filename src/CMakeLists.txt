# We'll change this later to "games/*/*.cpp" when all games are implemented
file(GLOB_RECURSE GAME_SOURCES 
    "games/ttt_infinity/*.cpp"
    "games/ttt_word/*.cpp"
    "games/ttt_misere/*.cpp"
    "games/sus/*.cpp"
    "games/ttt_num/*.cpp"
    "games/ttt_pyramid/*.cpp"
    "games/ttt_diamond/*.cpp"
    "games/ttt_5x5/*.cpp"
    "games/connect4/*.cpp"
    "games/ttt_4x4/*.cpp"
    "games/ttt_memory/*.cpp"
    "games/ttt_obstacles/*.cpp"
    "games/ttt_ultimate/*.cpp"
)

file(GLOB_RECURSE AI_SOURCES "ai/*.cpp")

add_library(GameFramework
    ${GAME_SOURCES}
    ${AI_SOURCES}
)

target_include_directories(GameFramework
    PUBLIC ${CMAKE_SOURCE_DIR}/include
)

add_executable(GameArena
    main.cpp
    GameHub.cpp
)

target_link_libraries(GameArena
    PRIVATE GameFramework
)

# We'll add this later when we're done with all the games
# add_test(NAME GameArenaTest COMMAND GameArena)