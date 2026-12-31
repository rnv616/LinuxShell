# LinuxShell
This is a beginner-level shell coded in C for educational purposes. It uses concepts like process creation (fork), execution (execvp), DMA and string parsing.

## Features
1. Reads user input using manual memory allocation (an important C feature) rather than relying on getline
2. Splits input lines into tokens separated by spaces (strtok)
3. Forks child processes and executes system commands found in PATH
4. Includes built in commands that cannot be run as external processes (listed later)
5. Reports memory allocation errors, missing arguments and execution failures using perror and stderr
6. The shell operates on a standard Read-Parse-Execute loop.

## Built-In Commands
""" cd """ - changes the current working directory to the specified path
""" help """ - displays a welcome message and lists all available built-in commands
""" Exit """ - terminates the shell session

## Limitations
1. It only takes whitespace as a delimiter.
2. There is no piping or redirection which I hope to implement later.
