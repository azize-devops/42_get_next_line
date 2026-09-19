/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azdursun <azdursun@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/19 23:07:58 by azdursun          #+#    #+#             */
/*   Updated: 2026/09/19 23:08:01 by azdursun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 4096
# endif

typedef struct s_stash
{
	char			*data;
	int				read_pos;
	int				read_end;
	int				fd;
	struct s_stash	*next;
}	t_stash;

char	*get_next_line(int fd);
size_t	gnl_strlen(const char *str);
void	gnl_copy(char *dest, const char *src, size_t count);
char	*gnl_extend(char *line, const char *chunk, size_t count);
size_t	gnl_span(t_stash *stash, int *has_break);
void	gnl_drop(t_stash **pool, t_stash *node);

#endif
