#include "ft_elf.h"

#define ALIGN_32 3
/*
Nm's plugin by default is external :
see the "--plugin name" section in nm's man for 
more information.
The main goal here, is to handle errors as nm would
and not as bfd. 

info about index 0 https://refspecs.linuxbase.org/elf/gabi4+/ch4.sheader.html 

it seems like bfd doesn't check index 0 correctly
so the offset derailing everything
*/
int is_elf_corrupted_32(ft_elf_32 *elf, const char *path)
{
    int flag = 0;

    if (elf->ehdr->e_shnum == 0)
        ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    else if (elf->ehdr->e_shentsize  != sizeof(Elf32_Shdr))
        ft_printf("ft_nm: %s: file format not recognized\n", path);
    else if (!check_bounds_32(elf->ehdr->e_shoff, (uint32_t)elf->ehdr->e_shentsize * elf->ehdr->e_shnum, elf->size))
        ft_printf("ft_nm: %s: file format not recognized\n", path);
    else if (elf->shdr[0].sh_type != SHT_NULL || elf->shdr[0].sh_name || elf->shdr[0].sh_size || elf->shdr[0].sh_addr || elf->shdr[0].sh_offset)
            ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    else if ((elf->ehdr->e_shoff & ALIGN_32) || (elf->ehdr->e_shentsize & ALIGN_32))
        ft_printf("ft_nm: warning: %s has a section extending past end of file\nft_nm: %s: file format not recognized\n", path, path); //paddings
    else if (elf->ehdr->e_shnum > (elf->size - elf->ehdr->e_shoff) / sizeof(Elf32_Shdr)) // too man shnum that it could handle
        ft_printf("ft_nm: %s: file format not recognized\n", path);
    else if (elf->ehdr->e_shoff >= elf->size)
        ft_printf("ft_nm: %s: file format not recognized\n", path);
    else if (elf->ehdr->e_shstrndx >= elf->ehdr->e_shnum) // shstrndx is always last so shstrndx = shnum - 1
        ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    else if (elf->ehdr->e_shstrndx == SHN_UNDEF || elf->ehdr->e_shstrndx >= elf->ehdr->e_shnum)
        ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    else if (elf->ehdr->e_shstrndx != SHN_XINDEX) { //overflow sh index
        flag++; // as mentioned in man elf
        elf->idx = elf->ehdr->e_shstrndx;
        elf->shdr_strtab = &elf->shdr[elf->idx]; 
    }
    else
    {
        flag++;
        elf->idx = elf->shdr[0].sh_link;
        elf->shdr_strtab = &elf->shdr[elf->idx];
    }
    if (flag == 0)
        return (1);
    return (0);
}

int is_strtab_corrupted_32(ft_elf_32 *elf, const char *path)
{
    int flag = 0;

    if (!check_bounds_32(elf->shdr_strtab->sh_offset, elf->shdr_strtab->sh_size, elf->size))
        ft_printf("ft_nm: warning: %s has a section extending past end of file\nft_nm: %s: file format not recognized\n", path, path);
    else if (elf->shdr_strtab->sh_type != SHT_STRTAB)
        ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    //else if (ft_strcmp((elf->shstrtab + elf->shdr_strtab->sh_name), ".shstrtab"))
    //    ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    else if (!elf->shdr_strtab)
        ft_printf("ft_nm: warning: %s has a corrupt string table index - ignoring\nft_nm: %s: no symbols\n", path, path);
    else
        flag++;
    if (flag == 0)
        return (1);
    return (0);
}

int ft_elf_open_32(ft_elf_32 *elf, const char *path)
{
    if(!elf || !path)
        return (-1);
    int fd = open(path, O_RDONLY);
    if (fd == -1)
    {
        ft_printf("ft_nm : '%s': No such file\n", path);
        close(fd);
        free(elf);
        return (-1);
    }
    struct stat size;
    fstat(fd, &size);
    elf->size = size.st_size;
    elf->map = mmap(0, elf->size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    close(fd);
    if (elf->map == MAP_FAILED) { // map failed
        //when map fails, nm fails silently 
        //ft_printf("ft_nm: error: failed to map %s\n", path);
        free(elf);
        return (-1);
    }
    if (elf->size < sizeof(elf->ehdr)){
        ft_printf("ft_nm: error: file too small\n");
        munmap(elf->map, elf->size);
        free(elf);
        return (-1);
    };
    elf->ehdr = (Elf32_Ehdr *)elf->map;
    if (elf->ehdr->e_ident[EI_MAG0] != ELFMAG0 ||
            elf->ehdr->e_ident[EI_MAG1] != ELFMAG1 ||
            elf->ehdr->e_ident[EI_MAG2] != ELFMAG2 ||
            elf->ehdr->e_ident[EI_MAG3] != ELFMAG3)
    {
        ft_printf("ft_nm: %s: file format not recognized\n", path);
        munmap(elf->map, elf->size);
        free(elf);
        return (-1);
    }
    if (elf->ehdr->e_ident[EI_CLASS] != ELFCLASS32) {
        ft_printf("ft_nm: %s: file format not recognized\n", path);
        munmap(elf->map, elf->size);
        free(elf);
        return (-1);
    }
    if ((elf->ehdr->e_ident[EI_DATA] != ELFDATA2LSB) || 
        (elf->ehdr->e_ident[EI_VERSION] != EV_CURRENT)){
        ft_printf("ft_nm: %s: file format not recognized\n", path);
        munmap(elf->map, elf->size);
        free(elf);
        return (-1);
    }
    elf->shdr = (Elf32_Shdr *)(elf->map + elf->ehdr->e_shoff);
    elf->phdr = (Elf32_Phdr *)(elf->map + elf->ehdr->e_phoff);
    if (is_elf_corrupted_32(elf, path)) {
        munmap(elf->map, elf->size);
        free(elf);
        return(-1);}
    const char *shstrtab = elf->map + elf->shdr_strtab->sh_offset;
    elf->shstrtab = shstrtab;
    if (is_strtab_corrupted_32(elf, path)) {
        munmap(elf->map, elf->size);
        free(elf);
        return (-1);
    }
    return (1);
}
