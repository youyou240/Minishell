/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_node.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:33 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:33 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	fill_cmd_args2(t_token **tmp)
{
	t_token	*curr;

	curr = *tmp;
	if (curr->token == NODE_REDIR || curr->token == NODE_HEREDOC)
	{
		curr = curr->next;
		while ((curr && !curr->had_space)
			|| (curr && curr->prev->token == NODE_HEREDOC))
			curr = curr->next;
		*tmp = curr;
		return (0);
	}
	return (1);
}

static int	fill_cmd_args(t_ast *node, t_token *tmp,
		t_shell_state *shell_state, int *argc)
{
	int	i;

	i = 1;
	while (tmp)
	{
		if (tmp->token == NODE_TEXT || tmp->token == NODE_VAR
			|| tmp->token == NODE_OPT)
		{
			if (expand_token_if_var(tmp, shell_state))
				return (cleanup_cmd_node(node, i), 1);
			if (ft_strchr(tmp->str, '*') && !tmp->was_in_double_quotes
				&& !tmp->was_in_simple_quote)
			{
				if (handle_wildcard_expansion(node, tmp, &i, argc))
					return (cleanup_cmd_node(node, i), 1);
			}
			else if (copy_simple_arg(node, tmp, &i))
				return (cleanup_cmd_node(node, i), 1);
			tmp = tmp->next;
		}
		else if (fill_cmd_args2(&tmp))
			break ;
	}
	return (node->argv[i] = NULL, 0);
}

static int	init_cmd_node(t_ast *node, t_token *token, int argc)
{
	node->type = NODE_CMD;
	node->left = NULL;
	node->right = NULL;
	node->redir_type = NULL;
	node->file = NULL;
	node->argv = malloc(sizeof(char *) * (argc + 1));
	if (!node->argv)
		return (1);
	node->argv[0] = ft_strdup(token->str);
	if (!node->argv[0])
	{
		free(node->argv);
		return (1);
	}
	return (0);
}

t_ast	*create_cmd_node(t_token *token, t_shell_state *shell_state)
{
	t_ast	*node;
	int		argc;

	if (expand_token_if_var(token, shell_state))
		return (NULL);
	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	argc = count_cmd_args(token) + 20;
	if (init_cmd_node(node, token, argc))
		return (free(node), NULL);
	if (fill_cmd_args(node, token->next, shell_state, &argc))
		return (NULL);
	return (node);
}
