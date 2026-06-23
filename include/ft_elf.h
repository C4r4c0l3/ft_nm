#ifndef FT_ELF_H
#define FT_ELF_H

#include <elf.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct Node64 s_node_64; 

typedef struct flags {
  int  avFl;
  bool flags;
  bool a;
  bool u;
  bool g;
  bool r;
  bool p;
} nm_flags;

typedef struct nm64 {
  bool        error;
  char        *error_msg;
  const char  *name;
  Elf64_Word  index;
  unsigned int sym_type;
  char        type;
  Elf64_Addr  value;
  bool        section_name;
} ft_nm64;

typedef struct Node64 {
  ft_nm64          *data;
  s_node_64        *prev;
  s_node_64        *next;
}   s_node_64;

typedef struct elf_64 {
  void *map;
  uint64_t idx;
  Elf64_Ehdr *ehdr;
  Elf64_Shdr *shdr;
  Elf64_Phdr *phdr;
  Elf64_Shdr *shdr_strtab;
  const char *shstrtab;
  size_t size;
  bool print_name;
} ft_elf_64;

typedef struct sym_64 {
  Elf64_Sym *sym;  
  Elf64_Sym *dynsym;
  Elf64_Shdr* dynsym_shdr;
  Elf64_Shdr* shdr_sym;
  const char *strtab;
  const char *dynstr;
  Elf64_Shdr *symtab;
  const char *sym_strtab;
} ft_sym_64;


typedef struct Node32 s_node_32; 


typedef struct nm32 {
  bool        error;
  char        *error_msg;
  const char  *name;
  Elf32_Word  index;
  char        type;
  Elf32_Addr  value;
  unsigned int sym_type;
  bool        section_name;
} ft_nm32;

typedef struct Node32 {
  ft_nm32          *data;
  s_node_32        *prev;
  s_node_32        *next;
}   s_node_32;

typedef struct elf_32 {
  void *map;
  uint32_t idx;
  Elf32_Ehdr *ehdr;
  Elf32_Shdr *shdr;
  Elf32_Phdr *phdr;
  Elf32_Shdr *shdr_strtab;
  const char *shstrtab;
  size_t size;
  bool print_name;
} ft_elf_32;

typedef struct sym_32 {
  Elf32_Sym *sym;  
  Elf32_Sym *dynsym;
  Elf32_Shdr* dynsym_shdr;
  Elf32_Shdr* shdr_sym;
  const char *strtab;
  const char *dynstr;
  Elf32_Shdr *symtab;
  const char *sym_strtab;
} ft_sym_32;

//64 related sh
int         ft_elf_open_64(ft_elf_64 *elf, const char *path);
int        ft_read_elf64(ft_elf_64 *elf, const char *path, nm_flags *flags);
int         check_bounds_64(uint64_t off, uint64_t sz, size_t limit);
int         elf64_symbols(Elf64_Sym *sym, Elf64_Shdr *shdr, Elf64_Ehdr *elf_header, const char *str);
void        mergeSort_64(s_node_64 **head_ref, int l, int r, int reverse);
void        swap_nodes_64(s_node_64 **head_ref, s_node_64 *x, s_node_64 *y);
void        delete_node_64(s_node_64 **head_ref, s_node_64 *del);
void        push_64(s_node_64 **head_ref, ft_nm64 *new_data);
void        insert_after_64(s_node_64 *prev_node, ft_nm64 *new_data);
void        append_64(s_node_64 **head_ref, ft_nm64 *new_data);
void        reverse_list_64(s_node_64 **head_ref);
void        display_list_64(s_node_64 **head_ref, nm_flags *flags);
void        delete_list_64(s_node_64 **head_ref, int data);

//32 related
int         ft_elf_open_32(ft_elf_32 *elf, const char *path);
int        ft_read_elf32(ft_elf_32 *elf, const char *path, nm_flags *flags);
int         check_bounds_32(uint32_t off, uint32_t sz, size_t limit);
int         elf32_symbols(Elf32_Sym *sym, Elf32_Shdr *shdr, Elf32_Ehdr *elf_header, const char *str);
void        mergeSort_32(s_node_32 **head_ref, int l, int r, int reverse);
void        swap_nodes_32(s_node_32 **head_ref, s_node_32 *x, s_node_32 *y);
void        delete_node_32(s_node_32 **head_ref, s_node_32 *del);
void        push_32(s_node_32 **head_ref, ft_nm32 *new_data);
void        insert_after_32(s_node_32 *prev_node, ft_nm32 *new_data);
void        append_32(s_node_32 **head_ref, ft_nm32 *new_data);
void        reverse_list_32(s_node_32 **head_ref);
void        display_list_32(s_node_32 **head_ref, nm_flags *flags);
void        delete_list_32(s_node_32 **head_ref, int data);

//utils 
int ft_printf(const char *fmt, ...);
int ft_strcasecmp(const char *s1, const char *s2);
int ft_strcmp(const char *s1, const char *s2);
size_t		ft_strlen(const char *str);
int	ft_strncmp(const char *s1, const char *s2, size_t n);
int ft_strcasecmp_edge_case(const char *s1, const char *s2);

#endif
