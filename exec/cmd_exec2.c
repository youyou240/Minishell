/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_exec2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:04 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:04 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	sanitize_arguments(char **argv)
{
	int	i;

	if (!argv)
		return (1);
	i = 0;
	while (argv[i])
	{
		if (argv[i][0] == ' ')
			argv[i] = ft_rem_space(argv[i], 1);
		i++;
	}
	if (!argv[0])
		return (1);
	return (0);
}

int	handle_cmd_path_error(void)
{
	if (errno == EISDIR)
	{
		perror("Is a directory\n");
		return (126);
	}
	if (errno == EACCES)
	{
		perror("Permission denied\n");
		return (126);
	}
	perror("command not found\n");
	return (127);
}

int	launch_command(char *cmd_path, char **argv, char **envp)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		free(cmd_path);
		return (1);
	}
	if (pid == 0)
	{
		if (execve(cmd_path, argv, envp) == -1)
		{
			perror("execve");
			free(cmd_path);
			exit(EXIT_FAILURE);
		}
	}
	status = 0;
	free(cmd_path);
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
