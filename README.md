# Pipex

Recreates a shell pipeline in C. A Hive Helsinki (42 network) project.

![Demo: pipex gives the same output as the bash pipeline, then handles a missing file and an unknown command](docs/demo.gif)

```bash
./pipex infile "cmd1" "cmd2" outfile
```

does the same as

```bash
< infile cmd1 | cmd2 > outfile
```

## Build and run

```bash
make
./pipex in.txt "sort" "uniq -c" out.txt
cat out.txt
```

With `in.txt` holding banana, apple, cherry and apple, `out.txt` gets:

```
      2 apple
      1 banana
      1 cherry
```

## How it works

1. `pipe()` makes a channel between the two commands.
2. `fork()` starts two child processes.
3. In the first child, `dup2()` points standard input at the input file and standard output into the pipe. In the second, input comes from the pipe and output goes to the output file.
4. Each command is looked up in the `PATH` from the environment and started with `execve()`.
5. The parent closes its ends of the pipe and waits for both children.

Errors behave the way a shell's do. A missing input file is reported but the second command still runs, and an unknown command prints `command not found` and exits with status 127.

## What I learned

How processes, file descriptors and pipes fit together under the shell. This was the groundwork for Minishell.
