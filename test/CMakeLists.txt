if (DEFINED GTEST_PATH)
    link_directories(${GTEST_PATH}/lib)
endif (DEFINED GTEST_PATH)

set(GLIB_LIBRARIES "glib-2.0" CACHE STRING "GLib libraries")

# Compiling plugin sources again is not optimal but it's the easy way
add_executable(tests EXCLUDE_FROM_ALL
    test-main.cpp
    login-test.cpp
    private-chat-test.cpp
    group-chat-test.cpp
    supergroup-test.cpp
    file-transfer-test.cpp
    secret-chat-test.cpp
    message-split-test.cpp
    message-order-test.cpp
    message-history-test.cpp
    test-transceiver.cpp
    libpurple-mock.cpp
    printout.cpp
    purple-events.cpp
    fixture.cpp

    ../tdlib-purple.cpp
    ../td-client.cpp
    ../transceiver.cpp
    ../account-data.cpp
    ../group-membership.cpp
    ../purple-info.cpp
    ${CMAKE_BINARY_DIR}/config.cpp
    ../client-utils.cpp
    ../receiving.cpp
    ../history-gap.cpp
    ../format.cpp
    ../sticker.cpp
    ../file-transfer.cpp
    ../call.cpp
    ../identifiers.cpp
    ../secret-chat.cpp
    ../message-token.cpp
    ../message-token-signal.cpp
)

set_property(TARGET tests PROPERTY CXX_STANDARD 14)
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(tests PRIVATE gtest fmt::fmt Td::TdStatic ${GLIB_LIBRARIES})

if (DEFINED GTEST_PATH)
    target_include_directories(tests PRIVATE ${GTEST_PATH}/include)
    link_directories(${GTEST_PATH}/lib)
endif (DEFINED GTEST_PATH)

if (NOT NoWebp)
    target_link_libraries(tests PRIVATE ${libwebp_LIBRARIES} ${libpng_LIBRARIES})
endif (NOT NoWebp)

if (NOT NoLottie)
    if (NOT NoBundledLottie)
        target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/rlottie/inc)
    endif (NOT NoBundledLottie)
    target_link_libraries(tests PRIVATE rlottie)
    target_compile_definitions(tests PRIVATE LOT_BUILD)
endif (NOT NoLottie)

if (NOT NoTranslations)
    target_include_directories(tests PRIVATE ${Intl_INCLUDE_DIRS})
    target_link_libraries(tests PRIVATE ${Intl_LIBRARIES})
endif (NOT NoTranslations)

if (NOT tgvoip_INCLUDE_DIRS STREQUAL "")
    target_include_directories(tests SYSTEM PRIVATE ${tgvoip_INCLUDE_DIRS})
endif (NOT tgvoip_INCLUDE_DIRS STREQUAL "")
if (NOT NoVoip)
    target_link_libraries(tests PRIVATE ${tgvoip_LIBRARIES})
endif (NOT NoVoip)

add_custom_target(run-tests ${CMAKE_CURRENT_BINARY_DIR}/tests DEPENDS tests)

# Unit tests of pure helpers; unlike "tests" they need neither TDLib nor
# libpurple, so they build against the current gtest.
add_executable(unit-tests EXCLUDE_FROM_ALL
    message-token-test.cpp
    ../message-token.cpp
    outgoing-tokens-test.cpp
    ../outgoing-tokens.cpp
    message-revision-test.cpp
    ../message-revision.cpp
    client-info-test.cpp
    ../client-info.cpp
    chat-lines-test.cpp
    ../chat-lines.cpp
)
set_property(TARGET unit-tests PROPERTY CXX_STANDARD 17)
target_include_directories(unit-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(unit-tests PRIVATE gtest gtest_main pthread)
# Pure helpers over TDLib API objects.
add_executable(group-membership-tests EXCLUDE_FROM_ALL
    group-membership-test.cpp
    ../group-membership.cpp
)
set_property(TARGET group-membership-tests PROPERTY CXX_STANDARD 17)
target_include_directories(group-membership-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(group-membership-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests group-membership-tests)
# The notices group events give.
add_executable(service-notice-tests EXCLUDE_FROM_ALL
    service-notice-test.cpp
    ../service-notice.cpp
    ../format.cpp
    ${CMAKE_BINARY_DIR}/config.cpp
)
set_property(TARGET service-notice-tests PROPERTY CXX_STANDARD 17)
target_include_directories(service-notice-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(service-notice-tests PRIVATE gtest gtest_main pthread fmt::fmt ${Purple_LIBRARIES})
add_dependencies(unit-tests service-notice-tests)
# Pure helpers for edited messages, over TDLib API objects.
add_executable(message-edit-tests EXCLUDE_FROM_ALL
    message-edit-test.cpp
    ../message-edit.cpp
    message-reaction-test.cpp
    ../message-reaction.cpp
    message-reply-test.cpp
    ../message-reply.cpp
    ../message-token.cpp
)
set_property(TARGET message-edit-tests PROPERTY CXX_STANDARD 17)
target_include_directories(message-edit-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(message-edit-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests message-edit-tests)
# Whether a login step needs a user the UI cannot ask.
add_executable(login-step-tests EXCLUDE_FROM_ALL
    login-step-test.cpp
    ../login-step.cpp
)
set_property(TARGET login-step-tests PROPERTY CXX_STANDARD 17)
target_include_directories(login-step-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(login-step-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests login-step-tests)
# Which TDLib update is the last one the poll thread receives.
add_executable(last-update-tests EXCLUDE_FROM_ALL
    last-update-test.cpp
    ../last-update.cpp
)
set_property(TARGET last-update-tests PROPERTY CXX_STANDARD 17)
target_include_directories(last-update-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(last-update-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests last-update-tests)

# Where fetching a chat's skipped messages stops.
add_executable(history-gap-tests EXCLUDE_FROM_ALL
    history-gap-test.cpp
    ../history-gap.cpp
    ../identifiers.cpp
)
set_property(TARGET history-gap-tests PROPERTY CXX_STANDARD 17)
target_include_directories(history-gap-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(history-gap-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests history-gap-tests)

# Which user a group chat member's name stands for.
add_executable(member-name-tests EXCLUDE_FROM_ALL
    member-name-test.cpp
    ../member-name.cpp
)
set_property(TARGET member-name-tests PROPERTY CXX_STANDARD 17)
target_include_directories(member-name-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(member-name-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests member-name-tests)

# What a buddy is named.
add_executable(buddy-alias-tests EXCLUDE_FROM_ALL
    buddy-alias-test.cpp
    ../buddy-alias.cpp
)
set_property(TARGET buddy-alias-tests PROPERTY CXX_STANDARD 17)
target_include_directories(buddy-alias-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(buddy-alias-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests buddy-alias-tests)

# What to ask TDLib when a chat's conversation opens.
add_executable(chat-opening-tests EXCLUDE_FROM_ALL
    chat-opening-test.cpp
    ../chat-opening.cpp
)
set_property(TARGET chat-opening-tests PROPERTY CXX_STANDARD 17)
target_include_directories(chat-opening-tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(chat-opening-tests PRIVATE gtest gtest_main pthread Td::TdStatic)
add_dependencies(unit-tests chat-opening-tests)

add_custom_target(run-unit-tests ${CMAKE_CURRENT_BINARY_DIR}/unit-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/group-membership-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/message-edit-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/login-step-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/last-update-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/history-gap-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/member-name-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/buddy-alias-tests
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/chat-opening-tests
    DEPENDS unit-tests)
