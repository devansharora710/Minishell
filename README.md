# minishell 🐚

`minishell` is a fully functional **Unix-like command-line shell** implemented in **C++**, designed to closely emulate core behavior of Bash.  
The project was built from scratch to gain hands-on experience with **process control, file descriptors, pipelines, redirection, terminal interaction, and shell parsing logic**.

This shell supports **built-in commands, execution of external executables, pipelines, I/O redirection, command history, and tab autocompletion**, all implemented using low-level POSIX system calls.

---

## 📌 Key Highlights

- Written entirely in **C++**
- Uses **POSIX system calls** (`fork`, `execv`, `pipe`, `dup2`, etc.)
- Integrated with **GNU Readline** for interactive input
- Clean separation between parsing, execution, redirection, and history handling
- Designed with correctness and resource safety in mind

---

## ✨ Features Overview

- ✅ Built-in shell commands
- ✅ External command execution via `$PATH`
- ✅ Pipelines (`|`)
- ✅ Stdout & stderr redirection (`>`, `>>`, `2>`, `2>>`)
- ✅ Persistent command history
- ✅ Tab-based autocompletion
- ✅ Quoting & escape handling

---

## 🔹 Executing External Commands

- External commands are located by searching directories listed in the `$PATH` environment variable
- The shell:
  1. Calls `fork()` to create a child process
  2. Replaces the child process using `execv()`
  3. Parent process waits using `wait()`

Example:
```sh
ls
gcc main.cpp
./a.out
