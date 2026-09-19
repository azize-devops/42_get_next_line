/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: azdursun <azdursun@student.42istanbul.com  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/19 23:07:44 by azdursun          #+#    #+#             */
/*   Updated: 2026/09/19 23:07:48 by azdursun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static t_stash	*gnl_pick(t_stash **pool, int fd)
{
	t_stash	*node;

	node = *pool;
	while (node && node->fd != fd)
		node = node->next;
	if (node)
		return (node);
	node = malloc(sizeof(t_stash));
	if (!node)
		return (NULL);
	node->data = NULL;
	node->read_pos = 0;
	node->read_end = 0;
	node->fd = fd;
	node->next = *pool;
	*pool = node;
	return (node);
}

static int	gnl_ready(t_stash *node)
{
	if (node->read_pos < node->read_end)
		return (1);
	if (!node->data)
		node->data = malloc(BUFFER_SIZE);
	if (!node->data)
	{
		node->read_end = -1;
		return (-1);
	}
	node->read_pos = 0;
	node->read_end = (int)read(node->fd, node->data, BUFFER_SIZE);
	if (node->read_end < 0)
		return (-1);
	if (node->read_end == 0)
		return (0);
	return (1);
}

static char	*gnl_close(t_stash **pool, t_stash *node, char *line, int keep)
{
	gnl_drop(pool, node);
	if (keep && line && line[0] != '\0')
		return (line);
	free(line);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static t_stash	*pool;
	t_stash			*node;
	char			*line;
	size_t			span;
	int				has_break;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = gnl_pick(&pool, fd);
	if (!node)
		return (NULL);
	line = NULL;
	has_break = 0;
	while (has_break == 0)
	{
		if (gnl_ready(node) <= 0)
			return (gnl_close(&pool, node, line, node->read_end == 0));
		span = gnl_span(node, &has_break);
		line = gnl_extend(line, node->data + node->read_pos, span);
		node->read_pos += (int)span;
		if (!line)
			return (gnl_close(&pool, node, NULL, 0));
	}
	return (line);
}
