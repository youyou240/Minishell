/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:18 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:18 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	execute_ast(t_ast *node, t_shell_state *shell_state)
{
	if (!node)
		return (1);
	if (node->type == NODE_CMD)
		return (execute_command(node->argv, shell_state));
	else if (node->type == NODE_PIPE)
		return (handle_pipe(node, shell_state));
	else if (node->type == NODE_REDIR || node->type == NODE_HEREDOC)
		return (handle_redir(node, shell_state));
	else if (node->type == NODE_AND)
		return (handle_and(node, shell_state));
	else if (node->type == NODE_OR)
		return (handle_or(node, shell_state));
	return (1);
}

int	execute_command(char **argv, t_shell_state *shell_state)
{
	int	i;

	if (!argv || !argv[0] || !argv[0][0])
	{
		if (argv && argv[0] && !argv[0][0] && argv[1])
		{
			i = 0;
			while (argv[i + 1])
			{
				argv[i] = argv[i + 1];
				i++;
			}
			argv[i] = NULL;
			return (execute_command(argv, shell_state));
		}
		return (0);
	}
	if (is_builtin(argv[0]))
		return (execute_builtin(argv, shell_state));
	return (execute_simple_command(argv, shell_state->env));
}
