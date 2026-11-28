*This project has been created as part of the 42 curriculum by abouhou.*

# ft_printf

## Description

`ft_printf` is a re-implementation of the C library function `printf()`. The goal is to learn how **variadic functions** work in C (`<stdarg.h>`) and to build a small, well-structured, extensible formatting library.

The project produces a static library, `libftprintf.a`, exposing:

```c
int ft_printf(const char *format, ...);
```

It returns the number of characters printed, like the original.

### Supported conversions

| Specifier | Output                                         |
|-----------|------------------------------------------------|
| `%c`      | a single character                             |
| `%s`      | a string (`(null)` if the pointer is `NULL`)   |
| `%p`      | a `void *` in hexadecimal, prefixed with `0x` (`(nil)` if `NULL`) |
| `%d`      | a signed decimal integer                       |
| `%i`      | a signed integer in base 10                    |
| `%u`      | an unsigned decimal integer                    |
| `%x`      | an unsigned integer in lowercase hexadecimal   |
| `%X`      | an unsigned integer in uppercase hexadecimal   |
| `%%`      | a percent sign                                 |

### Project structure

| File            | Role                                                         |
|-----------------|--------------------------------------------------------------|
| `ft_printf.c`   | Format string parsing and dispatch (`ft_printf`, `print`, `process`) |
| `ft_putchar.c`  | Writes one character                                         |
| `ft_putstr.c`   | Writes a string, handles `NULL`                              |
| `ft_putnbr.c`   | Writes a signed `int` in base 10 (`%d`, `%i`)                |
| `ft_unsigned.c` | Writes an `unsigned int` in base 10 (`%u`)                   |
| `ft_puthex.c`   | Writes an unsigned number in base 16 (`%x`, `%X`, `%p`)      |
| `ft_putptr.c`   | Writes a pointer (`%p`)                                      |
| `ft_printf.h`   | Prototypes and includes                                      |
| `Makefile`      | Builds `libftprintf.a` with `ar`                             |

### Behavior on edge cases

- `%s` with a `NULL` pointer prints `(null)`.
- `%p` with a `NULL` pointer prints `(nil)` (this matches glibc on Linux; macOS prints `0x0`).
- `%d` and `%i` handle `INT_MIN` correctly.
- `%x`, `%X` and `%u` treat their argument as `unsigned int`, so negative values wrap like in the original (`-1` gives `ffffffff`).
- An unknown specifier such as `%k` is printed literally (`%k`), like glibc does.
- A lone `%` at the end of the format string returns `-1`, like glibc. A `NULL` format also returns `-1`.
- As required by the subject, the buffer management of the original `printf()` is **not** implemented. Write errors are not handled beyond what is described above.

## Instructions

### Compilation

The library is built with `cc -Wall -Wextra -Werror` and archived with `ar`:

```sh
make        # builds libftprintf.a at the root of the repository
make clean  # removes object files
make fclean # removes object files and libftprintf.a
make re     # fclean + all
```

### Usage

Include the header and link against the library:

```c
#include "ft_printf.h"

int main(void)
{
	int	n;

	n = ft_printf("Hello %s, you are %d years old. Hex: %x\n", "world", 42, 255);
	ft_printf("%d characters were printed\n", n);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c libftptinf.a -o main
./main
```

### Testing

Compare your output **and your return value** against the real `printf` for every conversion, including edge cases (`0`, `INT_MIN`, `UINT_MAX`, `NULL` string, `NULL` pointer, `%c` with `'\0'`, `%%`). When testing invalid specifiers, compile the test file with `-Wno-format`, since GCC rejects them under `-Werror`. Running the tests with `-fsanitize=address` helps catch out-of-bounds reads.

## Algorithm and data structure

### Overall design: a dispatcher over the format string

`ft_printf` walks the format string once, character by character:

1. A normal character is written immediately.
2. On a `%`, the following character is the **specifier**, and a dispatcher (`print`) calls the matching helper, which fetches its argument with `va_arg` and prints it.
3. Every helper returns the number of characters it wrote, and these are summed into the return value.

**Why this design:** it keeps parsing and printing separate. Adding a conversion means adding one helper and one line in the dispatcher, which is what the subject means by "well-structured and extensible code". The dispatcher is a simple chain of `if` statements: with only nine specifiers, this is clearer than a lookup table of function pointers, and it needs no extra data structure.

### Number printing: recursion, no buffer

Numbers (`ft_putnbr`, `ft_unsigned`, `ft_puthex`) are printed with the same recursive pattern:

```
print(n):
    if n >= base:
        print(n / base)        # print the more significant digits first
    write(digit(n % base))
```

Digits naturally come out least significant first when using `% base`, so recursion reverses them for free: the deepest call prints the first digit.

**Why recursion instead of a buffer:**

- The subject forbids buffer management, and recursion needs **no `malloc`, no array and no reversal step**, so there is nothing to free and no leak is possible.
- Depth is tiny and bounded: at most 10 calls for a 32-bit decimal, 16 for a 64-bit hexadecimal number.
- Each call returns the number of characters printed, so the total count falls out of the recursion (`count of the recursive call + 1`).

**Trade-off:** each character is a separate `write` system call, which is slower than writing a whole buffer at once. This is accepted because the subject explicitly asks not to reimplement the buffering of the original `printf()`.

### Specific choices

- **`ft_putnbr` widens to `long`** before negating, because `-INT_MIN` overflows an `int`. This makes `INT_MIN` work without special-casing.
- **`ft_puthex` takes `unsigned long`** so that a 64-bit pointer is never truncated. For `%x`/`%X` the argument is read as `unsigned int` and widened safely. The `'p'` specifier selects the lowercase digit set.
- **Digit sets are passed as strings** (`"0123456789abcdef"` / `"0123456789ABCDEF"`), so a single recursive function serves `%x`, `%X` and `%p`.
- **`ft_putstr` computes the length once** and issues a single `write` for the whole string instead of one per character.

## Resources

### References

- `man 3 printf`: behavior of the function being recreated, including return values.
- `man 3 stdarg`: `va_start`, `va_arg`, `va_end`, `va_copy`.
- `man 2 write`: the only output primitive allowed.
- The GNU C Library manual, sections on formatted output and variadic functions.
- The 42 Norm and the `ft_printf` subject (version 12.1).
- (https://refspecs.linuxfoundation.org/elf/x86_64-SysV-psABI.pdf): helped to understand system v abi
- (https://www.geeksforgeeks.org/c/variadic-functions-in-c/):  helped understand variadic function

### Use of AI

AI chat bots was used as a **review and testing assistant** after the code was written by me. it was used for:

- **Code review:** reading each source file and pointing out bugs and risks, such as an uninitialized `count` in `ft_hex`, `%x` reading the wrong `va_arg` type, passing `va_list` by value, the wrong function called in a recursion, and a possible out-of-bounds read on a trailing `%`.
- **Norm checks:** flagging style issues such as `return(` without a space and inconsistent tab alignment in declarations.
- **Test material:** suggesting test cases compared against the real `printf`, and a technique for forcing `write` to fail partway through to check error propagation.
- **Edge-case behavior:** explaining how glibc handles unknown specifiers and a trailing `%`, so that mine could match.

I reviewed and understood every change before applying it, and tested the result against the original `printf`.
