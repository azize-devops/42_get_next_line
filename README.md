*This project has been created as part of the 42 curriculum by azdursun.*

<div align="center">

# 📄 get_next_line

**Read a file descriptor one line at a time**

![Language](https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white)
![School](https://img.shields.io/badge/42-Istanbul-000000?style=flat-square&logo=42&logoColor=white)
![Norm](https://img.shields.io/badge/norminette-passing-success?style=flat-square)
![Bonus](https://img.shields.io/badge/bonus-multiple%20fds-blueviolet?style=flat-square)

[Description](#-description) •
[Instructions](#-instructions) •
[Algorithm](#-algorithm) •
[Resources](#-resources)

</div>

---

## 📖 Description

`get_next_line` is a C function that reads from a file descriptor and returns **one line per call**. Calling it repeatedly (for example in a loop) lets you walk through a file, the standard input, a pipe, or any other readable file descriptor line by line.

```c
char	*get_next_line(int fd);
```

- **Return value:** the line that was read, including the terminating `\n` (except for the last line of a file that does not end with `\n`), or `NULL` when there is nothing left to read or an error occurred.
- **Allowed functions:** `read`, `malloc`, `free`.
- The returned line is heap-allocated; the caller is responsible for freeing it.

The main goal of the project is to understand **static variables**: the function must remember what it has already read but not yet returned between two separate calls, without using global variables.

The **bonus** part extends the function so that it can handle **multiple file descriptors at the same time** (e.g. read from fd 3, then 4, then 3 again) while using **only one static variable**.

### Files

| File | Content |
|------|---------|
| `get_next_line.c` | Main function and its static helpers (mandatory) |
| `get_next_line_utils.c` | Helper functions: length, copy, line extension, newline scan, cleanup |
| `get_next_line.h` | Prototypes, `t_stash` structure, default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Multi-fd version using a linked list of per-fd states |
| `get_next_line_utils_bonus.c` | Helpers for the bonus version |
| `get_next_line_bonus.h` | Bonus prototypes and the extended `t_stash` structure |

---

## 🚀 Instructions

```bash
git clone https://github.com/azize-devops/42_get_next_line.git
cd 42_get_next_line
```

### Compilation

The project is a set of source files, not a standalone program. To use it, compile the sources together with your own `main`.

The buffer size used by `read()` is set with the `BUFFER_SIZE` macro. If it is not given on the command line, it defaults to `4096`.

```bash
# Mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

# Bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c

# Without -D BUFFER_SIZE (uses the default value 4096)
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

### Example usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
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

Reading from the standard input works the same way with `fd = 0`:

```bash
./a.out < file.txt
cat file.txt | ./a.out
```

### Testing suggestions

- Very different buffer sizes: `1`, `42`, `9999`, `10000000`.
- Very short and very long lines, empty lines, an empty file.
- A file that does not end with `\n`.
- Standard input and pipes, not only regular files.
- An invalid fd (e.g. `-1` or a closed fd) must return `NULL`.
- Bonus: alternate calls between several fds.
- Memory: `valgrind --leak-check=full ./a.out`.

---

## 🛠 Algorithm

### Data structure

The state kept between calls is a small structure:

```c
typedef struct s_stash
{
	char	*data;      /* buffer of BUFFER_SIZE bytes filled by read() */
	int		read_pos;   /* index of the first byte not yet consumed      */
	int		read_end;   /* number of valid bytes in data (read() result) */
}	t_stash;
```

In the mandatory part this structure is declared `static` inside `get_next_line()`, so it survives between calls. The bytes in `data[read_pos .. read_end)` are the leftover of the previous `read()` that has not been returned yet.

### Step by step

Each call to `get_next_line(fd)` does the following:

1. **Validate input.** If `fd < 0` or `BUFFER_SIZE <= 0`, return `NULL`.
2. **Make sure there is data (`gnl_ready`).**
   - If there are unconsumed bytes left (`read_pos < read_end`), use them directly, without calling `read()`.
   - Otherwise allocate the buffer if needed and call `read(fd, data, BUFFER_SIZE)` once, then reset `read_pos` to `0`.
   - The result is `1` (data available), `0` (end of file) or `-1` (read or malloc error).
3. **Find how much belongs to the current line (`gnl_span`).** Scan from `read_pos` until either a `\n` is found (it is included) or the end of the valid data is reached. This returns the number of bytes to take and sets a `has_break` flag.
4. **Append to the line (`gnl_extend`).** Allocate a new string of size `old length + span + 1`, copy the old line and the new chunk, add `\0`, free the old line. `read_pos` is advanced by `span`.
5. **Repeat** steps 2–4 until a `\n` has been copied into the line, then return it. The remaining bytes after the `\n` stay in the buffer for the next call.
6. **End of file or error (`gnl_close`).** The buffer is freed and the state is reset.
   - At end of file, if some characters were already collected (last line without `\n`), that line is returned.
   - On error, or if nothing was collected, the partial line is freed and `NULL` is returned.

### Bonus: multiple file descriptors

The bonus keeps **one single static variable**: a pointer to the head of a linked list.

```c
typedef struct s_stash
{
	char			*data;
	int				read_pos;
	int				read_end;
	int				fd;
	struct s_stash	*next;
}	t_stash;
```

- `gnl_pick` walks the list looking for the node of the requested `fd`. If none exists, a new node is created and added to the front of the list.
- The algorithm above then runs on that node only, so each fd keeps its own buffer and position and lines from different fds never mix.
- When an fd reaches end of file or an error occurs, `gnl_drop` unlinks its node from the list and frees both the buffer and the node. Memory is only used for fds that are currently being read.

### Justification of the choices

- **Reading as little as possible.** `read()` is called at most once per loop iteration, and only when the buffer has been fully consumed. The whole file is never loaded into memory, as required by the subject; the function stops reading as soon as a `\n` is found.
- **Keeping the leftover in place with indexes.** Instead of copying the rest of the buffer into a new "remainder" string after each line (an extra `malloc`, copy and `free` per line), the leftover simply stays in `data` and `read_pos` marks where it starts. This makes the handling of leftovers cheap and simple.
- **Heap-allocated buffer instead of a static array.** The buffer is allocated with `malloc(BUFFER_SIZE)` only when needed and freed at end of file or on error. This means no memory is kept once reading is finished (no leaks reported by valgrind), and very large values such as `BUFFER_SIZE=10000000` do not require a huge array in the binary's static memory.
- **Clean error handling.** Every allocation failure frees what was already allocated. A read error in the middle of a line frees the partial line and returns `NULL` instead of returning incomplete data.
- **Linked list for the bonus.** A list grows only with the fds actually in use. Unlike an array indexed by fd (e.g. `OPEN_MAX` entries), it does not depend on a fixed maximum fd value and uses a single static pointer, as required.
- **Known trade-off.** The line is rebuilt with `gnl_extend` each time a new chunk is appended. With a very small `BUFFER_SIZE` (e.g. `1`) and very long lines, this costs extra copying. It keeps the code short and easy to reason about, and remains correct for every buffer size.

---

## 📚 Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`, `man 2 open`
- [Static variables in C – GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptors – Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html)
- 42 Norm (norminette) documentation
- [Local, global and static variables in C – codequoi](https://www.codequoi.com/en/local-global-static-variables-in-c/)
- [How to read data from a file in C – Educative](https://www.educative.io/answers/how-to-read-data-from-a-file-using-the-fread-function-in-c)
- [Video resource on get_next_line (YouTube)](https://www.youtube.com/watch?v=qsomkTmFQkA)
- [Video resource on get_next_line (YouTube)](https://www.youtube.com/watch?v=xgDSXNOHTIA)

### Use of AI

AI was used as a support tool for the following tasks:

- **Norm fixes:** explaining the `MISALIGNED_VAR_DECL` norminette errors in `get_next_line.c` and `get_next_line.h` and how to align variable declarations with tabs.
- **Documentation:** drafting and structuring this README (layout, algorithm explanation), which was then reviewed and adapted.
- **Testing ideas:** suggestions for edge cases to test (buffer sizes, stdin, files without a trailing newline, memory leak checks).