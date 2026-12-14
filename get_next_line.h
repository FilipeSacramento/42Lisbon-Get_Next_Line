#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

size_t	ft_strlen(const char *s);
char	*ft_strchar(const char *s, int c);
char	*ft_strjoin(char *s1, char *s2);
void	clean_stash(char *stash);
char	*get_next_line(int fd);

#endif