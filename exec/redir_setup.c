/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_setup.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:09 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:09 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ms_setup_output_redirection(t_redir_ctx *ctx)
{
	int	fd;

	if (ctx->out_file)
	{
		fd = open(ctx->out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd == -1)
			return (perror("open"), 1);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	else if (ctx->append_file)
	{
		fd = open(ctx->append_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd == -1)
			return (perror("open"), 1);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	return (0);
}

int	ms_setup_input_redirection(t_redir_ctx *ctx)
{
	int	fd;

	if (ctx->in_file)
	{
		fd = open(ctx->in_file, O_RDONLY);
		if (fd == -1)
		{
			write(2, "minishell: ", 11);
			write(2, ctx->in_file, ft_strlen(ctx->in_file));
			write(2, ": No such file or directory\n", 28);
			return (1);
		}
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (ctx->heredoc_fd >= 0)
	{
		dup2(ctx->heredoc_fd, STDIN_FILENO);
		close(ctx->heredoc_fd);
		ctx->heredoc_fd = -1;
	}
	return (0);
}

void	ms_cleanup_redir_ctx(t_redir_ctx *ctx)
{
	if (ctx->out_file)
		free(ctx->out_file);
	if (ctx->in_file)
		free(ctx->in_file);
	if (ctx->append_file)
		free(ctx->append_file);
	if (ctx->heredoc_fd >= 0)
		close(ctx->heredoc_fd);
}
