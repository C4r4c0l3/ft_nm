# ft_nm

A from-scratch reimplementation of the Unix `nm` utility, written in C.

`ft_nm` reads a binary, walks through its internal structure, collects every
symbol it can find, figures out what kind of symbol each one is, and prints them
out — exactly the way GNU `nm` (from binutils) does, warnings and error messages
included.

To understand what that actually means, it helps to start one level up: from the
file format `nm` reads.

---

## 1. The big picture: what is an ELF file?

When you compile a program on Linux, the compiler and linker don't just produce
"a binary". They produce an **ELF file** — *Executable and Linkable Format*. ELF
is the standard container used on Linux (and most Unix-like systems) for:

- **executables** (the programs you run, like `/bin/ls`),
- **relocatable object files** (the `.o` files produced before linking),
- **shared libraries** (`.so` files),
- and **core dumps**.

An ELF file is not a flat blob of machine code. It is a structured document with
a strict layout. The operating system, the linker, and tools like `nm` all rely
on that layout to make sense of the bytes. At a high level, an ELF file is made
of four kinds of regions:

```
+--------------------------+
|  ELF Header              |  -> "table of contents": where everything lives
+--------------------------+
|  Program Header Table    |  -> how to load the file into memory (runtime view)
+--------------------------+
|  ... Sections ...        |  -> the actual content: code, data, symbols, strings
|   .text  .data  .bss     |
|   .symtab  .strtab  ...   |
+--------------------------+
|  Section Header Table    |  -> describes each section (linker/tool view)
+--------------------------+
```

The two views matter:

- The **program header table** describes *segments* — the runtime view used to
  load and execute the file.
- The **section header table** describes *sections* — the static, link-time view
  used by tools that inspect the file.

`nm` lives entirely in the section view. It never runs the program; it only
reads it.

### 32-bit vs 64-bit

ELF comes in two width classes, `ELFCLASS32` and `ELFCLASS64`. The structures
are identical in spirit but differ in the size of addresses and offsets. Because
of this, `ft_nm` carries two parallel implementations — every core file has a
`_64` and a `_32` variant (`open_64.c` / `open_32.c`, `type_64.c` / `type_32.c`,
and so on). The class byte in the ELF header (`e_ident[EI_CLASS]`) decides which
path a given file takes.

---

## 2. Sections and the object file

A **section** is a named, contiguous chunk of the file with a specific purpose.
The ones that matter most here are:

| Section      | Purpose                                                        |
|--------------|----------------------------------------------------------------|
| `.text`      | Executable machine code (functions).                           |
| `.data`      | Initialized global/static variables.                           |
| `.bss`       | Uninitialized global/static variables (takes no file space).   |
| `.rodata`    | Read-only data (constants, string literals).                   |
| `.symtab`    | The **symbol table** — the heart of what `nm` reads.           |
| `.strtab`    | The string table holding the *names* of symbols.               |
| `.shstrtab`  | The string table holding the *names of sections*.              |
| `.dynsym` / `.dynstr` | The dynamic symbol table / its strings (for shared objects). |

