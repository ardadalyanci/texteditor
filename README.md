# TextEditor

A terminal-based text editor implemented in C, designed with a focus on manual memory management and low-latency I/O operations.

## Architecture & Features

* **Dynamic Buffer Allocation:** Utilizes `malloc` and `realloc` to handle variable-length text inputs without static bounds.
* **State Persistence:** Implements C standard I/O (`fread`, `fwrite`, `fseek`) for localized state saving and loading via `not.txt`.
* **Memory Safety:** Explicit heap deallocation mechanisms to ensure zero memory leaks during runtime and upon termination.
* **Input Handling:** Context-aware whitespace injection and safe buffer reading to mitigate overflow risks.

## Build Instructions

This project utilizes a standard `Makefile` for compilation. Ensure `gcc` is installed on your system.

```bash
git clone [https://github.com/ardadalyanci/texteditor.git](https://github.com/ardadalyanci/texteditor.git)
cd texteditor
make
Usage
Execute the compiled binary directly from the terminal:

Bash

./texteditor
To remove compiled object files and binaries:

Bash

make clean
