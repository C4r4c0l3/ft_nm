/* main.c – makes two undefined references */
#include <stdio.h>
extern int  answer;        /* variable */
extern void greet(void);   /* function  */
int main(void) {
    printf("answer=%d\n", answer);
    greet();
}
