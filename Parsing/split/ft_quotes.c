/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_quotes.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:24:09 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:24:09 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	onquote(char c, char *qote)
{
	if (c == '"' || c == '\'')
	{
		if (!*qote)
			*qote = c;
		else if (*qote == c)
			*qote = 0;
	}
}

static int	append_line(char **current, char *next, int *created)
{
	size_t	len_cur;
	size_t	len_next;
	char	*joined;

	if (!next)
		return (1);
	len_cur = ft_strlen(*current);
	len_next = ft_strlen(next);
	joined = malloc(len_cur + len_next + 2);
	if (!joined)
	{
		free(next);
		return (1);
	}
	ft_memcpy(joined, *current, len_cur);
	joined[len_cur] = '\n';
	ft_memcpy(joined + len_cur + 1, next, len_next + 1);
	free(next);
	if (*created)
		free(*current);
	else
		*created = 1;
	*current = joined;
	return (0);
}

static int	has_unclosed_quote(char *current)
{
	char	quote;
	int		i;

	quote = 0;
	i = 0;
	while (current && current[i])
	{
		onquote(current[i], &quote);
		i++;
	}
	if (quote)
		return (1);
	return (0);
}

static int	read_until_closed(char **current, int *created)
{
	char	*next;

	while (has_unclosed_quote(*current))
	{
		next = readline("> ");
		if (!next || !isatty(STDIN_FILENO))
		{
			if (next)
				free(next);
			return (1);
		}
		if (append_line(current, next, created))
			return (1);
	}
	return (0);
}

char	*ft_quotes(char *input)
{
	char	*current;
	int		created;

	current = input;
	created = 0;
	if (read_until_closed(&current, &created))
	{
		perror("minishell: syntax error: unexpected end of file");
		if (created && current)
		{
			free(current);
			current = NULL;
		}
		return (NULL);
	}
	return (current);
}
