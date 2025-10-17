/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:21:59 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:21:59 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

static char	*check_path_entry(char *path, char *cmd)
{
	char	*full_path;
	char	*temp;

	full_path = ft_strjoin(path, "/", 0);
	temp = full_path;
	full_path = ft_strjoin(full_path, cmd, 0);
	free(temp);
	if (access(full_path, X_OK) == 0)
		return (full_path);
	free(full_path);
	return (NULL);
}

static char	*find_in_path(char *cmd)
{
	char	*path_env;
	char	**paths;
	char	*result;
	int		i;

	path_env = getenv("PATH");
	if (!path_env)
		return (errno = ENOENT, NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (errno = ENOMEM, NULL);
	i = -1;
	while (paths[++i])
	{
		result = check_path_entry(paths[i], cmd);
		if (result)
			return (free_split(paths), result);
	}
	free_split(paths);
	return (errno = ENOENT, NULL);
}

static char	*find_executable(char *cmd)
{
	struct stat	st;
	char		*dup;

	if (ft_strchr(cmd, '/'))
	{
		if (stat(cmd, &st) == 0)
		{
			if (S_ISDIR(st.st_mode))
				return (errno = EISDIR, NULL);
			if (access(cmd, X_OK) == 0)
			{
				dup = ft_strdup(cmd);
				if (!dup)
					return (NULL);
				return (dup);
			}
			else
				return (errno = EACCES, NULL);
		}
		else
			return (errno = ENOENT, NULL);
	}
	return (find_in_path(cmd));
}

int	execute_simple_command(char **argv, char **envp)
{
	char	*cmd_path;
	int		prep;

	if (!argv || !argv[0])
		return (1);
	prep = sanitize_arguments(argv);
	if (prep != 0)
		return (prep);
	cmd_path = find_executable(argv[0]);
	if (!cmd_path)
		return (handle_cmd_path_error());
	return (launch_command(cmd_path, argv, envp));
}
