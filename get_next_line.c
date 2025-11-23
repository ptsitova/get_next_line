/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: ptsitova <ptsitova@student.codam.nl>         +#+                     */
/*                                                   +#+                      */
/*   Created: 2025/11/17 09:11:13 by ptsitova      #+#    #+#                 */
/*   Updated: 2025/11/23 19:28:03 by ptsitova      ########   odam.nl         */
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

static char	*ft_strjoin(char *next_l, char const *str, int length_str)
{
	const size_t	length_next_l = ft_strlen(next_l);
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

static int	initiate_line(char **next_line, char **leftover)
{
	char	*new_line_ptr;
	
	if (*leftover != NULL)
	{
		new_line_ptr = find_newline(*leftover);
		if (new_line_ptr != NULL)
		{
			*next_line = ft_substr(*leftover, 0, (new_line_ptr - *leftover + 1));
			if (*next_line == NULL)
				return (free(*leftover), -1);
			*leftover = ft_strjoin(NULL, new_line_ptr + 1, ft_strlen(new_line_ptr + 1));
			if (*leftover == NULL)
				return (free(*next_line), -1);
			return (1);
		}
		*next_line = *leftover;
		*leftover = NULL;
		return (0);
	}
	*next_line = ft_strjoin(NULL, "", 0);
	if (*next_line == NULL)
		return (-1);
	return (0);
}

// static char *read_until_new_line(char *next_line, char *buffer, char **leftover, int fd)
// {
// 	ssize_t	bytes_read;
// 	char	*new_line_ptr;
	
// 	bytes_read = read(fd, buffer, BUFFER_SIZE);
// 	if (bytes_read <= 0)
// 	{
// 		if (bytes_read == 0 && next_line[0] != '\0')
// 			return (free(buffer), free(*leftover), next_line);
// 		return (free(buffer), free(*leftover), free(next_line), NULL);
// 	}
// 	buffer[bytes_read] = '\0';
// 	new_line_ptr = ft_strchr(buffer, '\n');
// 	while (new_line_ptr == NULL)
// 	{
// 		next_line = ft_strjoin(next_line, buffer, bytes_read);
// 		bytes_read = read(fd, buffer, BUFFER_SIZE);
// 		buffer[bytes_read] = '\0';
// 		if (bytes_read <= 0)
// 		{
// 			if (next_line != NULL)
// 				return (free(buffer), next_line);
// 			return (free(next_line), NULL);
// 		}
// 		new_line_ptr = ft_strchr(buffer, '\n');
// 	}
// 	next_line = ft_strjoin(next_line, buffer, (new_line_ptr - buffer + 1));
// 	free(*leftover);
// 	*leftover = ft_strdup(new_line_ptr + 1);
// 	return (free(buffer), next_line);
// }

static char *append_until_newline(char *next_line, char *buffer,
		ssize_t bytes_read, int fd)
{
	char	*new_line_ptr;

	new_line_ptr = find_newline(buffer);
	while (new_line_ptr == NULL)
	{
		next_line = ft_strjoin(next_line, buffer, bytes_read);
		if (next_line == NULL)
			return (NULL);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
		{
			if (bytes_read == 0)
			{
				buffer[0] = '\0';
				return (next_line);
			}
			else
			{
				return (free(next_line), NULL);
			}
		}
		buffer[bytes_read] = '\0';
		new_line_ptr = find_newline(buffer);
	}
	return (ft_strjoin(next_line, buffer, new_line_ptr - buffer + 1));
}

static char *read_until_new_line(char *next_line, char *buffer,
		char **leftover, int fd)
{
	ssize_t	bytes_read;

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read <= 0)
	{
		if (bytes_read == 0 && next_line[0] != '\0')
			return (free(buffer), free(*leftover), next_line);
		return (free(buffer), free(*leftover), free(next_line), NULL);
	}
	buffer[bytes_read] = '\0';
	next_line = append_until_newline(next_line, buffer, bytes_read, fd);
	if (next_line == NULL)
	{
		return (free(buffer), NULL);
	}
	if (find_newline(buffer) == NULL)
	{
		return (free(*leftover), free(buffer), next_line);
	}
	free(*leftover);
	*leftover = ft_strjoin(NULL, find_newline(buffer) + 1, 
		ft_strlen(find_newline(buffer) + 1));
	return (free(buffer), next_line);
}

char	*get_next_line(int fd)
{
	char		*next_line;
	char		*buffer;
	static char	*leftover = NULL;
	int			initiate_line_result;

	initiate_line_result = initiate_line(&next_line, &leftover);
	if (initiate_line_result == -1)
	{
		return (NULL);
	}
	if (initiate_line_result == 1)
	{
		return(next_line);
	}
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
	{
		free(next_line);
		return (NULL);
	}
	return (read_until_new_line(next_line, buffer, &leftover, fd));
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
	printf("\nshould be null: %s\n", result);
	close(file_descriptor);
	return (0);
}

