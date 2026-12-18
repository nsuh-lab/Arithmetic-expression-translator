cmake_minimum_required(VERSION 3.5)
set(PROJECT_NAME ArithmTranslator)
project(${PROJECT_NAME})

include(CTest)
enable_testing()

add_library(ar_core STATIC
    Ar_Expression.h
    Ar_Expression.cpp
    Tokens.h
    Tokens.cpp
    TStack.h
)
target_include_directories(ar_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${PROJECT_NAME} main.cpp)    
target_link_libraries(${PROJECT_NAME} PRIVATE ar_core)

if(BUILD_TESTING)
    # add googletest, version 1.18.0
    add_subdirectory("${PROJECT_SOURCE_DIR}/gtest/googletest-1.18.0")
    #set(GTEST_INCLUDES "${gtest_SOURCE_DIR}/include/gtest")

	add_subdirectory(test)
endif()
