# d2realm: the chat/login service, the realm service and the game server in one process, on the
# server library. Included by the server build (cmake/linux-server.cmake).
#
#   ninja -C build-server d2realm
add_executable(d2realm EXCLUDE_FROM_ALL
    "${CMAKE_CURRENT_LIST_DIR}/Main.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Net.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Account.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Admin.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AdminChannels.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AdminPlayers.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AdminRules.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AdminSeason.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Bin.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Bncs.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Chat.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Mcp.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Restore.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Srp.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Store.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Games.cpp")
set_target_properties(d2realm PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON ENABLE_EXPORTS ON)
target_compile_options(d2realm PRIVATE -g -Wall -Wextra)
target_include_directories(d2realm PRIVATE "${CMAKE_SOURCE_DIR}")
target_link_libraries(d2realm PRIVATE opend2_server_a)

# Its limits and seats, with the server library stood in for by the test.
add_executable(d2realm_test EXCLUDE_FROM_ALL
    "${CMAKE_CURRENT_LIST_DIR}/test/unit.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Games.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/Store.cpp"
    "${CMAKE_SOURCE_DIR}/Source/D2Game/Player/StashFile.cpp")
set_target_properties(d2realm_test PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_compile_options(d2realm_test PRIVATE -g -Wall -Wextra)
target_include_directories(d2realm_test PRIVATE "${CMAKE_CURRENT_LIST_DIR}" "${CMAKE_CURRENT_LIST_DIR}/../include"
    "${CMAKE_SOURCE_DIR}")
