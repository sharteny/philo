/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sharteny <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:09:40 by sharteny          #+#    #+#             */
/*   Updated: 2025/08/29 13:09:42 by sharteny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>

typedef struct s_philo	t_philo;

typedef struct s_data
{
	int				n_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	int				dead;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	t_philo			*philos;
}	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_t		thread;
	t_data			*data;

}	t_philo;

int			ft_atoi(const char *str);
int			init_data(t_data *data, int argc, char **argv);
int			init_forks(t_data *data);
int			init_philos(t_data *data);
long int	get_time_in_millisec(void);
int			start_threads(t_data *data, void *(*routine)(void *));
int			someone_died(t_philo *ph);
int			check_meals(t_data *data);
void		*monitor(void *arg);
void		cleanup(t_data *data);
void		print_action(t_philo *p, char *action);
void		routine_eat(t_philo *ph);
void		routine_sleep_think(t_philo *ph);
int			ft_usleep(long int time, t_data *data);
void		*routine(void *arg);
void		norm_eat(t_philo *ph);

#endif
