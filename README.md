*This project has been created as part of the 42 curriculum by ichimvis.*

# Get Next Line

## Description

Get Next Line (GNL) is a C project that reads a file descriptor one line at a time. Each call to `get_next_line()` returns the next line, including its newline (`\n`) when present, or `NULL` when no data remains or an error occurs.

```c
char *get_next_line(int fd);
```

The project explores file descriptors, static variables, dynamic memory allocation and buffered reading. It uses `read()`, `malloc()` and `free()`.

## Project structure

| File | Responsibility |
| --- | --- |
| `get_next_line.h` | Function prototypes, headers and default `BUFFER_SIZE` (42). |
| `get_next_line.c` | Reading, line extraction and management of leftover data. |
| `get_next_line_utils.c` | String operations and memory allocation helpers. |

## Algorithm

The implementation uses a **static string (stash)** to preserve unread characters between calls. A temporary buffer receives chunks of data from `read()`, while the stash accumulates them.

### Function hierarchy

```text
get_next_line()
├── read_file()          Read and accumulate data
│   ├── ft_calloc()      Allocate zeroed memory
│   ├── read()           Read a chunk from the descriptor
│   ├── ft_strchr()      Search for a newline
│   └── ft_join_free()   Join data and release the old stash
│       └── ft_strjoin() Allocate and combine strings
├── ft_line()            Extract the next line
└── ft_next()            Preserve leftover characters
```

`ft_strlen()` supports string sizing, and `ft_calloc()` uses `ft_bzero()` to initialize allocated memory.

### How it works

1. **Validate:** `get_next_line()` checks the file descriptor and buffer size.
2. **Read:** `read_file()` reads chunks of up to `BUFFER_SIZE` bytes into a temporary buffer. Each chunk is null-terminated.
3. **Accumulate:** `ft_join_free()` calls `ft_strjoin()` to combine the stash and new chunk, then frees the old stash. Reading stops when the latest chunk contains a newline, EOF is reached, or a read error occurs.
4. **Extract:** `ft_line()` allocates and copies the first line, including the newline if present.
5. **Preserve:** `ft_next()` copies any characters after the first newline into a new allocation and frees the old stash. If no newline exists, it frees the stash and returns `NULL`.
6. **Return:** The extracted line is returned to the caller, who must free it. The static pointer retains the remaining data for the next call.

### Example

With `BUFFER_SIZE = 4` and file contents `Hello\nWorld\nEnd`:

| Call | Chunks read | Returned line | Remaining stash |
| --- | --- | --- | --- |
| 1 | `Hell`, `o\nWo` | `Hello\n` | `Wo` |
| 2 | `rld\n` | `World\n` | Empty string |
| 3 | `End`, EOF | `End` | `NULL` |
| 4 | EOF | `NULL` | `NULL` |

### Why this algorithm?

A static pointer allows data to survive between calls without global variables or repositioning the file descriptor. Reading in chunks avoids intentionally loading the entire file before extracting lines. Separating reading, extraction and cleanup makes the implementation easier to understand and maintain.

The trade-off is that repeated string joins allocate and copy the growing stash, which can take quadratic time for long lines with a fixed small buffer size. The reading loop checks the accumulated stash (`res`) for a newline before performing another `read()` operation. If a complete line is already available, no additional reading is necessary. This minimizes unnecessary system calls and allows the function to return existing lines efficiently while preserving any remaining data for subsequent calls.

## Instructions

### 1. Create a test file

From the repository root:

```sh
printf 'Hello\nWorld\nEnd' > test.txt
```

### 2. Create a test program

Save the following as `main.c` (for local testing only):

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd == -1)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("[%s]\n", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### 3. Compile and run

Using the default buffer size (42):

```sh
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o gnl
```
```sh
./gnl
```

To override the buffer size:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=4 main.c get_next_line.c get_next_line_utils.c -o gnl
```
```sh
./gnl
```

Expected output (brackets make newline characters visible):

```text
[Hello
]
[World
]
[End]
```

### 4. Additional tests

Replace the contents of `test.txt` and compare the returned lines with the expected results.

| File contents | Expected successive returns |
| --- | --- |
| Empty file | `NULL` |
| `A` | `A`, `NULL` |
| `A\n` | `A\n`, `NULL` |
| `\n\n` | `\n`, `\n`, `NULL` |
| `A\nB` | `A\n`, `B`, `NULL` |

Repeat with buffer sizes `1`, `42`, `9999` and `10000000`. Also test long lines, invalid descriptors and standard input (`get_next_line(STDIN_FILENO)`).

On systems with Valgrind installed, check memory usage:

```sh
cc -Wall -Wextra -Werror -g -D BUFFER_SIZE=4 main.c get_next_line.c get_next_line_utils.c -o gnl
```
```sh
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

The test program and input file are not mandatory submission files.

## Resources

- 42 Get Next Line subject, version 14.3.
- [read(2)](https://man7.org/linux/man-pages/man2/read.2.html) — reading from file descriptors and return values.
- [open(2)](https://man7.org/linux/man-pages/man2/open.2.html) — opening files and file descriptors.
- [malloc(3) and free(3)](https://man7.org/linux/man-pages/man3/malloc.3.html) — dynamic memory management.
- [C storage duration](https://en.cppreference.com/w/c/language/storage_duration.html) — static variables and lifetime.
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html) — memory debugging.

### AI usage

ChatGPT was used to explain buffered reading and static variables, visualize the algorithm and function calls, review the implementation for memory-management and logic issues, interpret Valgrind reports, suggest targeted code corrections and test cases, and draft this README.
