# abg-cp

A lightweight, educational implementation of the Unix `cp` command written in C.  
This project demonstrates low-level file I/O using POSIX system calls (`open`, `read`, `write`, `close`) and robust error handling. It is intended to showcase fundamental systems programming skills.

## Features

- Copies the content of a source file to a target file.
- Uses a fixed-size buffer (`MEM_BUFFER = 32` bytes) for efficient chunked copying.
- Handles missing arguments gracefully with descriptive error messages.
- Creates the target file with permissions `0644` (rw-r--r--) if it does not exist, or truncates it if it does.
- Validates file descriptors and system call results, providing `perror()` output on failures.
- Closes file descriptors cleanly in all error paths.

## Building

Compile the program with any C compiler (e.g., `gcc`):

```Bash
gcc -o abg-cp abg-cp.c
```

## Usage
```Bash
./abg-cp <source_file> <target_file>
```
- source_file – existing file to copy from.
- target_file – destination file.
**NOTE** - Currently, `target_file` will be created if not present and overwritten if a filepath already exists.

## Examples
```Bash
# Copy a file (extension agnostic)
./abg-cp notes.txt notes_backup.txt

# Copy a binary file
./abg-cp image.png image_copy.png
```

## Sample Output
```Bash
abg-cp copying started...
Source file descriptor: 3
Target file descriptor: 4
Copying complete to: notes_backup.txt
```

If the source file does not exist:
```Bash
abg-cp copying started...
Failed to open source file: No such file or directory
```

If the target file cannot be written (e.g. permissions):
```Bash
abg-cp copying started...
Failed to open target file: Permission denied
```

## Current Limitations
- Fixed 32‑byte buffer – not optimized for large files (but demonstrates buffered I/O).
- No preservation of file metadata (permissions, timestamps, etc.).
- No support for copying directories or special files.
- No progress indicator or verbose mode.
- Overwrites the target file without prompting.

These limitations are intentional to keep the code focused on system calls, file reading/writing, and error handling.

## License

The project is for educational and demonstration purposes. Feel free to use, modify, and distribute the code as you wish. 