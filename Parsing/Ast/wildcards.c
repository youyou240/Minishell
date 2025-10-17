/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alrighi <alrighi@student.42.ch>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-30 19:23:45 by alrighi           #+#    #+#             */
/*   Updated: 2025-09-30 19:23:45 by alrighi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	match_pattern(char *str, char *pattern)
{
	if (*pattern == '\0')
		return (*str == '\0');
	if (*pattern == '*')
	{
		while (*pattern == '*')
			pattern++;
		if (*pattern == '\0')
			return (1);
		while (*str)
		{
			if (match_pattern(str, pattern))
				return (1);
			str++;
		}
		return (match_pattern(str, pattern));
	}
	if (*str != '\0' && *str == *pattern)
		return (match_pattern(str + 1, pattern + 1));
	return (0);
}

static int	is_visible_match(struct dirent *entry, char *pattern)
{
	if (!match_pattern(entry->d_name, pattern))
		return (0);
	if (entry->d_name[0] == '.' && pattern[0] != '.')
		return (0);
	return (1);
}

static int	store_match(char ***result, int *count, char *name)
{
	char	**tmp;

	if (*count == 0)
	{
		free(*result);
		*result = malloc(sizeof(char *) * 2);
		if (!*result)
			return (0);
	}
	else
	{
		tmp = ft_realloc(*result, *count);
		if (!tmp)
			return (0);
		*result = tmp;
	}
	(*result)[*count] = ft_add_space(ft_strdup(name), 1);
	if (!(*result)[*count])
		return (0);
	(*count)++;
	(*result)[*count] = NULL;
	return (1);
}

static char	**find_matches(DIR *dir, char *pattern)
{
	struct dirent	*entry;
	char			**result;
	int				count;

	count = 0;
	result = malloc(sizeof(char *) * 1);
	if (!result)
		return (NULL);
	result[0] = NULL;
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (is_visible_match(entry, pattern))
		{
			if (!store_match(&result, &count, entry->d_name))
				return (free_argv(result), NULL);
		}
		entry = readdir(dir);
	}
	return (result);
}

char	**expand_wildcards(char *pattern)
{
	DIR		*dir;
	char	**result;

	dir = opendir(".");
	if (!dir)
		return (NULL);
	result = find_matches(dir, pattern);
	closedir(dir);
	if (!result)
	{
		result = malloc(sizeof(char *) * 2);
		if (!result)
			return (NULL);
		result[0] = ft_strdup(pattern);
		if (!result[0])
			return (free(result), NULL);
		result[1] = NULL;
		return (result);
	}
	return (result);
}
