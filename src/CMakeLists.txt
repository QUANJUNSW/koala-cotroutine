add_library(KoalaCoroutine SHARED executor.cpp)

target_sources(
	KoalaCoroutine
	PUBLIC
	FILE_SET HEADERS
	BASE_DIRS include
	FILES
		include/task.hpp
		include/executor.hpp
		include/task_awaiter.hpp
		include/task_promise.hpp
		include/blocked_task.hpp
)

target_compile_features(
	KoalaCoroutine
	PUBLIC
	cxx_std_20
)
