/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_builder_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:22 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:22 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	validate_redir_syntax(t_token *current)
{
	if (!current->next || (current->next->token != NODE_TEXT
			&& current->next->token != NODE_VAR))
	{
		write(2, "minishell: syntax error near unexpected token `", 47);
		write(2, "'\n", 2);
		return (1);
	}
	return (0);
}

static int	validate_operator_syntax(t_token *current)
{
	if (!current->prev || !current->next)
	{
		perror("minishell: syntax error near unexpected token\n");
		return (1);
	}
	return (0);
}

int	validate_syntax(t_token *token)
{
	t_token	*current;

	current = token;
	while (current)
	{
		if (current->token == NODE_REDIR)
		{
			if (validate_redir_syntax(current) != 0)
				return (1);
		}
		else if (current->token == NODE_PIPE || current->token == NODE_AND
			|| current->token == NODE_OR)
		{
			if (validate_operator_syntax(current) != 0)
				return (1);
		}
		current = current->next;
	}
	return (0);
}
