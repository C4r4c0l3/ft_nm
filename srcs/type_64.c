#include "ft_elf.h"
#include <stdbool.h>

// the symbol’s name gives the name of the source
// [type A] file associated with the object file. A file symbol has S T B _ L O C A L
//binding, its section index is S H N _ A B S, (see gABI man)
// Making sense out of edge cases : https://github.com/lattera/glibc/blob/master/elf/elf.h 
// Finding patterns along the way what a life 
// STB_GNU_UNIQUE: https://man7.org/linux/man-pages/man3/dladdr.3.html
// STT_GNU_IFUNC : https://jasoncc.github.io/gnu_gcc_glibc/gnu-ifunc.html
// B T R -> simply check man ELF as it is related to .bss .text .rodata  and .data= check is made through the usage of AND bitwise operation.
// about non-POSIX types mentioned by nm's man : https://stackoverflow.com/questions/74223884/linux-nm-command-g-g-p-and-s-s-symbols-types
int elf64_symbols(Elf64_Sym   *sym,
                          Elf64_Shdr  *shdr,
                           Elf64_Ehdr  *ehdr,
                            const char    *name)
{
    char ch = '?';

    const unsigned int bind = ELF64_ST_BIND(sym->st_info);
    const unsigned int stype = ELF64_ST_TYPE(sym->st_info);
    const uint16_t     shndx = sym->st_shndx;
    if (shndx < ehdr->e_shnum)
    {
        int read_only   = !(shdr[shndx].sh_flags & SHF_WRITE);
        int not_exec    = !(shdr[shndx].sh_flags & SHF_EXECINSTR);
        int not_loaded  = !(shdr[shndx].sh_flags & SHF_ALLOC);
        if (read_only && not_exec && not_loaded)
            ch = 'n';
        else if (!ft_strcmp(name, ".comment"))
            ch = 'n';
        else if (!ft_strncmp(name, ".note.", 6) && !(shdr[shndx].sh_flags & SHF_ALLOC))
            ch = 'n';
     /* 
        printf(" sh_flags = %ld", shdr[shndx].sh_flags);
        printf(" stt = %d", stype);
        printf(" bind = %d ", bind);
        printf(" sh_type = %d", shdr[shndx].sh_type); */
    }
    /* --- 1. Bind / special symbol handling ------------------------------ */
    if (bind == STB_GNU_UNIQUE)               ch = 'u';
    else if (stype == STT_GNU_IFUNC)          ch = 'i';
    else if (bind == STB_WEAK) {
        if (stype == STT_OBJECT)              ch = (shndx == SHN_UNDEF) ? 'v' : 'V';
        else                                  ch = (shndx == SHN_UNDEF) ? 'w' : 'W';
    }
    else if (shndx == SHN_UNDEF)              ch = 'U';
    else if (shndx == SHN_ABS)                ch = 'A';
    else if (shndx == SHN_COMMON)             ch = 'C';
    else if (ch == 'n' && stype == STT_FUNC)  ch = 'N';
    else if (shndx < ehdr->e_shnum) {
        const Elf64_Shdr *sec   = &shdr[shndx];
        const unsigned int flags = sec->sh_flags;

        if (sec->sh_type == SHT_NOBITS)                ch = 'B';
        else if (flags & SHF_EXECINSTR)                ch = 'T';
        else if (flags & SHF_TLS)                      ch = 'D'; //
        else if (flags & SHF_WRITE)                    ch = 'D';
        else if (sec->sh_type == SHT_NOTE && (!(flags)) && (bind == STT_SECTION || bind == STT_NOTYPE))             ch = 'n';
        else if (name && ((!ft_strncmp(name, ".debug_", 7) || 
            !ft_strncmp(name, ".zdebug_", 8) ||
                !ft_strcmp (name,  ".stab")      ||
                    !ft_strcmp (name,  ".stabstr"))) &&
                        !(shdr[shndx].sh_flags & SHF_ALLOC))
        {
            ch = 'N';
        }
        else if (ch != 'n')
            ch = 'R';
    }
    //AND op on SHF because SHF's values are based on bitwise op so they can be stacked : 
          //https://github.com/lattera/glibc/blob/master/elf/elf.h
    //BONUS



    /* --- 3. Local vs global -------------------------------------------- */
    if (bind == STB_LOCAL && ch != '?' && ch != 'N' && ch != 'n')
        ch += 32;

    return ch;
}


