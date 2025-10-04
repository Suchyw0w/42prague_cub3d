/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_utils_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gabtan <gabtan@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/14 12:47:37 by osuchane          #+#    #+#             */
/*   Updated: 2023/11/19 11:39:16 by gabtan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cube.h"

int	ft_atoi(const char *str)
{
	int	val;
	int	x;
	int	neg;

	val = 0;
	x = 0;
	neg = 1;
	while ((str[x] >= 9 && str[x] <= 13) || str[x] == 32)
	{
		x++;
	}
	if (str[x] == '-')
	{
		neg = -1;
		x++;
	}
	else if (str[x] == '+')
		x++;
	while (str[x] >= '0' && str[x] <= '9')
	{
		val = val * 10 + str[x] - 48;
		x++;
	}
	return (val * neg);
}

char	*ft_substr(char *s, int start, int len)
{
	char	*substr;
	int		i;

	i = 0;
	if (!s)
		return (NULL);
	if (start > ft_strlen(s))
		return (ft_strdup(""));
	substr = (char *)malloc(sizeof(char) * (len + 1));
	if (!substr)
		return (0);
	while (i < len && s[i + start] != '\0')
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}

static int	ft_char_equals_set(char c, const char *set)
{
	while (*set)
		if (c == *set++ || c == '\n')
			return (0);
	return (1);
}

char	*ft_strtrim(char *s1, char *set)
{
	int		start;
	int		end;
	char	*new;

	if (!s1)
		return (0);
	if (!set)
		return (ft_strdup(s1));
	start = 0;
	end = ft_strlen(s1);
	while (ft_char_equals_set(s1[start], set) == 0)
		start++;
	if (start == ft_strlen(s1))
	{
		new = ft_strdup("");
		if (!new)
			return (0);
		else
			return (new);
	}
	while (ft_char_equals_set(s1[end - 1], set) == 0)
		end--;
	new = ft_substr(s1, start, end - start);
	return (new);
}
