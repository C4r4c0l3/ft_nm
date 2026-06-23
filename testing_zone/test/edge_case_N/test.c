/*
 *IN THIS PROGRAM, WE
 * ARE STILL IN .NOTE.MYINFO ACCORDING TO THE COMPILER
 * SO MAIN WILL BE THERE SINCE WE DIDN'T JUMP TO .TEXT
 */
/* n_note.c */
asm(
  ".section .note.myinfo,\"\",@note\n"
  ".balign 4\n"
  ".long 4,4,1\n"      /* header: namesz, descsz, type */
  ".asciz \"MYID\"\n"  /* owner name (NUL-terminated)   */
  ".long 0\n"          /* descriptor (dummy)            */
  ".text\n"
);

int main(void) { return 0; }
