add_library(Executor STATIC loop_exec.cpp)

target_sources(
	Executor
	PUBLIC
	FILE_SET HEADERS
	BASE_DIRS interface
	FILES
		interface/loop_exec.hpp
)

target_compile_features(
	Executor
	PUBLIC
	cxx_std_20
)

install(
	TARGETS Executor
	EXPORT ExecutorTargets
		FILE_SET HEADERS
	DESTINATION ${package_include_install_dir}/executor
)

install(
	EXPORT ExecutorTargets
	DESTINATION ${package_info_install_dir}
	NAMESPACE Koala::Coroutine::
)