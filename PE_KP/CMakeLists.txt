cmake_minimum_required(VERSION 3.16)
project(MediaVault VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(MediaVault
    main.cpp
    models/MediaItem.cpp models/Book.cpp models/Magazine.cpp models/AudioCD.cpp
    models/CDRom.cpp models/Cassette.cpp models/VideoCassette.cpp
    managers/LibraryManager.cpp storage/FileManager.cpp)
target_include_directories(MediaVault PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

set_target_properties(MediaVault PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
target_compile_definitions(MediaVault PRIVATE MEDIA_VAULT_DATA_FILE="${CMAKE_CURRENT_SOURCE_DIR}/data/library.txt")

include(CTest)
if(BUILD_TESTING)
    add_executable(MediaVaultTests
        tests/MediaVaultTests.cpp
        models/MediaItem.cpp
        models/Book.cpp
        models/Magazine.cpp
        models/AudioCD.cpp
        models/CDRom.cpp
        models/Cassette.cpp
        models/VideoCassette.cpp
        managers/LibraryManager.cpp
        storage/FileManager.cpp)
    target_include_directories(MediaVaultTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_compile_definitions(MediaVaultTests PRIVATE
        MEDIA_VAULT_DATA_FILE="${CMAKE_CURRENT_SOURCE_DIR}/data/library.txt")

    add_test(NAME MediaVault.Unit COMMAND MediaVaultTests)
    add_test(NAME MediaVault.PersistenceWrite COMMAND MediaVaultTests --persistence-write)
    add_test(NAME MediaVault.PersistenceRead COMMAND MediaVaultTests --persistence-read)
    set_tests_properties(MediaVault.PersistenceWrite PROPERTIES
        FIXTURES_SETUP MediaVaultSavedLibrary)
    set_tests_properties(MediaVault.PersistenceRead PROPERTIES
        FIXTURES_REQUIRED MediaVaultSavedLibrary)
endif()
