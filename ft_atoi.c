/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:09:19 by sharteny          #+#    #+#             */
/*   Updated: 2025/08/29 13:09:21 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_atoi(const char *str)
{
	long	n;
	int		i;

	i = 0;
	n = 0;
	if (!str || !str[0])
		return (-1);
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == ' ')
		i++;
	if (str[i] == '-')
		return (-1);
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		n = n * 10 + (str[i] - '0');
		if (n > INT_MAX)
			return (-1);
		i++;
	}
	return ((int)n);
}

long int	get_time_in_millisec(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

int	someone_died(t_philo *ph)
{
	print_action(ph, "unfortunately (or not) died");
	ph->data->dead = 1;
	return (1);
}

int	check_meals(t_data *data)
{
	int	i;

	if (data->must_eat == -1)
		return (0);
	i = 0;
	while (i < data->n_philo)
	{
		if (data->philos[i].meals_eaten < data->must_eat)
			return (0);
		i++;
	}
	data->dead = 1;
	return (1);
}

void	*monitor(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (!data->dead)
	{
		i = 0;
		while (i < data->n_philo)
		{
			if (get_time_in_millisec() - data->philos[i].last_meal > \
data->time_to_die)
			{
				someone_died(&data->philos[i]);
				return (NULL);
			}
			i++;
		}
		if (check_meals(data))
			return (NULL);
		usleep(100);
	}
	return (NULL);
}
