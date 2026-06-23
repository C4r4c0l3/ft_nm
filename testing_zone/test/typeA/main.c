/*  abs_symbol.c  */

/*
 * Create a global absolute symbol called  MY_CONST  whose value
 * is the 64-bit constant 0x1234_5678_9ABC_DEF0.
 *
 * The trick is a tiny inline-assembly blob that does nothing but
 * emit:
 *      .globl  MY_CONST
 *      .equ    MY_CONST, 0x123456789ABCDEF0
 *
 * Because the assembler sees .equ with a plain number, it sets
 *  st_shndx = SHN_ABS  and  st_value = 0x123456789ABCDEF0.
 */
asm(
    ".globl MY_CONST           \n"
    ".equ   MY_CONST, 0x123456789ABCDEF0 \n"
);

/* Dummy code so the file is valid C */
int main(void)
{
    return 0;
}

