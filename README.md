*This project has been created as part of the 42 curriculum by lporrett, jlabrous.*

## Description

Minishell is a simplified Unix shell implemented in C. The goal is to reproduce
core shell behaviors: command execution, pipes, redirections, environment variable
management, signal handling, and a set of built-in commands.

This project was developed as a team of two:
- **jlabrous**: lexing, parsing, heredoc collection, expansions
- **lporrett**: redirections, execution, signal handling, built-in commands

## Instructions

### Compilation

The program uses a Makefile to automate compilation with the flags: `-Wall -Wextra -Werror -I.`

| Command      | Effect                                          |
|--------------|-------------------------------------------------|
| `make`       | Compile the program                             |
| `make clean` | Remove object files (`.o`)                      |
| `make fclean`| Remove object files and the executable          |
| `make re`    | Recompile everything from scratch               |

### Execution

The program can be run in interactive or non-interactive mode.

```bash
# Interactive mode
./minishell

# Non-interactive mode (pipe a script)
cat script.sh | ./minishell
```

Minishell supports:
- Pipes (`|`), input/output redirections (`<`, `>`, `>>`, `<<`)
- Environment variable expansion (`$VAR`, `$?`)
- Single and double quotes
- Signal handling (`ctrl-C`, `ctrl-D`, `ctrl-\`)
- Built-ins: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`

### Memory check

```bash
valgrind --leak-check=full --trace-children=yes --show-leak-kinds=all --suppressions=readline.supp ./minishell
```

## Resources

- [The Linux Programming Interface](https://broman.dev/download/The%20Linux%20Programming%20Interface.pdf)
- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html)
- [Write a Shell in C](https://brennan.io/2015/01/16/write-a-shell-in-c/)
- [All about redirections](https://catonmat.net/bash-one-liners-explained-part-three)
- [Minishell test sheet](https://docs.google.com/spreadsheets/d/1uJHQu0VPsjjBkR4hxOeCMEt3AOM1Hp_SmUzPFhAH-nA/edit?gid=0#gid=0)
- [Think like (a) git](https://think-like-a-git.net/)

### AI Usage

Claude (Anthropic) was used throughout this project as a guided learning assistant.
Specific uses included:

- Debugging memory leaks (valgrind analysis and fixing strategies)
- Norm compliance review (norminette rules, function splitting)
- Signal handling design (`sigaction`, `g_signal`, `rl_done`)
- Architecture discussions (struct design, union removal, error handling patterns)
- Writting this README ;)
