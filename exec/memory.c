/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:31 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:31 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_token_list(t_token *head)
{
	t_token	*current;
	t_token	*next;

	current = head;
	while (current)
	{
		next = current->next;
		if (current->str)
			free(current->str);
		free(current);
		current = next;
	}
}

void	free_argv(char **argv)
{
	int	i;

	if (!argv)
		return ;
	i = -1;
	while (argv[++i])
		free(argv[i]);
	free(argv);
}

void	free_simple_ast(t_ast *node)
{
	if (!node)
		return ;
	if (node->argv)
		free_argv(node->argv);
	if (node->redir_type)
		free(node->redir_type);
	if (node->file)
		free(node->file);
	free(node);
}

void	free_ast(t_ast *node)
{
	if (!node)
		return ;
	free_ast(node->left);
	free_ast(node->right);
	if (node->argv)
		free_argv(node->argv);
	if (node->redir_type)
		free(node->redir_type);
	if (node->file)
		free(node->file);
	free(node);
}
