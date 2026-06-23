#include "ft_elf.h"

size_t		ft_strlen(const char *str)
{
	unsigned int i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	unsigned int i;

	i = 0;
	if (n == 0)
		return (0);
	while (s1[i] && s2[i] && s1[i] == s2[i] && i < n - 1)
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

int ft_strcmp(const char *s1, const char *s2)
{
	int i = 0;

	while((s1[i] == s2[i]) && s1[i] && s2[i])
		i++;
	return (s1[i]-s2[i]);
}

//I M
int to_lower(char c)
{
	if (c >= 'A' && c <= 'Z')
		return (c + 32);
	else if (!(c >= 'a' && c <= 'z') && !(c >= '0' && c <= '9') && c != '\0')
		return (-1);
    else
        return (c);
}

int ft_strcasecmp(const char *s1, const char *s2)
{
    int result = 0;
    const unsigned char *p1 = (const unsigned char *) s1;
    const unsigned char *p2 = (const unsigned char *) s2;
    if (p1 == p2)
        return 0;
    //while ((result = to_lower(*p1) - to_lower(*p2++)) == 0)
    while (result == 0)
	{
		while (to_lower(*p1) == -1)
			p1++;
		while (to_lower(*p2) == -1)
			p2++;
		result = to_lower(*p1) - to_lower(*p2++);
        if (*p1++ == '\0')
            break;
    }
    return result;
}

int ft_strcasecmp_edge_case(const char *s1, const char *s2)
{
    int result = 0;
    const unsigned char *p1 = (const unsigned char *) s1;
    const unsigned char *p2 = (const unsigned char *) s2;
    if (p1 == p2)
        return 0;
    while ((result = to_lower(*p1) - to_lower(*p2++)) == 0)
	{
        if (*p1++ == '\0')
            break;
    }
    return result;
}