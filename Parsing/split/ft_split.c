/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:24:17 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:24:17 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*ft_get_symb(char *next_word, int *len)
{
	char	*final;
	int		j;

	j = 0;
	if (next_word[*len] == '(' || next_word[*len] == ')')
	{
		final = ft_strduplen(&next_word[*len], 1);
		if (!final)
			return (NULL);
		*len += 1;
		return (final);
	}
	while (next_word[*len + j] == next_word[*len + j + 1] && next_word[*len
			+ j])
		j++;
	final = ft_strduplen(&next_word[*len], j + 1);
	if (!final)
		return (NULL);
	*len += j + 1;
	return (final);
}

static char	*ft_get_var(char *next_word, int *len)
{
	char	*final;
	int		i;

	i = 1;
	if (next_word[*len + i] == '?')
		return (*len += 2, ft_strdup("$?"));
	while (ft_isalnum(next_word[*len + i]))
		i++;
	if (i == 1)
		return (*len += 1, ft_strdup("$"));
	final = ft_strduplen(&next_word[*len], i);
	if (!final)
		return (NULL);
	if (next_word[*len - 1] == ' ')
		final = ft_add_space(final, 1);
	*len += i;
	return (final);
}

static char	*ft_get_word(char *next_word, int *len)
{
	char	c;
	char	*final;
	int		j;

	c = 0;
	if (!next_word[*len])
		return (NULL);
	j = ft_find_next_word(&next_word[*len], &c);
	if (c || !j)
		return (NULL);
	if (next_word[*len + j] == '$' && !next_word[*len + j + 1])
		j++;
	final = ft_strduplen(&next_word[*len], j);
	if (!final)
		return (NULL);
	if (*len != 0 && next_word[*len - 1] == ' ')
		final = ft_add_space(final, 1);
	*len += j;
	return (final);
}

static char	*ft_get_next_word(char *next_word, int *len)
{
	while (next_word[*len] && ft_setchar(next_word[*len], "\a\b\t\n\v\f\r "))
		*len += 1;
	if (next_word[*len] && ft_setchar(next_word[*len], "$"))
		return (ft_get_var(next_word, len));
	if (next_word[*len] && ft_setchar(next_word[*len], "|<>&()"))
		return (ft_get_symb(next_word, len));
	return (ft_get_word(next_word, len));
}

char	**ms_split(char *s, int i)
{
	char	**tab;
	int		len;

	tab = (char **)malloc(sizeof(char *) * 2);
	if (!tab)
		return (NULL);
	tab[1] = NULL;
	len = 0;
	while (s[len])
	{
		tab[i] = ft_get_next_word(s, &len);
		if (!tab[i] && s[len])
			return (free_argv(tab), NULL);
		if (s[len])
		{
			tab = ft_realloc(tab, i + 1);
			if (!tab)
				return (NULL);
		}
		i++;
	}
	if (tab[0] && tab[0][0] == ' ')
		tab[0] = ft_rem_space(tab[0], 1);
	return (tab);
}
