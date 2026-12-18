
#include "get_next_line.h"

static char	*read_and_join(int fd, char *line, char *stash)
{
	ssize_t bytes_read;

	bytes_read = 1;
	while (!ft_strchar(line, '\n') && bytes_read > 0)
	{
		if (!stash[0])
		{
			bytes_read = read(fd, stash, BUFFER_SIZE);
			if (bytes_read == -1)
			{
				stash[0] = '\0';
				return (free(line), NULL);
			}
			stash[bytes_read] = '\0';
		}
		if (stash[0])
		{
			line = ft_strjoin(line, stash);
			if (!line)
				return (NULL);
			clean_stash(stash);
		}
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	stash[BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	line = read_and_join(fd, line, stash);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("ex1.txt", O_RDONLY);
// 	if (fd < 0)
// 	{
// 		printf("Error");
// 		return (1);
// 	}
// 	while ((line = get_next_line(fd)) != NULL)
// 	{
// 		printf("|%s|", line);
// 		free(line);
// 	}
// 	close(fd);
// 	return (0);
// }
