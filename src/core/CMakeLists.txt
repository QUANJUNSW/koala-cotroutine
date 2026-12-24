add_library(Core INTERFACE)

target_sources(
	Core
	INTERFACE
	FILE_SET HEADERS
	BASE_DIRS interface
	FILES
		interface/task.hpp
		interface/task_awaiter.hpp
		interface/task_promise.hpp
		interface/result.hpp
		interface/completion_awaiter.hpp
		interface/common_utility.hpp
)

target_compile_features(
	Core
	INTERFACE
	cxx_std_23
)

install(
	TARGETS Core
	EXPORT CoreTargets
	FILE_SET HEADERS
		DESTINATION ${package_include_install_dir}/core
)

install(
	EXPORT CoreTargets
	DESTINATION ${package_info_install_dir}
	NAMESPACE Koala::Coroutine::
)
