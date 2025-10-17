/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parentheses.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:22:35 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:22:35 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_token	*find_matching_paren(t_token *start)
{
	t_token	*current;
	int		depth;

	if (!start || start->token != NODE_LPAREN)
		return (NULL);
	current = start->next;
	depth = 1;
	while (current && depth > 0)
	{
		if (current->token == NODE_LPAREN)
			depth++;
		else if (current->token == NODE_RPAREN)
			depth--;
		if (depth == 0)
			return (current);
		current = current->next;
	}
	return (NULL);
}

t_ast	*parse_parentheses(t_token **current, t_shell_state *shell_state)
{
	t_token	*start_paren;
	t_token	*end_paren;
	t_token	*saved_next;
	t_ast	*result;

	if (!current || !*current || (*current)->token != NODE_LPAREN)
		return (NULL);
	start_paren = *current;
	end_paren = find_matching_paren(start_paren);
	if (!end_paren)
	{
		printf("minishell: syntax error: unmatched '('\n");
		return (NULL);
	}
	saved_next = end_paren->next;
	end_paren->next = NULL;
	start_paren->next->prev = NULL;
	result = tokens_to_ast(start_paren->next, shell_state);
	end_paren->next = saved_next;
	if (saved_next)
		saved_next->prev = end_paren;
	start_paren->next->prev = start_paren;
	*current = end_paren->next;
	return (result);
}
