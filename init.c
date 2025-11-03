/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 13:33:44 by sharteny          #+#    #+#             */
/*   Updated: 2025/10/20 13:33:50 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->n_philo);
	if (!data->forks)
		return (1);
	i = 0;
	while (i < data->n_philo)
	{
		pthread_mutex_init(&data->forks[i], NULL);
		i++;
	}
	pthread_mutex_init(&data->print_lock, NULL);
	return (0);
}

int	init_data(t_data *data, int argc, char **argv)
{
	data->n_philo = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	data->must_eat = -1;
	data->dead = 0;
	if (argc == 6)
		data->must_eat = ft_atoi(argv[5]);
	if (data->n_philo <= 0 || data->time_to_die <= 0 || data->time_to_eat <= 0 \
	|| data->time_to_sleep <= 0 || (argc == 6 && data->must_eat <= 0))
	{
		printf("Error: invalid arguments\n");
		return (1);
	}
	return (0);
}

int	init_philos(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->n_philo);
	if (!data->philos)
		return (1);
	data->start_time = get_time_in_millisec();
	i = 0;
	while (i < data->n_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal = data->start_time;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->n_philo];
		data->philos[i].data = data;
		i++;
	}
	return (0);
}

int	ft_usleep(long int time, t_data *data)
{
	long int	start_time;

	start_time = get_time_in_millisec();
	while ((get_time_in_millisec() - start_time) < time)
	{
		if (data->dead)
			break ;
		usleep(100);
	}
	return (1);
}
