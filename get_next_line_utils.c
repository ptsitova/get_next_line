/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:11:35 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/23 18:32:24 by ptsitova      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>

size_t	ft_strlen(const char *s)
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
	const unsigned char newline = '\n';
	char	*mem;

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

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char			*mem;
	const size_t	s_len = ft_strlen(s);
	size_t			length_from_start_pos;
	size_t			length_to_copy;

	length_from_start_pos = 0;
	if (start >= s_len)
	{
		len = 0;
	}
	else
	{
		length_from_start_pos = ft_strlen(&s[start]);
	}
	length_to_copy = len;
	if (length_from_start_pos <= len)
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
