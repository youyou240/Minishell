/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_pipe_node.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:40 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:40 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_ast	*create_pipe_node(t_ast *left, t_ast *right,
		t_node_type op_type)
{
	t_ast	*pipe_node;

	pipe_node = malloc(sizeof(t_ast));
	if (!pipe_node)
	{
		free_ast(left);
		free_ast(right);
		return (NULL);
	}
	pipe_node->type = op_type;
	pipe_node->left = left;
	pipe_node->right = right;
	pipe_node->argv = NULL;
	pipe_node->redir_type = NULL;
	pipe_node->file = NULL;
	return (pipe_node);
}
