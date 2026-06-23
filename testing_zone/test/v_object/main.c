/* main.c: just prints the value chosen at link‑time */
#include <stdio.h>
extern int foo;
int main(void) { printf("foo = %d\n", foo); }

