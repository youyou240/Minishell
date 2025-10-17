/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:24:26 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:24:26 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	set_token_type(t_token *new_token, char *trimmed, int i,
		t_token *current)
{
	if (!ft_strcmp(trimmed, "|"))
		new_token->token = NODE_PIPE;
	else if (!ft_strcmp(trimmed, "&&"))
		new_token->token = NODE_AND;
	else if (!ft_strcmp(trimmed, "||"))
		new_token->token = NODE_OR;
	else if (!ft_strcmp(trimmed, "("))
		new_token->token = NODE_LPAREN;
	else if (!ft_strcmp(trimmed, ")"))
		new_token->token = NODE_RPAREN;
	else if (!ft_strcmp(trimmed, "<<"))
		new_token->token = NODE_HEREDOC;
	else if (!ft_strcmp(trimmed, ">") || !ft_strcmp(trimmed, ">>")
		|| !ft_strcmp(trimmed, "<"))
		new_token->token = NODE_REDIR;
	else if (trimmed[0] == '$' || (trimmed[0] == ' ' && trimmed[1] == '$'))
		new_token->token = NODE_VAR;
	else if (trimmed[0] == ' ' && trimmed[1] == '-')
		new_token->token = NODE_OPT;
	else if (i == 0 || (current && (current->token == NODE_PIPE
				|| current->token == NODE_AND || current->token == NODE_OR
				|| current->token == NODE_LPAREN)))
		new_token->token = NODE_CMD;
	else
		new_token->token = NODE_TEXT;
}

char	*ft_rem_space(char *str, int fri)
{
	int		i;
	char	*result;

	if (!str)
		return (NULL);
	i = ft_strlen(str);
	if (i == 1)
		return (ft_strdup(" "));
	result = malloc(sizeof(char) * i);
	if (!result)
		return (NULL);
	i = 0;
	while (str[++i])
		result[i - 1] = str[i];
	if (i > 0)
		result[i - 1] = 0;
	if (fri)
		free(str);
	return (result);
}

static t_token	*create_new_token(char *trimmed, int i, t_token *current)
{
	t_token	*new_token;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->prev = current;
	new_token->next = NULL;
	new_token->was_in_double_quotes = 0;
	new_token->was_in_simple_quote = 0;
	new_token->had_space = 0;
	if (trimmed[0] == ' ')
	{
		if (current->token != NODE_CMD && current->token != NODE_OPT
			&& current->token != NODE_REDIR)
			new_token->had_space = 1;
		new_token->str = ft_rem_space(trimmed, 0);
	}
	else
		new_token->str = ft_strdup(trimmed);
	if (!new_token->str)
		return (free(new_token), NULL);
	set_token_type(new_token, trimmed, i, current);
	return (new_token);
}

t_token	*ft_process_token(t_token *head)
{
	t_token	*current;

	current = head;
	while (current)
	{
		process_token_quotes(current);
		current = current->next;
	}
	return (head);
}

struct s_token	*ft_tokenize(char **input)
{
	int		i;
	t_token	*head;
	t_token	*current;
	t_token	*new_token;

	i = 0;
	head = NULL;
	current = NULL;
	while (input && input[i])
	{
		new_token = create_new_token(input[i], i, current);
		if (!new_token)
			return (free_token_list(head), NULL);
		if (!head)
			head = new_token;
		if (current)
			current->next = new_token;
		current = new_token;
		i++;
	}
	return (ft_process_token(head));
}
