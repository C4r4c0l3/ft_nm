#include <unistd.h>
#include <stdio.h>

int main()
{
	long n = getpagesize();
	printf("%ld\n", n);
	return (0);
}
