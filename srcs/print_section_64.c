#include "ft_elf.h"
#include <ctype.h>


int check_bounds_64(uint64_t off, uint64_t sz, size_t limit)
{
    return off <= limit && sz <= limit - off; 
}

int    detect_section_type_64(long int t, ft_elf_64 *elf, int i, ft_sym_64 *sym, const char *path)
{
    (void) i;
    (void) elf;
    const char *strtabname = elf->shstrtab + elf->shdr_strtab->sh_name;
    const char *section_name = strtabname + elf->shdr[i].sh_name;
    if ((void *)section_name < elf->map || (void *)section_name > elf->map + elf->size){
            ft_printf("ft_nm: %s:  non_null_terminated has a section extending past end of file\n", path);
            ft_printf("ft_nm: %s: file format not recognized\n", path);
            munmap(elf->map, elf->size);
            free(elf);
            free(sym);
            return(1);
    }
    if (elf->shdr[i].sh_name >= elf->shdr_strtab->sh_size ||
        !check_bounds_64(elf->shdr[i].sh_offset, elf->shdr[i].sh_size, elf->size)) {
        ft_printf("ft_nm: %s: invalid string offset ", path);
        if (elf->shdr[i].sh_name >= elf->shdr_strtab->sh_size)
            ft_printf("%d >= %d ", elf->shdr[i].sh_name, elf->shdr_strtab->sh_size);
        ft_printf("for section  `%s'\n", strtabname);
        if (elf->shdr[i].sh_name >= elf->ehdr->e_ehsize ){
            ft_printf("ft_nm: %s: file format not recognized\n", path);
            munmap(elf->map, elf->size);
            free(elf);
            free(sym);
            return(1);
        }
    }
    else if (t == SHT_DYNSYM) {
        sym->dynsym = elf->map +elf->shdr[i].sh_offset;
        sym->dynsym_shdr = &elf->shdr[i];
        sym->dynstr = elf->map + elf->shdr[elf->shdr[i].sh_link].sh_offset;
    }
    else if (t == SHT_SYMTAB){
        sym->sym = elf->map + elf->shdr[i].sh_offset;
        sym->shdr_sym = &elf->shdr[i];
        sym->symtab =  &elf->shdr[elf->shdr[i].sh_link];
        sym->strtab = elf->map + elf->shdr[elf->shdr[i].sh_link].sh_offset;
    }
    /*
        It is better and safer to go from sht_symtab /sht_dynsym to the
        adequate string tables, since both string tables can have similar
        flags (SHT_STRTAB and SHF_ALLOC see gabi41 pdf
    */
    //else if (t == SHT_STRTAB)
    //{
    //    //if (!ft_strcmp((elf->shstrtab + elf->shdr[i].sh_name), ".strtab")) {
    //    //    sym->strtab = elf->map + elf->shdr[i].sh_offset;
    //    //    sym->symtab = &elf->shdr[i];
    //    //}
    //    //if (!ft_strcmp((elf->shstrtab + elf->shdr[i].sh_name), ".dynstr")) {
    //    //    sym->dynstr = elf->map + elf->shdr[i].sh_offset;
    //    //}
    //    //if (!ft_strcmp((elf->shstrtab + elf->shdr[i].sh_name), ".sym_strtab")) {
    //    //    sym->sym_strtab = elf->map + elf->shdr[i].sh_offset;
    //    //}
    //}
    return (0);
}

//CASE WHERE THERE'S NO NAME, AND WHEN THERE'S NO NAME IT SHOULD BE THE SECTION NAME INSTEAD ?

