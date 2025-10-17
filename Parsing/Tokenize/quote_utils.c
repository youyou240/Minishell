/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:24:22 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:24:22 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*quote_or_not(char *str, char *result)
{
	char	quote;
	int		i;
	int		j;

	i = -1;
	j = 0;
	quote = 0;
	while (str[++i])
	{
		if (!quote && (str[i] == '"' || str[i] == '\''))
			quote = str[i];
		else if (quote && str[i] == quote)
			quote = 0;
		else
			result[j++] = str[i];
	}
	result[j] = '\0';
	return (result);
}

char	*detect_and_remove_quotes(char *str, int *was_in_double_quotes,
		int *was_in_simple_quote)
{
	char	*result;

	*was_in_double_quotes = 0;
	*was_in_simple_quote = 0;
	if (!str || !*str)
		return (ft_strdup(""));
	result = malloc(ft_strlen(str) + 1);
	if (!result)
		return (NULL);
	if (str[0] == '"')
		*was_in_double_quotes = 1;
	else if (ft_strchr(str, '\''))
		*was_in_simple_quote = 1;
	return (quote_or_not(str, result));
}

void	process_token_quotes(t_token *token)
{
	char	*new_str;
	int		was_in_double_quotes;
	int		was_in_simple_quote;

	if (!token || !token->str)
		return ;
	if ((token->token == NODE_TEXT || token->token == NODE_OPT)
		&& (ft_strchr(token->str, '"')
			|| ft_strchr(token->str, '\'')))
	{
		new_str = detect_and_remove_quotes(token->str,
				&was_in_double_quotes, &was_in_simple_quote);
		if (new_str)
		{
			free(token->str);
			token->str = new_str;
			token->was_in_double_quotes = was_in_double_quotes;
			token->was_in_simple_quote = was_in_simple_quote;
		}
	}
}
