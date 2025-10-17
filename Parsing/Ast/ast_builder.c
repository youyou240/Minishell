/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_builder.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:28 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:28 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	process_compact(t_token *token, t_shell_state *shell_state,
			t_ast **left)
{
	t_token	*file;

	if (token->token == NODE_CMD || token->token == NODE_VAR)
	{
		*left = create_cmd_node(token, shell_state);
		return ;
	}
	while (token && (token->token == NODE_REDIR
			|| token->token == NODE_HEREDOC) && token->next)
	{
		file = token->next;
		*left = create_redir_node(token, file, *left, shell_state);
		token = file->next;
	}
}

t_ast	*toktoastxcreapipe(t_token *token, t_shell_state *shell_state,
							t_ast *left)
{
	t_ast		*right;
	t_node_type	op_type;

	op_type = token->token;
	right = tokens_to_ast(token->next, shell_state);
	return (create_pipe_node(left, right, op_type));
}

t_ast	*tokens_to_ast(t_token *token, t_shell_state *shell_state)
{
	t_ast		*left;

	if (validate_syntax(token) != 0)
		return (NULL);
	left = NULL;
	while (token)
	{
		process_compact(token, shell_state, &left);
		if (token->token == NODE_LPAREN)
		{
			left = parse_parentheses(&token, shell_state);
			if (!left)
				return (NULL);
		}
		else if ((token->token == NODE_PIPE || token->token == NODE_AND
				|| token->token == NODE_OR) && token->next)
			return (toktoastxcreapipe(token, shell_state, left));
		else
			token = token->next;
		if (!token)
			break ;
	}
	return (left);
}
