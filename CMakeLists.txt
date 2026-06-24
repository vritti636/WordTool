cmake_minimum_required(VERSION 3.12)
project(WordTool VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files definitions
set(COMMON_HEADERS
    include/Trie.h
    include/DictionaryManager.h
    include/BoggleSolver.h
    include/WordLadderSolver.h
    include/ScrabbleSolver.h
    include/GameManager.h
    include/StatisticsManager.h
    include/Logger.h
    include/Config.h
)

set(COMMON_SOURCES
    src/Trie.cpp
    src/DictionaryManager.cpp
    src/BoggleSolver.cpp
    src/WordLadderSolver.cpp
    src/ScrabbleSolver.cpp
    src/GameManager.cpp
    src/StatisticsManager.cpp
    src/Logger.cpp
    src/Config.cpp
)

# Include directories
include_directories(include)

# CLI Target
add_executable(wordtool_cli src/main_cli.cpp ${COMMON_SOURCES} ${COMMON_HEADERS})

# Unit Tests Target
add_executable(wordtool_tests tests/unit_tests.cpp ${COMMON_SOURCES} ${COMMON_HEADERS})

# Detect Qt for GUI Target
set(QT_FOUND_ANY FALSE)
find_package(Qt6 COMPONENTS Widgets QUIET)
if(Qt6_FOUND)
    set(QT_FOUND_ANY TRUE)
    set(QT_LIBRARIES Qt6::Widgets)
    message(STATUS "Qt6 found. WordTool GUI will be built.")
else()
    find_package(Qt5 COMPONENTS Widgets QUIET)
    if(Qt5_FOUND)
        set(QT_FOUND_ANY TRUE)
        set(QT_LIBRARIES Qt5::Widgets)
        message(STATUS "Qt5 found. WordTool GUI will be built.")
    endif()
endif()

if(QT_FOUND_ANY)
    # Enable automatic MOC (Meta Object Compiler)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)
    
    set(GUI_HEADERS
        include/MainWindow.h
    )
    
    set(GUI_SOURCES
        src/MainWindow.cpp
        src/main_gui.cpp
    )
    
    add_executable(wordtool_gui ${GUI_SOURCES} ${GUI_HEADERS} ${COMMON_SOURCES} ${COMMON_HEADERS})
    target_link_libraries(wordtool_gui PRIVATE ${QT_LIBRARIES})
else()
    message(WARNING "Qt5 or Qt6 Widgets component not found. GUI target 'wordtool_gui' will be skipped.")
endif()
