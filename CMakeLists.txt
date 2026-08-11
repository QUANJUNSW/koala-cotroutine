cmake_minimum_required(VERSION 3.28)

project(
	koala-coroutine
	VERSION 0.0.0.1
	DESCRIPTION "A commonly used cpp coroutine library"
	LANGUAGES CXX
)

add_subdirectory(src)

include(CTest)

if(BUILD_TESTING)
	add_subdirectory(tests)
endif()
