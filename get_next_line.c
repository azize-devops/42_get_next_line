/* ************************************************************************************** */
/*                                                                                        */
/*                                                                   :::      ::::::::    */
/*   get_next_line.c                                               :+:      :+:    :+:    */
/*                                                               +:+ +:+         +:+      */
/*   By: azdursun <azdursun@student.42istanbul.com.tr>         +#+  +:+       +#+         */
/*                                                           +#+#+#+#+#+   +#+            */
/*   Created: 2026/09/12 03:07:19 by azdursun                     #+#    #+#              */
/*   Updated: 2026/09/12 03:07:19 by azdursun                    ###   ########.tr        */
/*                                                                                        */
/* ************************************************************************************** */

#include "get_next_line.h"

static int gnl_ready(t_stash *stash, int fd)
{
	if (stash->read_pos < stash->read_end)
		return (1);
	if (!stash->data)
		stash->data = malloc(BUFFER_SIZE);
	if (!stash->data)
	{
		stash->read_end = -1;
		return (-1);
	}
	stash->read_pos = 0;
	stash->read_end = (int)read(fd, stash->data, BUFFER_SIZE);

	if (stash->read_end < 0)
		return (-1);
	if (stash->read_end == 0)
		return (0);
	return (1);
}

static char *gnl_close(t_stash *stash, char *line, int keep)
{
	gnl_clear(stash);
	if (keep && line && line[0] != '\0')
		return (line);
	free(line);
	return (NULL);
}

char *get_next_line(int fd)
{
	static t_stash stash;
	char *line;
	size_t span;
	int has_break;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	has_break = 0;
	while (has_break == 0)
	{
		if (gnl_ready(&stash, fd) <= 0)
			return (gnl_close(&stash, line, stash.read_end == 0));
		span = gnl_span(&stash, &has_break);
		line = gnl_extend(line, stash.data + stash.read_pos, span);
		if (!line)
			return (gnl_close(&stash, line, 0));
		stash.read_pos += (int)span;
	}
	return (gnl_extend(line, "\0", 1));
}