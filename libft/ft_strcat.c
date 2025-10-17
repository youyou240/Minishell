/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcat.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shvalma <marvin@42lausanne.ch>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 10:39:06 by shvalma           #+#    #+#             */
/*   Updated: 2024/10/24 10:39:11 by shvalma          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_strcat(char *dest, const char *src)
{
	int	i;
	int	j;

	i = 0;
	j = -1;
	if (!src || !dest)
		return ;
	while (dest[i])
		i++;
	while (src[++j])
		dest[i++] = src[j];
	dest[i] = 0;
}
