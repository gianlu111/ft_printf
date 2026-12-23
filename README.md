*This project has been created as part of the 42 curriculum by gprovenz.*

# ft_printf

## Description

`ft_printf` is a custom C implementation of the standard libc `printf()` function, compiled as a static library (`libftprintf.a`).

The goal of this project is to learn how variadic functions work in C (`<stdarg.h>`) and to design a clean, modular, and extensible codebase that reproduces `printf()`'s output and return value without implementing its internal buffering mechanism.

### Supported Conversions

| Specifier | Description |
| :--- | :--- |
| `%c` | Prints a single character (`int` promoted from `char`) |
| `%s` | Prints a null-terminated string (prints `(null)` if `NULL`) |
| `%p` | Prints a `void *` pointer in lowercase hexadecimal prefixed with `0x` (prints `(nil)` if `NULL`) |
| `%d` | Prints a signed decimal (base 10) integer |
| `%i` | Prints a signed integer in base 10 |
| `%u` | Prints an unsigned decimal (base 10) integer |
| `%x` | Prints a number in lowercase hexadecimal (base 16) |
| `%X` | Prints a number in uppercase hexadecimal (base 16) |
| `%%` | Prints a literal percent sign (`%`) |

### Project Structure

```text
.
├── Makefile
├── ft_printf.h
└── src/
    ├── ft_printf.c             # Entry point, format loop, specifier dispatch
    ├── ft_printf_nbr_utils.c   # Signed, unsigned, hex, and pointer printers
    └── ft_printf_text_utils.c  # Character and string printers
```

## Instructions

### Compilation

Clone the repository and run `make` at the root directory:

```bash
make
```

This compiles all source files with `cc -Wall -Wextra -Werror` and creates `libftprintf.a` using `ar rcs`.

### Available Makefile Rules

| Rule | Description |
| :--- | :--- |
| `make` / `make all` | Builds `libftprintf.a` |
| `make clean` | Removes object files (`.o`) |
| `make fclean` | Removes object files and `libftprintf.a` |
| `make re` | Runs `fclean` followed by `all` |

### Usage

Include `ft_printf.h` in your C source file and link against `libftprintf.a`:

```c
#include "ft_printf.h"

int main(void)
{
    int count;

    count = ft_printf("Hello, %s! Number: %d, Hex: %x, Ptr: %p\n",
            "42", -42, 255, (void *)0x2a);
    ft_printf("Characters printed: %d\n", count);
    return (0);
}
```

Compile your program with:

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o program
./program
```

## Algorithm and Data Structures

### Data Structure Choices

This implementation intentionally avoids complex custom data structures and dynamic heap allocation (`malloc`/`free`):

- **`va_list` passed by pointer (`va_list *args`)**: `va_start` initializes the variadic state in `ft_printf`, and its address is passed to `ft_handle_format` and `ft_parse_specifier`. Passing a pointer guarantees that every `va_arg` call advances the same argument cursor across function boundaries reliably across platforms and calling conventions.
- **No output buffer**: Per the project requirements, bytes are written directly to file descriptor `1` using `write(1, ...)`. This eliminates buffer management complexity and guarantees zero heap memory leaks.
- **Constant base lookup string**: Hexadecimal conversion selects between `"0123456789abcdef"` and `"0123456789ABCDEF"` based on a `bool caps` parameter, avoiding separate duplicated functions for `%x` and `%X`.

### Algorithm Overview

1. **Null-format guard**: `ft_printf` checks `if (!format)` and returns `-1` immediately to match libc behavior safely without dereferencing a null pointer.
2. **Single-pass linear scan (`ft_handle_format`)**: The format string is traversed once character by character in `O(n)` time with respect to format length:
   - Regular characters are written directly to `stdout` and increment `char_count`.
   - When `'%'` is followed by a non-null character, the next character is passed to `ft_parse_specifier`, which fetches the matching variadic argument and returns the number of characters written.
   - A lone trailing `'%'` at the end of the string is skipped so the loop never reads past the null terminator.
3. **Recursive numeric formatting (`ft_putunbr`, `ft_puthex`)**:
   - Numbers are printed most-significant digit first using recursion (`n / base` before emitting `n % base`).
   - This avoids allocating a temporary array or performing a second pass to reverse digits.
   - Stack depth is strictly bounded: at most 10 calls for 32-bit `unsigned int` in base 10, and at most 16 calls for 64-bit `unsigned long` in base 16.
4. **Overflow-safe signed integers (`ft_putnbr`)**: Negative `int` values print `'-'` and negate after widening to `long` (`-(long)n`) before calling `ft_putunbr`, preventing signed integer overflow on `INT_MIN` (`-2147483648`).
5. **Edge-case conventions**:
   - `ft_putstr` prints `"(null)"` (6 bytes) when given a `NULL` string pointer.
   - `ft_putptr` prints `"(nil)"` (5 bytes) when given a `NULL` pointer, and otherwise prints `"0x"` followed by the address formatted via `ft_puthex((unsigned long)ptr, 0)`. This matches glibc `printf` output on Linux.

### Trade-offs

- **Unbuffered `write` calls vs. throughput**: Calling `write` per character or digit is slightly slower than buffered I/O for very large strings, but strictly honors the subject rule prohibiting `printf()` buffer management and keeps the code compact and easy to audit.
- **Modularity vs. bonus extensibility**: Splitting text utilities, numeric utilities, and parsing dispatch into separate files keeps each function short, Norm-compliant, and easy to extend with flags/width/precision parsing in the future.

## Resources

### Documentation & References

- `man 3 printf` — POSIX/Linux manual page for `printf` conversions and behavior.
- `man 3 stdarg` — Manual page covering `va_start`, `va_arg`, `va_copy`, and `va_end`.
- `man 2 write` — Manual page for the `write` system call.
- [cppreference: Variadic functions in C](https://en.cppreference.com/w/c/variadic)
- [cppreference: `printf` family](https://en.cppreference.com/w/c/io/fprintf)

### AI Usage

AI assistance was used for the following tasks:

- **Documentation**: Drafting the structure and content of this `README.md` file based on the actual codebase and subject requirements.
