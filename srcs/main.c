#include <stdio.h>
#include "ft_elf.h"

void    init_flags(nm_flags *flags)
{
    flags->avFl = 0;
    flags->flags = false;
    flags->a = false;
    flags->u = false;
    flags->g = false;
    flags->r = false;
    flags->p = false;
}

void    flags_table(nm_flags *flags)
{
    if (flags->u)
    {
        flags->u = true;
        flags->a = false;
        flags->g = false;
    }
    else if (flags->g)
    {
        flags->g = true;
        flags->a = false;
    }
    if (flags->p)
        flags->r = false;
}

int    parse_flags(char **argv, nm_flags *flags, int argc)
{
    int i = 1;
    int j = 1;

    init_flags(flags);
    while (i < argc)
    {
        if (argv[i][0] == '-') {
            j = 1;
            flags->flags = true;
            while (argv[i][j]) {
                if (argv[i][j] == 'a')
                    flags->a = true;
                else if (argv[i][j] == 'u')
                    flags->u = true;
                else if (argv[i][j] == 'g')
                    flags->g = true;
                else if (argv[i][j] == 'r')
                    flags->r = true;
                else if (argv[i][j] == 'p')
                    flags->p = true;
                else
                    return (argv[i][j]); 
                j++;
            }
            flags->avFl++;
        }
        i++;
    }
    flags_table(flags);
    return (0);
}

int load(ft_elf_64 *elf_64, ft_elf_32 *elf_32, char *file_path, nm_flags *flags, bool name)
{
    int open_elf = 0;
    elf_64 = malloc(sizeof(ft_elf_64));
    if (!elf_64) {
        ft_printf("ft_nm: malloc failed\n");
        return (1);
    }
    if (name)
        elf_64->print_name = true;
    else 
        elf_64->print_name = false;
    open_elf = ft_elf_open_64(elf_64, file_path);
    if (open_elf == -1)
        return (1);
    else if (open_elf == -2) {
        elf_32 = malloc(sizeof(ft_elf_32));
        if(!elf_32){
            ft_printf("ft_nm: malloc failed\n");
            return (1);
        }
        if (name)
            elf_32->print_name = true;
        else
            elf_32->print_name = false;
        if (ft_elf_open_32(elf_32, file_path) == -1)
            return (1);
        return (ft_read_elf32(elf_32, file_path, flags));
    }
    return (ft_read_elf64(elf_64, file_path, flags));
}

int main(int argc, char **argv)
{
    int i = 1;
    int edge_case_flags_av = 0;
    nm_flags flags;
    ft_elf_64 *elf_64 = NULL;
    ft_elf_32 *elf_32 = NULL;
    int error = 0;

    bool name = false;
    if (parse_flags(argv, &flags, argc))
    {
        ft_printf("ft_nm: invalid option -- '%c'\n", parse_flags(argv, &flags, argc));
        ft_printf("Usage: nm [option(s)] [file(s)]\n");
        ft_printf(" List symbols in [file(s)] (a.out by default).\n");
        ft_printf(" The options are:\n");
        ft_printf("  -a,       Display debugger-only symbols\n");
        ft_printf("  -g,       Display only external symbols\n");
        ft_printf("  -p,       Do not sort the symbols\n");
        ft_printf("  -r,       Reverse the sense of the sort\n");
        ft_printf("  -u,       Display only undefined symbols\n");
        return (1);
    }
    (void)argv;
    edge_case_flags_av = argc - flags.avFl;
    if (argc == 1 || (edge_case_flags_av == 1 && flags.flags)) {
        return (load(elf_64, elf_32, "a.out", &flags, name));
    }
    while (i < argc) {
        if (argv[i][0] != '-') {
            if (edge_case_flags_av > 2)
                name = true;
            //    ft_printf("\n%s:\n", argv[i]);
            if(load(elf_64, elf_32, argv[i], &flags, name))
                error++;
        }
        i++;
    }
    if (error != 0)
        return (1);
    return (0);
}