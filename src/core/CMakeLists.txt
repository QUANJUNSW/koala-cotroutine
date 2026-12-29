add_library(Core INTERFACE)

target_sources(
	Core
	INTERFACE
	FILE_SET HEADERS
	BASE_DIRS interface
	FILES
		interface/task.hpp
		interface/task_promise.hpp
		interface/result.hpp
)

target_compile_features(
	Core
	INTERFACE
	cxx_std_23
)

add_library(CoreUtil INTERFACE)

target_sources(
	CoreUtil
	INTERFACE
	FILE_SET HEADERS
	BASE_DIRS interface
	FILES
		interface/core_util.hpp
)

target_compile_features(
	Core
	INTERFACE
	cxx_std_20
)

target_link_libraries(
	Core
	INTERFACE
	CoreUtil
)

install(
	TARGETS Core CoreUtil
	EXPORT CoreTargets
	FILE_SET HEADERS
		DESTINATION ${package_include_install_dir}/core
)

install(
	EXPORT CoreTargets
	DESTINATION ${package_info_install_dir}
	NAMESPACE Koala::Coroutine::
)
