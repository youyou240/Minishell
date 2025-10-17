/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:24:12 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:24:12 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_setchar(char c, char *set)
{
	int	i;

	i = 0;
	while (c != set[i] && set[i])
		i++;
	if (c == set[i])
		return (1);
	return (0);
}

char	*ft_charcat(char *str, char c)
{
	char	*final;
	int		i;

	i = -1;
	if (!str)
		return (NULL);
	final = malloc(sizeof(char) * (ft_strlen(str) + 2));
	if (!final)
		return (free(str), NULL);
	while (str[++i])
		final[i] = str[i];
	if (c)
		final[i++] = c;
	final[i] = 0;
	return (free(str), final);
}

char	*ft_add_space(char *str, int fri)
{
	int		i;
	char	*result;
	int		size;

	size = ft_strlen(str) + 2;
	result = malloc(sizeof(char) * size);
	if (!result)
		return (NULL);
	i = -1;
	result[0] = ' ';
	while (str[++i])
		result[i + 1] = str[i];
	result[i + 1] = 0;
	if (fri)
		free(str);
	return (result);
}

char	**ft_realloc(char **tab, int i)
{
	char	**new;
	int		j;

	j = -1;
	new = malloc(sizeof(char *) * (i + 2));
	if (!new)
		return (free_argv(tab), NULL);
	while (++j < i)
	{
		new[j] = ft_strdup(tab[j]);
		if (!new)
			return (free_argv(tab), free_argv(new), NULL);
	}
	new[j] = NULL;
	new[j + 1] = NULL;
	return (free_argv(tab), new);
}

int	ft_find_next_word(char *next_word, char *c)
{
	int	j;

	j = 0;
	if (!next_word[j])
		return (j);
	while ((next_word[j] && (!(*c) && !ft_setchar(next_word[j],
					"|<>&()$ \a\b\t\n\v\f\r"))) || *c)
	{
		if ((next_word[j] == 34 || next_word[j] == 39))
		{
			if (*c == 0)
				*c = next_word[j];
			else if (next_word[j] == *c)
			{
				*c = 0;
				return (j + 1);
			}
		}
		j++;
	}
	return (j);
}
