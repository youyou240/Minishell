/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:54 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:54 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	get_var_name_length(const char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	if (str[0] == '?')
		return (1);
	i = 0;
	while (str[i] && (ft_isalnum(str[i]) || str[i] == '_'))
		i++;
	return (i);
}

int	get_var_value_size(const char *name, int name_len,
		t_shell_state *s)
{
	int		i;
	char	*tmp;
	int		len;

	if (name_len == 1 && name[0] == '?')
	{
		tmp = ft_itoa(s->last_exit_status);
		if (!tmp)
			return (0);
		len = ft_strlen(tmp);
		free(tmp);
		return (len);
	}
	i = 0;
	while (s->env && s->env[i])
	{
		if (ft_strncmp(s->env[i], name, name_len) == 0
			&& s->env[i][name_len] == '=')
			return (ft_strlen(s->env[i] + name_len + 1));
		i++;
	}
	return (0);
}

int	get_new_size(const char *input, t_shell_state *s)
{
	int	size;
	int	i;
	int	name_len;

	size = 0;
	i = 0;
	while (input && input[i])
	{
		if (input[i] == '$')
		{
			name_len = get_var_name_length(input + i + 1);
			if (name_len > 0)
			{
				size += get_var_value_size(input + i + 1, name_len,
						s);
				i += name_len + 1;
				continue ;
			}
		}
		size++;
		i++;
	}
	return (size + 1);
}
