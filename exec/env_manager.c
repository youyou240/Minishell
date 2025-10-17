/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_manager.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:14 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:14 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*create_env_var(char *name, char *value)
{
	char	*new_var;

	if (!name)
		return (NULL);
	if (!value)
	{
		new_var = ft_strdup(name);
		free (name);
		return (new_var);
	}
	new_var = malloc(sizeof(char) * (ft_strlen(name) + ft_strlen(value) + 2));
	if (!new_var)
		return (free(name), NULL);
	ft_strlcpy(new_var, name, (ft_strlen(name) + 1));
	ft_strcat(new_var, "=");
	ft_strcat(new_var, value);
	free(name);
	return (new_var);
}

static char	**add_new_var(char **envp, char *name, char *value)
{
	char	**new_env;
	char	*new_var;
	int		count;
	int		i;

	count = count_env_vars(envp);
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
		return (envp);
	i = -1;
	while (++i < count)
		new_env[i] = envp[i];
	new_var = create_env_var(name, value);
	if (!new_var)
		return (free(new_env), envp);
	new_env[count] = new_var;
	new_env[count + 1] = NULL;
	free(envp);
	return (new_env);
}

static char	**upd_existing_var(char **envp, int index, char *name, char *value)
{
	char	*new_var;

	new_var = create_env_var(name, value);
	if (!new_var)
		return (envp);
	free(envp[index]);
	envp[index] = new_var;
	return (envp);
}

char	**env_set_var(char **envp, char *name, char *value)
{
	int	index;

	if (!name)
		return (envp);
	index = find_var_index(envp, name);
	if (index >= 0 && value)
		return (upd_existing_var(envp, index, name, value));
	if (index < 0)
		return (add_new_var(envp, name, value));
	if (name)
		free(name);
	return (envp);
}

char	**env_unset_var(char **envp, char *name)
{
	int	index;
	int	i;

	if (!name || !envp)
		return (envp);
	index = find_var_index(envp, name);
	if (index < 0)
		return (envp);
	free(envp[index]);
	i = index;
	while (envp[i + 1])
	{
		envp[i] = envp[i + 1];
		i++;
	}
	envp[i] = NULL;
	return (envp);
}
