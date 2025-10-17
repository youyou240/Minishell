/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_redir_node.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:42 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:42 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*fill_files(t_ast *node, t_token *token)
{
	char	*result;
	t_token	*temp;

	result = ft_strdup(token->str);
	if (!result)
		return (NULL);
	while (token->next && !token->next->had_space
		&& (token->next->token == NODE_VAR
			|| token->next->token == NODE_TEXT))
	{
		temp = token->next;
		if (temp->was_in_simple_quote || temp->was_in_double_quotes)
			node->heredoc_quoted = 1;
		result = ft_strjoin(result, temp->str, 2);
		if (!result)
			return (NULL);
		temp->str = NULL;
		token->next = temp->next;
		free(temp);
	}
	return (result);
}

static t_ast	*create_redir_node_two(t_ast *node, t_token *file,
		t_shell_state *shell_state)
{
	if (file->token != NODE_VAR)
	{
		if (expand_token_if_var(file, shell_state))
		{
			free(node->redir_type);
			free(node);
			return (NULL);
		}
	}
	else
		file->token = NODE_TEXT;
	node->file = fill_files(node, file);
	if (!node->file)
	{
		free(node->redir_type);
		free(node);
		return (NULL);
	}
	return (node);
}

static t_ast	*create_heredoc_node(t_token *redir, t_token *file, t_ast *left,
		t_shell_state *shell_state)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->type = NODE_HEREDOC;
	node->left = left;
	node->right = NULL;
	node->argv = NULL;
	node->redir_type = ft_strdup(redir->str);
	node->heredoc_quoted = 0;
	if (!node->redir_type)
	{
		free(node);
		return (NULL);
	}
	if (file->was_in_double_quotes || file->was_in_simple_quote)
		node->heredoc_quoted = 1;
	return (create_redir_node_two(node, file, shell_state));
}

t_ast	*create_redir_node(t_token *redir, t_token *file, t_ast *left,
		t_shell_state *shell_state)
{
	t_ast	*node;

	if (redir->token == NODE_HEREDOC)
		return (create_heredoc_node(redir, file, left, shell_state));
	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->type = NODE_REDIR;
	node->left = left;
	node->right = NULL;
	node->argv = NULL;
	node->redir_type = ft_strdup(redir->str);
	node->heredoc_quoted = 0;
	if (!node->redir_type)
	{
		free(node);
		return (NULL);
	}
	return (create_redir_node_two(node, file, shell_state));
}
