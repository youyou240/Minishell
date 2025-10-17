/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_heredoc.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:04 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:04 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	append_line(char **content, char *line)
{
	char	*tmp;

	tmp = ft_strjoin(*content, line, 1);
	if (!tmp)
		return (free(line), 1);
	*content = tmp;
	tmp = ft_strjoin(*content, "\n", 1);
	if (!tmp)
		return (1);
	*content = tmp;
	free(line);
	return (0);
}

char	*ms_read_heredoc_input(char *delimiter)
{
	char	*line;
	char	*content;

	content = ft_strdup("");
	if (!content)
		return (NULL);
	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (!ft_strcmp(line, delimiter))
			return (free(line), content);
		if (append_line(&content, line))
			return (free(content), NULL);
	}
	return (content);
}
