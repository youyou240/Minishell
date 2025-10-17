/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:52 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:52 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	close_pipe(int pipefd[2])
{
	close(pipefd[0]);
	close(pipefd[1]);
}

static pid_t	execute_left_pipe(t_ast *node, int pipefd[2],
		t_shell_state *shell_state)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		exit(1);
	if (pid == 0)
	{
		close(pipefd[0]);
		dup2(pipefd[1], STDOUT_FILENO);
		close(pipefd[1]);
		exit(execute_ast(node->left, shell_state));
	}
	return (pid);
}

static pid_t	execute_right_pipe(t_ast *node, int pipefd[2],
		t_shell_state *shell_state)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		exit(1);
	if (pid == 0)
	{
		close(pipefd[1]);
		dup2(pipefd[0], STDIN_FILENO);
		close(pipefd[0]);
		exit(execute_ast(node->right, shell_state));
	}
	return (pid);
}

int	handle_pipe(t_ast *node, t_shell_state *shell_state)
{
	int		pipefd[2];
	int		right_status;
	int		right_exit_code;
	pid_t	left_pid;
	pid_t	right_pid;

	right_exit_code = 0;
	if (pipe(pipefd) == -1)
		return (1);
	left_pid = execute_left_pipe(node, pipefd, shell_state);
	right_pid = execute_right_pipe(node, pipefd, shell_state);
	close_pipe(pipefd);
	waitpid(left_pid, NULL, 0);
	waitpid(right_pid, &right_status, 0);
	if (WIFEXITED(right_status))
		right_exit_code = WEXITSTATUS(right_status);
	else
		right_exit_code = 1;
	return (right_exit_code);
}
