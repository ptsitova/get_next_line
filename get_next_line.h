/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.h                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:12:00 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/24 11:14:46 by ptsitova      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stddef.h>
# include <stdlib.h>
# include <stdio.h>

char	*get_next_line(int fd);
char	*find_newline(const char *s);
size_t	ft_strlen(const char *s);
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char *next_l, char const *str, int length_str);

// # define TRACK_MALLOC(a) trackmalloc(__LINE__, __FILE__,a)
// # define TRACK_FREE(a) trackfree(__LINE__, __FILE__,a)

// void *trackmalloc(int line, char *file, size_t size)
// {
// 	void *ptr = malloc(size);
// 	printf("%p | Allocated %zu bytes from %s:%i\n", ptr, size, file, line);
// 	return (ptr);
// }
// void trackfree(int line, char *file, void *ptr)
// {
// 	printf("%p | Freeing from %s:%i\n", ptr, file, line);
// 	free(ptr);
// }

#endif
