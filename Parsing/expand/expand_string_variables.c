/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_string_variables.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:47 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:47 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*get_variable_value(const char *name, int name_len,
		t_shell_state *s)
{
	int	i;

	if (!name || name_len <= 0)
		return (ft_strdup(""));
	if (name_len == 1 && name[0] == '?')
		return (ft_itoa(s->last_exit_status));
	i = 0;
	while (s->env && s->env[i])
	{
		if (ft_strncmp(s->env[i], name, name_len) == 0
			&& s->env[i][name_len] == '=')
			return (ft_strdup(s->env[i] + name_len + 1));
		i++;
	}
	return (ft_strdup(""));
}

static int	ft_result_expand(char *result, const char *input, int *i,
		t_shell_state *s)
{
	char	*var_value;
	int		var_len;
	int		j;

	j = 0;
	var_len = get_var_name_length(input + *i + 1);
	if (var_len > 0)
	{
		var_value = get_variable_value(input + *i + 1, var_len, s);
		if (!var_value)
			return (free(result), 0);
		j = ft_strlen(var_value);
		ft_strcat(result, var_value);
		free(var_value);
		*i += var_len + 1;
	}
	return (j);
}

char	*expand_string_variables(const char *input, t_shell_state *s)
{
	char	*result;
	int		i;
	int		j;
	int		c;

	result = ft_calloc(get_new_size(input, s), sizeof(char));
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (input && input[i])
	{
		if (input[i] == '$')
		{
			c = ft_result_expand(result, input, &i, s);
			j += c;
			if (c)
				continue ;
		}
		result[j++] = input[i++];
	}
	result[j] = '\0';
	return (result);
}
