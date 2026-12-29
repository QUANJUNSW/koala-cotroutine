add_executable(TestCompile test.cpp)

target_link_libraries(
	TestCompile
	PRIVATE
	Core
	Executor
)

option(use_fsanitize "" ON)

target_compile_options(
	TestCompile
	PRIVATE
	$<$<BOOL:${use_fsanitize}>:-fsanitize=address -fno-omit-frame-pointer>
)
target_link_options(
	TestCompile
	PRIVATE
	$<$<BOOL:${use_fsanitize}>:-fsanitize=address>
)

add_test(
	NAME TestCompile
	COMMAND $<TARGET_FILE:TestCompile>
)