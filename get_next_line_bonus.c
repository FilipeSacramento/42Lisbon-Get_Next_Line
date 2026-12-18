
#include "get_next_line_bonus.h"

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
	static char	stash[MAX_FD][BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || fd > MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	line = read_and_join(fd, line, stash[fd]);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>

// int	main(int argc, char *argv[])
// {
// 	int		fd;
// 	char	*file;
// 	char	*line;

// 	if (argc != 2)
// 		return 0;
// 	file = argv[1];
// 	fd = open(file, O_RDONLY);
// 	if (fd < 0)
// 		return 1;
// 	while ((line = get_next_line(fd)))
// 		printf("%s", line);

// }

// int	main(void)
// {
// 	int		fd1;
// 	int		fd2;
// 	int		fd3;
// 	int		fd4;
// 	int		temp;
// 	char	*line;

// 	fd1 = open("ex1.txt", O_RDONLY);
// 	fd2 = open("ex2.txt", O_RDONLY);
// 	fd3 = open("ex3.txt", O_RDONLY);
// 	fd3 = open("ex4.txt", O_RDONLY);
// 	if (fd1 < 0 || fd2 < 0 || fd3 < 0 || fd4 )
// 	{
// 		printf("Error");
// 		return (1);
// 	}
// 	line = get_next_line(fd1);
// 	printf("|%s|", line);
// 	free(line);
// 	line = get_next_line(fd2);
// 	printf("|%s|", line);
// 	free(line);
// 	line = get_next_line(fd3);
// 	printf("|%s|", line);
// 	free(line);

// 	close(fd1);
// 	close(fd2);
// 	close(fd3);
// 	return (0);
// }
