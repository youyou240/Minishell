/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_types.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:11 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:11 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	set_file(char **slot, char *src)
{
	if (*slot)
		free(*slot);
	*slot = ft_strdup(src);
	return (*slot == NULL);
}

static int	handle_output_redir(t_ast *node, t_redir_ctx *ctx)
{
	int	fd;

	fd = open(node->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
		return (perror(node->file), 1);
	close(fd);
	return (set_file(&ctx->out_file, node->file));
}

static int	handle_append_redir(t_ast *node, t_redir_ctx *ctx)
{
	int	fd;

	fd = open(node->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
		return (perror(node->file), 1);
	close(fd);
	return (set_file(&ctx->append_file, node->file));
}

static int	handle_input_redir(t_ast *node, t_redir_ctx *ctx)
{
	if (access(node->file, F_OK) == -1)
	{
		write(2, "minishell: ", 11);
		write(2, node->file, ft_strlen(node->file));
		write(2, ": No such file or directory\n", 28);
		return (1);
	}
	return (set_file(&ctx->in_file, node->file));
}

int	ms_process_redir_type(t_ast *node, t_redir_ctx *ctx,
		t_shell_state *shell_state)
{
	if (!ft_strcmp(node->redir_type, ">"))
		return (handle_output_redir(node, ctx));
	if (!ft_strcmp(node->redir_type, ">>"))
		return (handle_append_redir(node, ctx));
	if (!ft_strcmp(node->redir_type, "<"))
		return (handle_input_redir(node, ctx));
	if (!ft_strcmp(node->redir_type, "<<"))
		return (handle_heredoc(node, ctx, shell_state));
	return (0);
}
