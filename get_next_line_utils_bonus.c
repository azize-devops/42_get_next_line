/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azdursun <azdursun@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/19 23:08:53 by azdursun          #+#    #+#             */
/*   Updated: 2026/09/19 23:08:57 by azdursun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	gnl_strlen(const char *str)
{
	size_t	index;

	index = 0;
	if (!str)
		return (0);
	while (str[index])
		index++;
	return (index);
}

void	gnl_copy(char *dest, const char *src, size_t count)
{
	size_t	index;

	index = 0;
	while (index < count)
	{
		dest[index] = src[index];
		index++;
	}
}

char	*gnl_extend(char *line, const char *chunk, size_t count)
{
	char	*merged;
	size_t	held;

	held = gnl_strlen(line);
	merged = malloc(held + count + 1);
	if (!merged)
	{
		free(line);
		return (NULL);
	}
	gnl_copy(merged, line, held);
	gnl_copy(merged + held, chunk, count);
	merged[held + count] = '\0';
	free(line);
	return (merged);
}

size_t	gnl_span(t_stash *stash, int *has_break)
{
	int	cursor;

	cursor = stash->read_pos;
	*has_break = 0;
	while (cursor < stash->read_end && *has_break == 0)
	{
		if (stash->data[cursor] == '\n')
			*has_break = 1;
		cursor++;
	}
	return ((size_t)(cursor - stash->read_pos));
}

void	gnl_drop(t_stash **pool, t_stash *node)
{
	t_stash	*walker;

	if (!pool || !*pool || !node)
		return ;
	if (*pool == node)
		*pool = node->next;
	else
	{
		walker = *pool;
		while (walker->next && walker->next != node)
			walker = walker->next;
		if (walker->next == node)
			walker->next = node->next;
	}
	free(node->data);
	free(node);
}
