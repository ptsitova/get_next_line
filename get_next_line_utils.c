/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:11:35 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/18 12:57:07 by ptsitova      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>

size_t	ft_strlen(const char *s)
{
	int	length;

	length = 0;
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

char	*ft_strdup(const char *s)
{
	char			*mem;
	const size_t	len = ft_strlen(s);

	mem = malloc(len + 1);
	if (mem == NULL)
	{
		return (NULL);
	}
	ft_memcpy(mem, s, len);
	mem[len] = '\0';
	return (mem);
}

char	*ft_strchr(const char *s, int c)
{
	char	*mem;

	mem = (char *)s;
	if ((unsigned char)c == 0)
	{
		return (mem + ft_strlen(s));
	}
	if (ft_strlen(s) == 0)
	{
		return (NULL);
	}
	while (*mem)
	{
		if (*mem == (unsigned char)c)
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
