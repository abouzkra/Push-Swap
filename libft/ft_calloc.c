/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abouzkra <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 15:22:06 by abouzkra          #+#    #+#             */
/*   Updated: 2025/10/27 09:15:07 by abouzkra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	char	*res;
	size_t	size_max;

	if (nmemb == 0 || size == 0)
	{
		res = (char *)malloc(1);
		if (!res)
			return (0);
		res[0] = '\0';
		return ((void *)res);
	}
	size_max = ~(0);
	if (size > size_max / nmemb)
		return (0);
	res = (char *)malloc(size * nmemb);
	if (!res)
		return (0);
	ft_bzero(res, size * nmemb);
	return (res);
}
