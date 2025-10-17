/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_cmd_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:37 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:37 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_cmd_args(t_token *token)
{
	t_token	*tmp;
	int		argc;

	argc = 1;
	tmp = token->next;
	while (tmp)
	{
		if (tmp->token == NODE_TEXT || tmp->token == NODE_VAR
			|| tmp->token == NODE_OPT)
		{
			argc++;
			tmp = tmp->next;
		}
		else if (tmp->token == NODE_REDIR)
		{
			tmp = tmp->next;
			if (tmp)
				tmp = tmp->next;
		}
		else
			break ;
	}
	return (argc);
}

int	realloc_argv_if_needed(t_ast *node, int *argc, int needed)
{
	char	**new_argv;
	int		k;
	int		new_size;

	if (needed < *argc)
		return (0);
	new_size = needed + 10;
	new_argv = malloc(sizeof(char *) * (new_size + 1));
	if (!new_argv)
		return (1);
	k = 0;
	while (k < *argc)
	{
		new_argv[k] = node->argv[k];
		k++;
	}
	free(node->argv);
	node->argv = new_argv;
	*argc = new_size;
	return (0);
}

int	handle_wildcard_expansion(t_ast *node, t_token *token,
	int *i, int *argc)
{
	char	**expanded;
	int		j;

	expanded = expand_wildcards(token->str);
	if (!expanded)
		return (copy_simple_arg(node, token, i));
	j = 0;
	while (expanded[j])
	{
		if (realloc_argv_if_needed(node, argc, *i + j + 1))
			return (free_argv(expanded), 1);
		node->argv[*i + j] = ft_strdup(expanded[j]);
		if (!node->argv[*i + j])
			return (free_argv(expanded), 1);
		j++;
	}
	*i += j;
	free_argv(expanded);
	return (0);
}

int	copy_simple_arg(t_ast *node, t_token *token, int *i)
{
	if (token->had_space && *i > 1)
		node->argv[*i] = ft_add_space(token->str, 0);
	else
		node->argv[*i] = ft_strdup(token->str);
	if (!node->argv[*i])
		return (1);
	(*i)++;
	return (0);
}

void	cleanup_cmd_node(t_ast *node, int i)
{
	while (--i >= 0)
		free(node->argv[i]);
	free(node->argv);
	free(node);
}
