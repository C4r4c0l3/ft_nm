/* n_demo.c  -----------------------------------------------------------  */
#include <stdio.h>

/*
   Create our own ELF section that **isn't loaded into memory** (`SHF_ALLOC`
   is *absent*) and isn't a debug, code, or data section.  Any *local*
   symbol that lives here satisfies nm’s rule for the letter ‘n’.

   ─ the empty flag string ""  →  no SHF_ALLOC
   ─ @note                     →  section type SHT_NOTE
   ─ no .globl directive       →  symbol binding stays STB_LOCAL
*/
__asm__(
    ".section .note.my_note,\"\",@note\n"
    ".align 4\n"
    "my_note:\n"
    ".asciz \"hello, nm!\"\n"
    ".size  my_note, . - my_note\n"
    ".previous\n");

/* The C part is irrelevant; it just gives us something to build. */
int main(void)
{
    puts("run-time code that never touches my_note");
    return 0;
}
