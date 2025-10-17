/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_run.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:06 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:06 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	child_exec(t_ast *cmd_node, t_redir_ctx *ctx,
		t_shell_state *shell_state)
{
	if (ms_setup_output_redirection(ctx) != 0)
		exit(1);
	if (ms_setup_input_redirection(ctx) != 0)
		exit(1);
	exit(execute_ast(cmd_node, shell_state));
}

int	ms_fork_and_execute_redir(t_ast *cmd_node, t_redir_ctx *ctx,
		t_shell_state *shell_state)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid == -1)
		return (perror("fork"), 1);
	if (pid == 0)
		child_exec(cmd_node, ctx, shell_state);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
