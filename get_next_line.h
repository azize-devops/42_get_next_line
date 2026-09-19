/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   get_next_line.h                                               :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: azdursun <azdursun@student.42istanbul.com.tr>         +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/09/11 21:55:08 by azdursun                     #+#    #+#              */
/*   Updated: 2026/09/11 21:55:08 by azdursun                    ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>
# include <stddef.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4096
# endif

typedef struct s_stash
{
    char	*data;
	int	read_pos;
	int	read_end;
}	t_stash;

char	*get_next_line(int fd);
size_t	gnl_strlen(const char *str);
void	gnl_copy(char *dest, const char *src, size_t count);
char	*gnl_extend(char *line, const char *chunk, size_t count);
size_t	gnl_span(t_stash *stash, int *has_break);
void	gnl_clear(t_stash *stash);

#endif