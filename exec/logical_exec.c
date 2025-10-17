/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logical_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:26 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:26 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_and(t_ast *node, t_shell_state *shell_state)
{
	int	left_exit_code;

	if (!node || !node->left)
		return (1);
	left_exit_code = execute_ast(node->left, shell_state);
	if (left_exit_code != 0)
		return (left_exit_code);
	if (node->right)
		return (execute_ast(node->right, shell_state));
	return (left_exit_code);
}

int	handle_or(t_ast *node, t_shell_state *shell_state)
{
	int	left_exit_code;

	if (!node || !node->left)
		return (1);
	left_exit_code = execute_ast(node->left, shell_state);
	if (left_exit_code == 0)
		return (left_exit_code);
	if (node->right)
		return (execute_ast(node->right, shell_state));
	return (left_exit_code);
}
