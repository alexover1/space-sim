#define NOB_IMPLEMENTATION
#include "nob.h"

static void build(Cmd *cmd)
{
	cmd_append(cmd, "clang");
	cmd_append(cmd, "sim.c");
	cmd_append(cmd, "-o", "sim");
	cmd_append(cmd, "-std=c99", "-pedantic");
	cmd_append(cmd, "-Wall", "-Wextra", "-Werror", "-ferror-limit=1");
	cmd_append(cmd, "-I/home/alex/Software/raylib-6.0_linux_amd64/include");
	cmd_append(cmd, "-L/home/alex/Software/raylib-6.0_linux_amd64/lib");
	cmd_append(cmd, "-l:libraylib.a");
	cmd_append(cmd, "-lX11");
	cmd_append(cmd, "-lm");
}

static void run(Cmd *cmd)
{
	cmd_append(cmd, "./sim");
}

int main(int argc, char **argv)
{
	GO_REBUILD_URSELF(argc, argv);

	const char *program_name = shift(argv, argc);
	const char *command_name = "build";
	if (argc > 0) command_name = shift(argv, argc);

	Cmd cmd = {0};

	build(&cmd);
	if (!cmd_run(&cmd)) return 1;

	if (strcmp(command_name, "run") == 0)
	{
		run(&cmd);
		if (!cmd_run(&cmd)) return 1;
	}

	return 0;
}
