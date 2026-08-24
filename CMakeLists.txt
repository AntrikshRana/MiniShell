cmake_minimum_required(VERSION 3.16)

project (MiniShell LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OM)

add_executable(shell
	shell.c
	builtins.c
	parser.c
	pipeline.c
)
