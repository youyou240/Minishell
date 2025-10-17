/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jrighi <jrighi@gmail.com>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 00:00:00 by <your_login       #+#    #+#             */
/*   Updated: 2025/08/14 00:00:00 by jrighi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	init_ctx(t_redir_ctx *ctx)
{
	ctx->out_file = NULL;
	ctx->in_file = NULL;
	ctx->append_file = NULL;
	ctx->heredoc_fd = -1;
}

int	handle_redir(t_ast *node, t_shell_state *shell_state)
{
	t_redir_ctx	ctx;
	t_ast		*cmd_node;
	int			result;

	init_ctx(&ctx);
	if (ms_collect_redirections(node, &ctx, shell_state) != 0)
	{
		ms_cleanup_redir_ctx(&ctx);
		return (1);
	}
	cmd_node = ms_find_cmd_node(node);
	result = ms_fork_and_execute_redir(cmd_node, &ctx, shell_state);
	ms_cleanup_redir_ctx(&ctx);
	return (result);
}
