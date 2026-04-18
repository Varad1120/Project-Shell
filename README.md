# LSH - A Custom Shell

A simple, lightweight shell implementation written in C. This project demonstrates the core concepts of how a shell works, including process creation, command execution, and built-in command handling.

## Features

- **Command Execution**: Supports running standard system commands (e.g., `ls`, `pwd`, `grep`, `cat`) by searching the system's PATH.
- **Built-in Commands**:
  - `cd <directory>`: Change the current working directory.
  - `help`: Display information about the shell and its built-in functions.
  - `exit`: Terminate the shell session.
- **Dynamic Input Handling**: Automatically handles variable-length input lines and arguments.
- **Process Management**: Uses `fork()`, `execvp()`, and `waitpid()` for robust command execution.

## Getting Started

### Prerequisites

To compile and run this shell, you need a C compiler (like `gcc`) and a Unix-like environment (macOS, Linux, etc.).

### Compilation

You can compile the project using the following command:

```bash
gcc -o main main.c
```

### Usage

Once compiled, you can start the shell by running:

```bash
./main
```

You will see a prompt (`> `) where you can enter commands:

```bash
> ls -l
> cd Documents
> help
> exit
```

## How It Works

The shell operates in a simple loop:
1. **Read**: Get the command line from standard input.
2. **Parse**: Split the command line into a list of arguments.
3. **Execute**: 
   - Check if the command is a "built-in" (like `cd`).
   - If not, create a new process using `fork()`.
   - In the child process, use `execvp()` to run the command.
   - In the parent process, wait for the child to complete using `waitpid()`.

---
*Created by Varad*
