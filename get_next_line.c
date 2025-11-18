/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:11:13 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/18 20:56:40 by ptsitova      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 10
#endif

static char	*ft_strjoin(char *next_l, char const *str, int n)
{
	const size_t	length_next_l = ft_strlen(next_l);
	const size_t	length_str = n;
	char			*mem;

	mem = malloc(length_next_l + length_str +1);
	if (mem == NULL)
	{
		return (NULL);
	}
	ft_memcpy(mem, next_l, length_next_l);
	ft_memcpy(&mem[length_next_l], str, length_str);
	mem[length_next_l + length_str] = '\0';
	free(next_l);
	return (mem);
}

static int	initiate_line(char **next_line, char **leftover, int fd)
{
	char	tmp[1];
	
	if (read(fd, tmp, 0) == -1)
	{
		return (0);
	}
	*next_line = ft_strdup("");
	// printf("leftover: %s\n", *leftover);
	if (*next_line != NULL && *leftover != NULL)
	{
		// no strjoin just overwrite?
		*next_line = ft_strjoin(*next_line, *leftover, ft_strlen(*leftover));
		free(*leftover);
		*leftover = NULL;
	}
	if (*next_line == NULL)
	{
		return (0);
	}
	return (1);
}

// void	find_new_line(char **new_line_ptr, char **next_line, char *buffer, int fd)
// {
// 	ssize_t	bytes_read;
	
// 	while (*new_line_ptr == NULL)
// 	{
// 		*next_line = ft_strjoin(*next_line, buffer, BUFFER_SIZE);
// 		bytes_read = read(fd, buffer, BUFFER_SIZE);
// 		buffer[bytes_read] = '\0';
// 		printf("\tsecond read return %zi buffer=[%s]\n", bytes_read, buffer);
// 		if (bytes_read)
// 		{
// 			*new_line_ptr = ft_strchr(buffer, '\n');
// 		}
// 		else
// 		{
// 			printf("\t\t--- 01\n");
// 			*next_line = ft_strjoin(*next_line, buffer, BUFFER_SIZE);
// 			break ;
// 		}
// 	}
// }

char	*get_next_line(int fd)
{
	char		*next_line;
	char		buffer[BUFFER_SIZE + 1];
	char		*new_line_ptr;
	static char	*leftover = NULL;
	ssize_t		bytes_read;

	// printf("first read return %zi\n", bytes_read);
	if (initiate_line(&next_line, &leftover, fd) == 0)
	{
		return (NULL);
	}
	bytes_read = read(fd, buffer, BUFFER_SIZE);
	buffer[bytes_read] = '\0';
	if (bytes_read > 0)
	{
		new_line_ptr = ft_strchr(buffer, '\n');
		// find_new_line(&new_line_ptr, &next_line, buffer, fd);
		while (new_line_ptr == NULL)
		{
			next_line = ft_strjoin(next_line, buffer, BUFFER_SIZE);
			bytes_read = read(fd, buffer, BUFFER_SIZE);
			printf("return value of read: [%zi]\n", bytes_read);
			buffer[bytes_read] = '\0';
			if (bytes_read)
			{
				new_line_ptr = ft_strchr(buffer, '\n');
			}
			else
			{
				next_line = ft_strjoin(next_line, buffer, BUFFER_SIZE);
				return (next_line);
			}
		}
		next_line = ft_strjoin(next_line, buffer, (new_line_ptr - buffer + 1));
		leftover = ft_strdup(new_line_ptr + 1);
	}
	else
	{
		// printf("\t\t--- 02\n");
		free(next_line);
		return (NULL);
	}
	// printf("\t\t--- 03\n");
	return (next_line);
}

int	main(void)
{
	int		file_descriptor;
	char	*result;

	result = "";
	file_descriptor = open("5_lines", O_RDONLY);
	while (result)
	{
		result = get_next_line(file_descriptor);
		if (result != NULL)
		{
			printf("%s", result);
			free(result);
		}
	}
	close(file_descriptor);
	return (0);
}
