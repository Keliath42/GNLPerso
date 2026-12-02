*This activity has been created as part of the 42 curriculum by kpuythor.*

# Get Next Line

## Description

Get Next Line is a C programming project from the 42 Common Core curriculum.
Its objective is to implement a function that reads and returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

Each call returns the next line, including the terminating newline character (`\n`) when present. If the last line does not end with a newline, it is returned as it is. The function returns `NULL` when there is nothing left to read or when an error occurs.

This project focuses on:

- File descriptors and the `read()` system call.
- Static variables and persistence between function calls.
- Dynamic memory allocation and memory management.
- String manipulation and buffer management.
- Error handling and end-of-file detection.

## Instructions

### Project files

| File | Purpose |
| --- | --- |
| `get_next_line.c` | Main function and line-reading logic. |
| `get_next_line_utils.c` | Helper functions for string and memory manipulation. |
| `get_next_line.h` | Function prototypes, required headers and default buffer size. |

### Compilation and usage

Create a temporary `main.c` to test the function:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

Compile and run the test program:

```bash
printf 'Hello\nWorld\nLast line' > test.txt
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl_test
./gnl_test
```

Expected output:

```text
Hello
World
Last line
```

The caller is responsible for freeing each returned line and closing the file descriptor.

### Buffer size

The `BUFFER_SIZE` macro defines the maximum number of bytes requested in each call to `read()`. It does not limit the length of the returned line.

The default value is defined in the header and can be overridden at compilation time:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c -o gnl_test
./gnl_test

cc -Wall -Wextra -Werror -D BUFFER_SIZE=1000 get_next_line.c get_next_line_utils.c -o gnl_test
./gnl_test
```

### Testing

Check memory management on Linux with Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl_test
```

The implementation was tested with different buffer sizes, including small and large values, and with external testers and Valgrind. The test runs completed successfully without reported memory errors.

The temporary test program and input files are not required for the project submission.

## Algorithm

### Initial approach (V1)

My first implementation used a dynamically allocated static pointer as a stash and a separate reading buffer. Each chunk read from the file was appended to the stash until a newline or the end of the file was reached.

The complete line was then extracted from the stash, and any remaining characters were copied into a new allocation for the next call.

Although this approach worked, it required several allocations and careful management of the old stash, the buffer and temporary pointers. I decided to redesign the algorithm to simplify these responsibilities.

### Selected approach (V2)

The final implementation uses two main components:

- A fixed-size static character array, `stash[BUFFER_SIZE + 1]`, which acts both as the reading buffer and as storage for unread characters between calls.
- A dynamically allocated string, `line`, which accumulates the characters of the current line.

The additional byte in the static array is reserved for the terminating null character (`\0`). Because the array has static storage duration, its contents persist between calls and it is initially zero-initialized.

The static array only needs to hold one chunk of input at a time. The dynamic string can grow beyond `BUFFER_SIZE`, allowing the function to return lines of arbitrary length, subject to available memory.

### Step-by-step operation

1. Validate the file descriptor and buffer size, then initialize the dynamic line.
2. Examine the current contents of the stash before performing another read. This is important because a previous call may have left unused characters in the buffer.
3. If the stash contains a newline:
   - Extract the characters up to and including the first newline.
   - Append them to the accumulated line.
   - Shift the remaining characters to the beginning of the static array using `ft_memmove`.
   - Return the completed line without reading any further.
4. If the stash contains no newline:
   - Append its entire contents to the accumulated line.
   - Read the next chunk directly into the same static array.
   - Check the return value of `read()` before indexing the array. A negative value indicates an error; otherwise, add a null terminator at the returned index.
   - Repeat the process until a newline, EOF or an error is encountered.
5. At EOF, return the accumulated line if it is not empty. Otherwise, free it and return `NULL`.
6. If reading or allocation fails, release any temporary dynamic allocations and return `NULL`.

### Example

Consider the input `Hello\nWorld\n` with `BUFFER_SIZE = 8`.

| Operation | Static stash | Accumulated line |
| --- | --- | --- |
| First read | `Hello\nWo` | Empty |
| Extract first line and shift remainder | `Wo` | `Hello\n` |
| Return first line | `Wo` | Returned to caller |
| Next call: consume remaining characters | `Wo` (consumed) | `Wo` |
| Read next chunk | `rld\n` | `Wo` |
| Extract and append | Empty | `World\n` |
| Return second line | Empty | Returned to caller |

The next call reaches EOF and returns `NULL`.

### Why this algorithm?

The main reason for choosing this approach was to simplify memory management while keeping support for lines longer than the reading buffer.

**Static buffer.** The stash is allocated once for the lifetime of the program rather than being dynamically recreated during each call. It is therefore never passed to `free()`. Removing the separate reading buffer and dynamically allocated stash reduces the number of allocations and the number of pointers to manage.

**Dynamic line.** Only the current line needs to grow dynamically. This separates the size of a read operation from the length of the line being constructed.

**Preserving unread data.** Processing the existing stash before calling `read()` ensures that no leftover characters are overwritten. As soon as a complete line is available, the function returns it without performing unnecessary reads.

**In-place movement.** The remaining characters are moved within the static array rather than copied into a new allocation. Since the source and destination can overlap, a custom `ft_memmove` is used. If the newline is at index `j`, moving `ft_strlen(stash) - j` bytes from `stash + j + 1` also copies the terminating null character.

**Trade-offs.** The static stash occupies `BUFFER_SIZE + 1` bytes throughout the program's execution. Repeated string concatenation also requires allocations and copies of the accumulated line. For very long lines and small buffer sizes, this can result in quadratic copying time. A more complex growing-buffer strategy could improve this, but the selected algorithm prioritizes simplicity and clear memory ownership. A single static stash is intended for sequential reading from one file descriptor, not interleaved reading from multiple file descriptors.

## Resources

### Documentation

- [read(2)](https://man7.org/linux/man-pages/man2/read.2.html) — reading from a file descriptor, return values and EOF.
- [malloc(3) and free(3)](https://man7.org/linux/man-pages/man3/malloc.3.html) — dynamic memory management.
- [Codequoi.com](https://www.codequoi.com/manipuler-un-fichier-a-laide-de-son-descripteur-en-c/) — Explications sur les file descriptors et le fonctionnement de read().

### Testing tools


- [Tripouille's gnlTester](https://github.com/Tripouille/gnlTester)
- Valgrind — memory errors and leak detection.

### Use of AI

ChatGPT was used as a learning and debugging assistant throughout the project.

Its role was limited to explaining programming concepts (such as file descriptors and read), asking guiding questions and helping analyze errors or unexpected behaviors.

All functions were implemented and debugged manually, with an emphasis on understanding the underlying logic rather than receiving ready-made solutions.

AI was also used to help write this README.
