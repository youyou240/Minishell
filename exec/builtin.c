/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:21:47 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:21:47 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	builtin_cd(char **argv)
{
	char	*home;
	int		arg_count;

	arg_count = 0;
	while (argv[arg_count])
		arg_count++;
	if (arg_count > 2)
	{
		write(2, "minishell: cd: too many arguments\n", 34);
		return (1);
	}
	if (!argv[1])
	{
		home = getenv("HOME");
		if (!home)
			return (write(2, "cd: HOME not set\n", 18), 1);
		if (chdir(home) != 0)
			return (perror("cd"), 1);
		return (0);
	}
	if (chdir(argv[1]) != 0)
		return (perror("cd"), 1);
	return (0);
}

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (!ft_strcmp(cmd, "cd"))
		return (1);
	if (!ft_strcmp(cmd, "echo"))
		return (1);
	if (!ft_strcmp(cmd, "pwd"))
		return (1);
	if (!ft_strcmp(cmd, "env"))
		return (1);
	if (!ft_strcmp(cmd, "export"))
		return (1);
	if (!ft_strcmp(cmd, "unset"))
		return (1);
	if (!ft_strcmp(cmd, "exit"))
		return (1);
	return (0);
}

int	execute_builtin(char **argv, t_shell_state *shell_state)
{
	if (!argv || !argv[0])
		return (1);
	if (!ft_strcmp(argv[0], "cd"))
		return (builtin_cd(argv));
	else if (!ft_strcmp(argv[0], "echo"))
		return (builtin_echo(argv));
	else if (!ft_strcmp(argv[0], "pwd"))
		return (builtin_pwd(argv));
	else if (!ft_strcmp(argv[0], "env"))
		return (builtin_env(argv, shell_state));
	else if (!ft_strcmp(argv[0], "export"))
		return (builtin_export(argv, shell_state));
	else if (!ft_strcmp(argv[0], "unset"))
		return (builtin_unset(argv, shell_state));
	else if (!ft_strcmp(argv[0], "exit"))
		return (builtin_exit(argv));
	return (1);
}

int	builtin_pwd(char **argv)
{
	char	*cwd;

	(void)argv;
	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		perror("pwd");
		return (1);
	}
	printf("%s\n", cwd);
	free(cwd);
	return (0);
}

int	builtin_env(char **argv, t_shell_state *shell_state)
{
	int	i;

	(void)argv;
	if (!shell_state->env)
		return (0);
	i = 0;
	while (shell_state->env[i])
	{
		printf("%s\n", shell_state->env[i]);
		i++;
	}
	return (0);
}
