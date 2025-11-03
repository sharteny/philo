/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 11:47:48 by sharteny          #+#    #+#             */
/*   Updated: 2025/11/01 11:47:51 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_action(t_philo *p, char *action)
{
	long	time;

	pthread_mutex_lock(&p->data->print_lock);
	if (!p->data->dead)
	{
		time = get_time_in_millisec() - p->data->start_time;
		printf("%ld %d %s\n", time, p->id, action);
	}
	pthread_mutex_unlock(&p->data->print_lock);
}

void	norm_eat(t_philo *ph)
{
	print_action(ph, "has taken a fork");
	ft_usleep(ph->data->time_to_die, ph->data);
	someone_died(ph);
}

void	routine_eat(t_philo *ph)
{
	if (ph->left_fork == ph->right_fork)
	{
		norm_eat(ph);
		return ;
	}
	if (ph->id % 2 == 0)
	{
		pthread_mutex_lock(ph->right_fork);
		print_action(ph, "has taken a fork");
		pthread_mutex_lock(ph->left_fork);
		print_action(ph, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(ph->left_fork);
		print_action(ph, "has taken a fork");
		pthread_mutex_lock(ph->right_fork);
		print_action(ph, "has taken a fork");
	}
	print_action(ph, "is eating");
	ph->last_meal = get_time_in_millisec();
	ft_usleep(ph->data->time_to_eat, ph->data);
	ph->meals_eaten++;
	pthread_mutex_unlock(ph->left_fork);
	pthread_mutex_unlock(ph->right_fork);
}

void	routine_sleep_think(t_philo *ph)
{
	print_action(ph, "is sleeping");
	ft_usleep(ph->data->time_to_sleep, ph->data);
	print_action(ph, "is thinking");
}

void	*routine(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	if (p->id % 2 == 0)
		usleep(100);
	while (!p->data->dead)
	{
		routine_eat(p);
		if (p->data->dead)
			break ;
		routine_sleep_think(p);
	}
	return (NULL);
}
