/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_token_if_var.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:50 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:50 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_env_value(char *var_name, char **envp)
{
	int	i;
	int	name_len;

	name_len = ft_strlen(var_name);
	i = 0;
	while (envp && envp[i])
	{
		if (ft_strncmp(envp[i], var_name, name_len) == 0
			&& envp[i][name_len] == '=')
			return (ft_strdup(envp[i] + name_len + 1));
		i++;
	}
	return (ft_strdup(""));
}

static char	*expand_simple_var2(char **envp, const char *ptr, int name_len)
{
	char	var_name[256];
	char	*val;
	char	*result;

	ft_strlcpy(var_name, ptr, name_len + 1);
	if (ptr[name_len])
	{
		val = get_env_value(var_name, envp);
		result = ft_strjoin(val, (char *)&ptr[name_len], 0);
		free(val);
		return (result);
	}
	return (get_env_value(var_name, envp));
}

static char	*expand_simple_var(const char *input, t_shell_state *s)
{
	const char	*var_name_ptr;
	int			name_len;
	char		*exit_str;
	char		*temp;

	if (input[1] == '?')
	{
		exit_str = ft_itoa(s->last_exit_status);
		if (!exit_str)
			return (NULL);
		temp = ft_strjoin(exit_str, (char *)(input + 2), 0);
		free(exit_str);
		return (temp);
	}
	var_name_ptr = input + 1;
	name_len = 0;
	while (var_name_ptr[name_len] && (ft_isalnum(var_name_ptr[name_len])
			|| var_name_ptr[name_len] == '_'))
		name_len++;
	if (name_len > 0)
		return (expand_simple_var2(s->env, var_name_ptr, name_len));
	return (ft_strdup(input));
}

static char	*expand_variables(t_token *token, t_shell_state *s)
{
	if (!token->str)
		return (NULL);
	if (token->str[0] == '$' && token->str[1] != '\0'
		&& !token->was_in_double_quotes)
		return (expand_simple_var(token->str, s));
	if (ft_strrchr(token->str, '$') == 0)
		return (ft_strdup("$"));
	return (expand_string_variables(token->str, s));
}

int	expand_token_if_var(t_token *token, t_shell_state *shell_state)
{
	char	*expanded;

	if (!token)
		return (0);
	if (token->token == NODE_VAR || (token->token == NODE_TEXT
			&& token->was_in_double_quotes && ft_strchr(token->str, '$')))
	{
		expanded = expand_variables(token, shell_state);
		if (!expanded)
			return (1);
		free(token->str);
		token->str = expanded;
		token->token = NODE_TEXT;
		return (0);
	}
	return (0);
}
