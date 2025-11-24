/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:11:35 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/24 13:40:36 by ptsitova      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stddef.h>
#include <stdlib.h>

// char *free_and_return(char *ret, void *p1, void *p2, void *p3)
// {
// 	if (p1)
// 		free(p1);
// 	if (p2)
// 		free(p2);
// 	if (p3)
// 		free(p3);
// 	return (ret);
// }

size_t	len(const char *s)
{
	int	length;

	length = 0;
	if (s == NULL)
	{
		return (length);
	}
	while (s[length] != 0)
	{
		length++;
	}
	return (length);
}

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	int		i;
	char	*mem_s;
	char	*mem_d;

	i = 0;
	mem_d = (char *)dest;
	mem_s = (char *)src;
	while (n > 0)
	{
		mem_d[i] = mem_s[i];
		n--;
		i++;
	}
	return (dest);
}

char	*find_newline(const char *s)
{
	const unsigned char	newline = '\n';
	char				*mem;

	if (s == NULL)
	{
		return (NULL);
	}
	mem = (char *)s;
	if (s[0] == 0)
	{
		return (NULL);
	}
	while (*mem)
	{
		if (*mem == newline)
		{
			return (mem);
		}
		mem++;
	}
	return (NULL);
}

char	*join(char *next_l, char const *str, int length_str)
{
	const size_t	length_next_l = len(next_l);
	char			*mem;

	mem = malloc(length_next_l + length_str + 1);
	if (mem == NULL)
	{
		return (NULL);
	}
	if (next_l != NULL)
	{
		ft_memcpy(mem, next_l, length_next_l);
	}
	ft_memcpy(&mem[length_next_l], str, length_str);
	mem[length_next_l + length_str] = '\0';
	free(next_l);
	return (mem);
}

char	*find_str(char const *s, unsigned int start, size_t length)
{
	char			*mem;
	const size_t	s_len = len(s);
	size_t			length_from_start_pos;
	size_t			length_to_copy;

	length_from_start_pos = 0;
	if (start >= s_len)
	{
		length = 0;
	}
	else
	{
		length_from_start_pos = len(&s[start]);
	}
	length_to_copy = length;
	if (length_from_start_pos <= length)
	{
		length_to_copy = length_from_start_pos;
	}
	mem = malloc(length_to_copy + 1);
	if (mem == NULL)
		return (NULL);
	ft_memcpy(mem, &s[start], length_to_copy);
	mem[length_to_copy] = '\0';
	return (mem);
}
