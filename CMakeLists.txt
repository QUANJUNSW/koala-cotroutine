cmake_minimum_required(VERSION 3.28)

file(STRINGS version.txt project_version)

project(
	koala-coroutine
	VERSION ${project_version}
	DESCRIPTION "A commonly used cpp coroutine library"
	LANGUAGES CXX
)

include(GNUInstallDirs)

set(package_info_install_dir ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME})
set(package_include_install_dir ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME})


include(CMakePackageConfigHelpers)

set(config_file cmake/${PROJECT_NAME}-config.cmake)
set(config_version_file cmake/${PROJECT_NAME}-config-version.cmake)

configure_package_config_file(
	${config_file}.in
	${CMAKE_CURRENT_BINARY_DIR}/${config_file}
	INSTALL_DESTINATION ${package_info_install_dir}
)

write_basic_config_version_file(
	${config_version_file}
	COMPATIBILITY ExactVersion
)

install(
	FILES
		${CMAKE_CURRENT_BINARY_DIR}/${config_file}
		${CMAKE_CURRENT_BINARY_DIR}/${config_version_file}
	DESTINATION ${package_info_install_dir}
)

add_subdirectory(src)

include(CTest)

if(BUILD_TESTING)
	add_subdirectory(tests)
endif()