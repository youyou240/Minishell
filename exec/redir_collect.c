/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_collect.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:00 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:00 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ms_collect_redirections(t_ast *node, t_redir_ctx *ctx,
		t_shell_state *shell_state)
{
	if (!node || (node->type != NODE_REDIR && node->type != NODE_HEREDOC))
		return (0);
	if (ms_collect_redirections(node->left, ctx, shell_state) != 0)
		return (1);
	return (ms_process_redir_type(node, ctx, shell_state));
}

t_ast	*ms_find_cmd_node(t_ast *node)
{
	if (!node)
		return (NULL);
	if (node->type == NODE_REDIR || node->type == NODE_HEREDOC)
		return (ms_find_cmd_node(node->left));
	return (node);
}
