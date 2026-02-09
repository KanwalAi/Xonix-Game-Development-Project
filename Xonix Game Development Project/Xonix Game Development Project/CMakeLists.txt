project(Xonix)

find_package(SFML REQUIRED network audio graphics window system)

file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/images" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/")

add_executable(xonix main.cpp one_player_mode.cpp two_player_mode.cpp Globals.cpp one_player_continues_mode.cpp two_player_continues_mode.cpp)

target_link_libraries(xonix PRIVATE sfml-system sfml-window sfml-graphics sfml-network sfml-audio)
