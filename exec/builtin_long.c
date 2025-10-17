/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_long.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:21:27 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:21:27 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	check_echo_option(char **argv, int *i)
{
	if (argv[1] && !ft_strcmp(argv[1], "-n"))
	{
		*i = 2;
		return (0);
	}
	*i = 1;
	return (1);
}

static void	print_echo_args(char **argv, int start)
{
	int	i;
	int	first;

	i = start;
	first = 1;
	while (argv[i])
	{
		if (first && argv[i][0] == ' ')
			argv[i] = ft_rem_space(argv[i], 1);
		if (ft_strlen(argv[i]) > 0)
			printf("%s", argv[i]);
		if (argv[1][0] == '-' && first && i == 1)
			printf(" ");
		i++;
		first = 0;
	}
}

int	builtin_echo(char **argv)
{
	int	i;
	int	newline;

	if (!argv)
		return (1);
	newline = check_echo_option(argv, &i);
	print_echo_args(argv, i);
	if (newline)
		printf("\n");
	return (0);
}

int	builtin_unset(char **argv, t_shell_state *shell_state)
{
	int	i;

	if (!argv[1])
		return (0);
	i = 1;
	while (argv[i])
	{
		shell_state->env = env_unset_var(shell_state->env, argv[i]);
		i++;
	}
	return (0);
}
