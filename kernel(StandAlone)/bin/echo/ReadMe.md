## AditiOS Programs

### Command Structure

AditiOS follows a program-based command execution model.

Commands follow this general structure:

    PROGRAM params & flags

Where:

- **PROGRAM:** The name of the program to execute.
- **params:** Arguments passed to the program.
- **flags:** Optional flags that modify the program's behavior.

### Example

    echo "hello world"

In this example:

- `echo` is the program being executed.
- `"hello world"` is the argument passed to the program.

## Program Directory

All executable programs supported by AditiOS shall reside inside the `bin/` directory.

Each program is maintained independently and is responsible for processing its own arguments and flags.

### Directory Structure

    kernel/
    └── bin/
        ├── echo/
        ├── cat/
        ├── ls/
        └── ...

This structure keeps individual programs separate from the kernel and allows AditiOS to expand its command set without tightly coupling command implementations to the shell.