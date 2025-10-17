/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_types2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:14 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:14 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_heredoc_expansion(t_ast *node, char **content,
		t_shell_state *shell_state)
{
	char	*expanded;
	int		last_status;

	if (node->heredoc_quoted)
		return (0);
	last_status = 0;
	if (shell_state)
		last_status = shell_state->last_exit_status;
	expanded = expand_string_variables(*content, shell_state);
	if (!expanded)
		return (1);
	free(*content);
	*content = expanded;
	return (0);
}

int	assign_heredoc_fd(char *content, t_redir_ctx *ctx)
{
	int	fds[2];

	if (pipe(fds) == -1)
		return (perror("pipe"), 1);
	write(fds[1], content, ft_strlen(content));
	close(fds[1]);
	if (ctx->heredoc_fd >= 0)
		close(ctx->heredoc_fd);
	ctx->heredoc_fd = fds[0];
	return (0);
}

int	handle_heredoc(t_ast *node, t_redir_ctx *ctx,
		t_shell_state *shell_state)
{
	char	*content;

	content = ms_read_heredoc_input(node->file);
	if (!content)
		return (1);
	if (handle_heredoc_expansion(node, &content, shell_state))
		return (free(content), 1);
	if (assign_heredoc_fd(content, ctx))
		return (free(content), 1);
	free(content);
	return (0);
}