int parse_symbol_64(ft_sym_64 *sym, ft_elf_64 *elf, int i, int entries, s_node_64 **symbols, const char *path)
{
    if (i == 0)
        return (0);
    ft_nm64 *symbol =    (ft_nm64*)malloc(sizeof(ft_nm64));
    const char *shstrtab = elf->map + elf->shdr_strtab->sh_offset;
    const char *name = sym->strtab + sym->sym[i].st_name;
    const char *strtab = shstrtab + sym->symtab->sh_name;    
    const char *shdr_str;
    symbol->value = 0;
    symbol->type = 0;
    symbol->name = NULL;
    symbol->error = NULL;
    symbol->error_msg = NULL;
    symbol->index = 0;
    symbol->section_name = false;
    symbol->sym_type = ELF64_ST_TYPE(sym->sym[i].st_info);
    //if ((void *)name < elf->map || (void *)name > elf->map + elf->size)
    //{
    //        ft_printf("ft_nm: %s: file format not recognized2\n", path);
    //        munmap(elf->map, elf->size);
    //        free(elf);
    //        free(sym);
    //        return(1);
    //}
    if (sym->sym[i].st_shndx < SHN_LORESERVE && sym->sym[i].st_shndx != SHN_UNDEF)
    {
        if (sym->sym[i].st_shndx > elf->ehdr->e_shnum) {
            shdr_str = NULL;
        }
        else 
            shdr_str = shstrtab + elf->shdr[sym->sym[i].st_shndx].sh_name; 
    }
    (void)entries;
    if (sym->sym[i].st_name >= sym->symtab->sh_size)
    {
        symbol->error = true;
        ft_printf("ft_nm: %s: invalid string offset ", path);
        if (sym->sym[i].st_name >= sym->shdr_sym->sh_size)
            ft_printf("%d >= %d ", sym->sym[i].st_name, sym->symtab->sh_size);
        ft_printf("for section  `%s'\n", strtab);
    }
    else
        symbol->name = name;
    symbol->value = sym->sym[i].st_value;
    if (!symbol->error && ft_strlen(name) == 0) {
        symbol->index = sym->sym[i].st_name;
    }
    (void)shstrtab;
    symbol->type = elf64_symbols(&sym->sym[i], elf->shdr, elf->ehdr, shdr_str);
    /*
    GLOBALLY NM HAS TO DEAL WITH ACTUAL ENTRIES  
    (not the ones that do not represent actual sections in the object file)
    EDGE CASE : WE HAVE TO DEAL WITH AN OVERFLOW IN st_shndx 
    */
    
    if (sym->sym[i].st_shndx < SHN_LORESERVE && sym->sym[i].st_shndx != SHN_UNDEF)
    {
        const char *str;
        if (sym->sym[i].st_shndx > elf->ehdr->e_shnum)
            str = NULL;
        else 
            str = shstrtab + elf->shdr[sym->sym[i].st_shndx].sh_name;
        if (!symbol->error && ft_strlen(name) == 0) {
            symbol->name = str;
            symbol->section_name = true;
        }
    }
    append_64(symbols, symbol);
    return (0);
}



int ft_read_elf64(ft_elf_64 *elf, const char *path, nm_flags *flags)
{
    long unsigned int i = 0;

    ft_sym_64 *sym = malloc(sizeof(ft_sym_64));
    s_node_64 *symbols = NULL;
    if (!sym) {
        ft_printf("ft_nm: error: malloc failed\n");
        munmap(elf->map, elf->size);
        free(elf);
        return(1);
    }
    sym->strtab = NULL;
    sym->dynstr = NULL;
    sym->sym_strtab = NULL;
    sym->sym = NULL;
    sym->shdr_sym = NULL;
    for (i = 0; i < elf->ehdr->e_shnum; i++){
        if (detect_section_type_64(elf->shdr[i].sh_type, elf, i, sym, path))
            return (1);
    }
    i = 0;
    if (!sym->strtab || !sym->sym) {
        if (!sym->strtab)
        {
            ft_printf("ft_nm: %s: string table not found\n", path);
            munmap(elf->map, elf->size);
            free(sym);
            free(elf);
            return (1);
        }
    }
    if (!sym->shdr_sym || (sym->shdr_sym->sh_entsize != sizeof(Elf64_Sym)))
    {
        ft_printf("ft_nm: %s: file format not recognized\n", path);
        munmap(elf->map, elf->size);
        free(sym);
        free(elf);
        return (1);
    }

    while(i < (sym->shdr_sym->sh_size / sym->shdr_sym->sh_entsize))
    {
        if(parse_symbol_64(sym, elf, i, (sym->shdr_sym->sh_size / sym->shdr_sym->sh_entsize), &symbols, path))
            return (1);
        i++;
    }
    if (elf->print_name)
        ft_printf("\n%s:\n", path);
    display_list_64(&symbols, flags);
    free(sym);
    munmap(elf->map, elf->size);
    free(elf);
    return (0);
}