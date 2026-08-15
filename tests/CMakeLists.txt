add_executable(TestCompile test.cpp)

target_link_libraries(
	TestCompile
	PRIVATE
	KoalaCoroutine
	VariousExecutor
)

target_compile_options(
	TestCompile
	PRIVATE
	-fsanitize=address -fno-omit-frame-pointer
)
target_link_options(
	TestCompile
	PRIVATE
	-fsanitize=address
)

add_test(
	NAME TestCompile
	COMMAND $<TARGET_FILE:TestCompile>
)