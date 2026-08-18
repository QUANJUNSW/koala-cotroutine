add_library(KoalaCoroutine INTERFACE)

target_sources(
	KoalaCoroutine
	INTERFACE
	FILE_SET HEADERS
	BASE_DIRS include
	FILES
		include/task.hpp
		include/executor.hpp
		include/task_awaiter.hpp
		include/task_promise.hpp
		include/result.hpp
		include/completion_awaiter.hpp
		include/common_utility.hpp
)

target_compile_features(
	KoalaCoroutine
	INTERFACE
	cxx_std_23
)

add_library(VariousExecutor STATIC various_executor.cpp)

target_sources(
	VariousExecutor
	PUBLIC
	FILE_SET HEADERS
	BASE_DIRS include
	FILES
		include/various_executor.hpp
)

target_link_libraries(
	VariousExecutor
	PUBLIC
	KoalaCoroutine
)