/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:21:52 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:21:52 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	validate_exit_code(char *arg, int arg_count)
{
	if (arg_count > 2)
	{
		perror("minishell: exit: too many arguments\n");
		exit(1);
	}
	return (ft_atoi(arg, 0));
}

int	builtin_exit(char **argv)
{
	int	exit_code;
	int	arg_count;

	arg_count = 0;
	while (argv[arg_count])
		arg_count++;
	exit_code = 0;
	if (argv[1])
		exit_code = validate_exit_code(argv[1], arg_count);
	printf("exit\n");
	exit(exit_code);
	return (exit_code);
}
