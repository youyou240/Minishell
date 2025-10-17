/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:23 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:23 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	print_export_vars(char **envp)
{
	char	name[256];
	char	*value;
	int		i;

	i = -1;
	while (envp[++i])
	{
		value = ft_strchr(envp[i], '=');
		ft_strlcpy(name, envp[i], (value - envp[i] + 1));
		if (value)
			printf("declare -x %s=\"%s\"\n", name, value + 1);
		else
			printf("declare -x %s\n", name);
	}
}

static int	is_valid_identifier(const char *name)
{
	int	i;

	if (!name || !*name)
		return (0);
	if (!ft_isalpha(name[0]) && name[0] != '_')
		return (0);
	i = 1;
	while (name[i])
	{
		if (name[i] == '=')
			return (i);
		if (!isalnum(name[i]) && name[i] != '_')
			return (0);
		i++;
	}
	return (-(i));
}

int	builtin_export(char **argv, t_shell_state *shell_state)
{
	int		i;
	int		equal_pos;

	if (!argv[1])
		return (print_export_vars(shell_state->env), 0);
	i = 0;
	while (argv[++i])
	{
		if (argv[i][0] == ' ')
			argv[i] = ft_rem_space(argv[i], 1);
		equal_pos = is_valid_identifier(argv[i]);
		if (equal_pos == 0)
			return (perror("minishell: not a valid identifier\n"), 1);
		else if (equal_pos < 0)
			shell_state->env = env_set_var(shell_state->env,
					ft_strdup(argv[i]), NULL);
		else
			shell_state->env = env_set_var(shell_state->env, ft_strduplen
					(argv[i], equal_pos), argv[i] + (equal_pos + 1));
	}
	return (0);
}