Every section is described by an entry in the **section header table**
(`Elf64_Shdr` / `Elf32_Shdr`). Each entry records the section's type, flags,
file offset, size, and — crucially — an *offset into a string table* for its
name (sections don't store their names inline; they store an index).

This indirection (an index into a string table) is a recurring theme in ELF and
a recurring source of corruption checks in this project.

### Why "object file"?

Before linking, your code becomes a **relocatable object file**: machine code
plus a description of all the names it *defines* and all the names it *needs*
from elsewhere. Those names are **symbols**. The linker's job is to match every
"needed" symbol against a "defined" symbol across all object files and
libraries. `nm` is the tool that lets you *see* that bookkeeping.

---

## 3. Symbols: the thing `nm` is really about

A **symbol** is a name attached to an address (or to nothing yet). Each entry in
the symbol table (`Elf64_Sym` / `Elf32_Sym`) carries:

- `st_name`  — an offset into `.strtab` giving the symbol's textual name,
- `st_value` — its address/value,
- `st_info`  — packed **binding** and **type**,
- `st_shndx` — the index of the section the symbol belongs to (or a special
  value like `SHN_UNDEF`, `SHN_ABS`, `SHN_COMMON`).

Two properties drive almost all of `nm`'s output:

**Binding** — *who can see this symbol?*
- `STB_LOCAL`  → visible only inside this object file.
- `STB_GLOBAL` → visible to other object files (an external symbol).
- `STB_WEAK`   → like global, but can be silently overridden.
- `STB_GNU_UNIQUE` → a GNU extension guaranteeing a single instance.

**Type** — *what is this symbol?*
- `STT_FUNC`   → a function.
- `STT_OBJECT` → a data object (a variable).
- `STT_SECTION`, `STT_FILE`, `STT_GNU_IFUNC` (indirect functions), etc.

### From symbol to `nm` letter

The single most important piece of this project is translating each symbol into
the **one-character type code** that `nm` prints. That logic lives in
`type_64.c` / `type_32.c`. The rules combine the symbol's binding, its type, the
section it points to, and that section's flags:

| Letter | Meaning                                                              |
|--------|---------------------------------------------------------------------|
| `T`    | In `.text` — a defined function / code.                             |
| `D`    | In `.data` — initialized, writable data.                            |
| `B`    | In `.bss` — uninitialized data.                                     |
| `R`    | Read-only data (`.rodata`).                                         |
| `U`    | Undefined — referenced here, defined elsewhere.                     |
| `A`    | An absolute value; not affected by relocation.                      |
| `C`    | Common symbol (uninitialized, not yet placed).                      |
| `W`/`w`| Weak symbol (with/without a default; `v`/`V` for weak objects).     |
| `i`    | An indirect function (`STT_GNU_IFUNC`).                             |
| `u`    | A unique global symbol (`STB_GNU_UNIQUE`).                          |
| `N`/`n`| Debug / note / non-allocated informational symbol.                  |
| `?`    | Type could not be determined.                                       |

And the golden rule that ties binding to case:

> **Uppercase = global, lowercase = local.**
> A local symbol's letter is simply its global letter shifted by 32 in ASCII
> (`T` → `t`, `D` → `d`, ...).

You can see this exact shift at the end of the classifier:

```78:79:srcs/type_64.c
    if (bind == STB_LOCAL && ch != '?' && ch != 'N' && ch != 'n')
        ch += 32;
```

Determining flags like `T`/`B`/`R`/`D` is done with **bitwise AND** against the
section flags (`SHF_WRITE`, `SHF_EXECINSTR`, `SHF_ALLOC`, `SHF_TLS`), because ELF
section flags are bit masks that can be combined.

---

## 4. How `ft_nm` puts it together

The end-to-end flow, mirroring the source layout:

1. **Parse the command line** (`main.c`)
   Read flags (`-a -g -u -r -p`), collect the file arguments, and default to
   `a.out` when none is given — just like real `nm`.

2. **Open and map the file** (`open_64.c` / `open_32.c`)
   The file is `mmap`-ed into memory read-only, so the whole binary can be
   treated as one addressable buffer. The ELF magic (`0x7f 'E' 'L' 'F'`) and
   class byte are checked first; the class decides 64-bit vs 32-bit. A long
   series of **corruption checks** then validate the header, the section header
   table offset/size, and the string-table index — reproducing GNU `nm`'s exact
   warnings (`"file format not recognized"`, `"has a corrupt string table
   index"`, `"section extending past end of file"`, ...).

3. **Locate the symbol & string tables** (`print_section_64.c` / `_32.c`)
   Walk the section headers, find `.symtab` (or `.dynsym`) and the matching
   string table it links to via `sh_link`. Going *from* the symbol table *to*
   its string table (rather than guessing by name) is the safe, spec-correct
   way to pair them.

4. **Build the symbol list**
   Each symbol entry is parsed into an internal `ft_nm64` / `ft_nm32` record
   (name, value, computed type letter, ...) and appended to a doubly linked
   list. Symbols with empty names fall back to their section name where
   appropriate.

5. **Sort** (`merge-sort_64.c` / `_32.c`)
   By default, symbols are sorted alphabetically by name, **case-insensitively**,
   with leading `_`, `(`, and `.` skipped — matching `nm`'s collation quirks.
   Ties are broken by value and by an exact (case-sensitive) comparison. A
   custom **merge sort** over the linked list handles this, with a dedicated
   reverse variant for `-r`.

6. **Filter & print** (`display_list_*` in `utils_64.c` / `_32.c`)
   Apply the active flags, format the address as a zero-padded hex value (blank
   for undefined symbols), then the type letter, then the name.

---

## 5. Supported options

These behave as in GNU `nm`:

| Flag | Effect                                                  |
|------|---------------------------------------------------------|
| `-a` | Display all symbols, including debugger-only ones.      |
| `-g` | Display only external (global) symbols.                 |
| `-u` | Display only undefined symbols.                         |
| `-r` | Reverse the sort order.                                 |
| `-p` | Do not sort — print in symbol-table order.              |

Flags can be combined (`-ar`, `-g -u`, ...). An unknown option triggers the same
usage message `nm` prints.

---

## 6. Build & run

```bash
make            # builds the ./ft_nm binary
./ft_nm                      # inspects ./a.out by default
./ft_nm /bin/ls              # a 64-bit executable
./ft_nm -g -r build/main.o   # global symbols, reverse-sorted
./ft_nm file1.o file2.o      # multiple files (names are printed as headers)
```

Other Makefile targets:

```bash
make clean      # remove the build/ directory (object files)
make fclean     # remove build artifacts and the ft_nm binary
make re         # fclean + all
```

The project builds with `-Wall -Wextra -Werror` and depends only on the C
standard library and the system `<elf.h>`.

---

## 7. Project layout

```
ft_nm/
├── Makefile
├── include/
│   └── ft_elf.h            # all structs (ELF wrappers, symbol records, flags) + prototypes
└── srcs/
    ├── main.c              # argument parsing, file dispatch, class detection
    ├── open_64.c   / open_32.c            # mmap + header validation + corruption checks
    ├── print_section_64.c / _32.c         # locate symtab/strtab, build symbol list
    ├── type_64.c   / type_32.c            # symbol -> nm type letter
    ├── merge-sort_64.c / merge-sort_32.c  # name-aware merge sort (+ reverse)
    ├── utils_64.c  / utils_32.c           # linked list, hex output, display
    ├── ft_strcasecmp.c                    # case-insensitive / edge-case comparisons
    └── ft_printf.c                        # minimal printf
```

The `_64` / `_32` split runs through the whole codebase so that both ELF classes
are handled with the correct structure sizes.

---

## 8. Notes & edge cases

A large part of this project is *not* the happy path — it's matching GNU `nm`'s
behaviour on malformed and unusual inputs:

- corrupt or out-of-range section header / string table indices,
- string offsets pointing past the end of the file,
- overflowing section indices (`SHN_XINDEX`),
- weak symbols, unique globals, and IFUNC indirect functions,
- non-allocated `.debug_*`, `.note.*`, `.comment`, and `.stab` sections,
- symbols with empty names falling back to section names.

The goal throughout is byte-for-byte parity with the real tool — same output,
same warnings, same exit status.
