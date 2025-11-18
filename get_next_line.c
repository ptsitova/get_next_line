/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:11:13 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/18 15:26:52 by ptsitova      ########   odam.nl         */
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
	char			*tmp;

	tmp = next_l;
	mem = malloc(length_next_l + length_str +1);
	if (mem == NULL)
	{
		return (NULL);
	}
	ft_memcpy(mem, next_l, length_next_l);
	ft_memcpy(&mem[length_next_l], str, length_str);
	mem[length_next_l + length_str] = '\0';
	free(tmp);
	return (mem);
}

static void	initiate_line(char **next_line, char **leftover)
{
	*next_line = ft_strdup("");
	printf("leftover: %s\n", *leftover);
	if (*leftover != NULL)
	{
		*next_line = ft_strjoin(*next_line, *leftover, ft_strlen(*leftover));
	}
	free(*leftover);
	*leftover = NULL;
}

void	find_new_line(char **new_line_ptr, char **next_line, char *buffer, int fd)
{
	ssize_t	return_value_of_read;
	
	while (*new_line_ptr == NULL)
	{
		*next_line = ft_strjoin(*next_line, buffer, BUFFER_SIZE);
		return_value_of_read = read(fd, buffer, BUFFER_SIZE);
		buffer[return_value_of_read] = '\0';
		printf("\tsecond read return %zi buffer=[%s]\n", return_value_of_read, buffer);
		if (return_value_of_read)
		{
			*new_line_ptr = ft_strchr(buffer, '\n');
		}
		else
		{
			printf("\t\t--- 01\n");
			*next_line = ft_strjoin(*next_line, buffer, BUFFER_SIZE);
			break ;
		}
	}
}

char	*get_next_line(int fd)
{
	char		*next_line;
	char		buffer[BUFFER_SIZE + 1];
	char		*new_line_ptr;
	static char	*leftover = NULL;
	ssize_t		return_value_of_read;

	buffer[BUFFER_SIZE] = '\0';
	return_value_of_read = read(fd, buffer, BUFFER_SIZE);
	printf("first read return %zi\n", return_value_of_read);
	initiate_line(&next_line, &leftover);
	if (return_value_of_read)
	{
		new_line_ptr = ft_strchr(buffer, '\n');
		find_new_line(&new_line_ptr, &next_line, buffer, fd);
		// while (new_line_ptr == NULL)
		// {
		// 	next_line = ft_strjoin(next_line, buffer, BUFFER_SIZE);
		// 	return_value_of_read = read(fd, buffer, BUFFER_SIZE);
		// 	buffer[return_value_of_read] = '\0';
		// 	if (return_value_of_read)
		// 	{
		// 		new_line_ptr = ft_strchr(buffer, '\n');
		// 	}
		// 	else
		// 	{
		// 		next_line = ft_strjoin(next_line, buffer, BUFFER_SIZE);
		// 		return (next_line);
		// 	}
		// }
		next_line = ft_strjoin(next_line, buffer, (new_line_ptr - buffer + 1));
		leftover = ft_strdup(new_line_ptr + 1);
	}
	else
	{
		printf("\t\t--- 02\n");
		free(next_line);
		return (NULL);
	}
	printf("\t\t--- 03\n");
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
	return (0);
}
