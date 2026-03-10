# ft_printf

A C implementation of the standard library's `printf` function. This project provides a custom implementation of the variadic `printf` function for formatted output, suitable for educational purposes and embedded systems where the standard library may not be available.

## Features

### Core Functionality
The basic implementation supports the following format specifiers:

- `%c` - Single character
- `%s` - String
- `%d` / `%i` - Signed integer (decimal)
- `%u` - Unsigned integer (decimal)
- `%x` - Hexadecimal number (lowercase)
- `%X` - Hexadecimal number (uppercase)
- `%p` - Pointer address (hexadecimal)
- `%%` - Literal percent sign

### Bonus Features
The bonus implementation adds advanced formatting capabilities:

- **Width specifier** - Pad output to a minimum width
- **Precision** - Control decimal places and string truncation
- **Flags** - Support for `-`, `0`, `+`, and space flags
- **Multiple flag combinations** - Flexible formatting options

## Building

### Compile the Core Library
```bash
make
```

This creates `libftprintf.a`, a static library containing the core printf implementation.

### Compile with Bonus Features
```bash
make bonus
```

This extends the library with advanced formatting options.

### Clean and Rebuild
```bash
make clean       # Remove object files
make fclean      # Remove object files and library
make re          # Clean and rebuild everything
```

## Usage

### Linking
To use the library in your C programs, compile with the static library:

```bash
gcc -o my_program my_program.c libftprintf.a
```

### Including the Header
```c
#include "includes/ft_printf.h"

int main(void)
{
    ft_printf("Hello, %s!\n", "world");
    ft_printf("Number: %d\n", 42);
    ft_printf("Hex: %x\n", 255);
    return (0);
}
```

## Return Value

The `ft_printf` function returns the total number of characters written to standard output, or `-1` if an error occurs.

## Example Programs

```c
// Basic examples
ft_printf("%c", 'A');                  // Output: A
ft_printf("%s", "Hello");              // Output: Hello
ft_printf("%d", -12345);               // Output: -12345
ft_printf("%u", 4294967295);           // Output: 4294967295
ft_printf("%x", 255);                  // Output: ff
ft_printf("%X", 255);                  // Output: FF
ft_printf("%p", (void *)0x12345);      // Output: 0x12345
ft_printf("%%");                       // Output: %

// With bonus features (width and precision)
ft_printf("%5d", 42);                  // Output:    42
ft_printf("%05d", 42);                 // Output: 00042
ft_printf("%-5d", 42);                 // Output: 42
ft_printf("%.2f", 3.14159);            // Output: 3.14
```

## Project Structure

```
.
├── includes/
│   └── ft_printf.h              # Main header file
├── src/
│   ├── ft_printf.c              # Core printf implementation
│   ├── print_types.c            # Type conversion functions
│   └── print_hexptry.c          # Hex and pointer functions
├── bonus_src/                   # Advanced formatting features
│   ├── ft_printf_bonus.c
│   ├── ft_printf_bonus.h
│   ├── parse_format_bonus.c
│   ├── fmt_str_bonus.c
│   ├── fmt_num_bonus.c
│   ├── fmt_hex_bonus.c
│   └── utils_bonus.c
├── Makefile                     # Build configuration
└── README.md                    # This file
```

## Implementation Notes

- Written in C with strict compilation flags (`-Wall -Wextra -Werror`)
- Uses variadic arguments (`va_list`, `va_start`, `va_end`)
- Handles edge cases like `NULL` pointers, `INT_MAX`, `INT_MIN`, and `UINT_MAX`
- Returns the total number of characters printed for compatibility with standard `printf`

## Compatibility

This implementation aims to match the behavior of the standard C library's `printf` function for the supported format specifiers. Some advanced features (like floating-point precision for `%f`, `%e`, `%g`) are not included in the base version but may be available in extended implementations.

## License

This project is provided as-is for educational and development purposes.

---

*This README was written by Claude, an AI assistant.*
