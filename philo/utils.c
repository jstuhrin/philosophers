/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   utils.c                                             :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:18:12 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:18:13 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time(void)
{
	struct timeval	current;
	long			starttime;

	gettimeofday(&current, NULL);
	starttime = (current.tv_sec * 1000) + (current.tv_usec / 1000);
	return (starttime);
}

long	get_elapsed_time(long time)
{
	struct timeval	current;
	long			elapsed_time;

	gettimeofday(&current, NULL);
	elapsed_time = (current.tv_sec * 1000) + (current.tv_usec / 1000) - time;
	return (elapsed_time);
}

void	print_status(t_philo *philo, char *status)
{
	pthread_mutex_lock(philo->writing);
	printf("%ld %d %s\n",
		get_elapsed_time(philo->starttime),
		philo->self,
		status);
	pthread_mutex_unlock(philo->writing);
}

bool	check_sim_over(t_philo *philo)
{
	bool	sim_over;
	bool	i_am_dead;

	pthread_mutex_lock(&philo->lock_time_last_meal);
	i_am_dead = get_elapsed_time(philo->time_last_meal) > philo->time_to_die;
	pthread_mutex_unlock(&philo->lock_time_last_meal);
	pthread_mutex_lock(philo->lock_sim_over);
	sim_over = *philo->sim_over;
	pthread_mutex_unlock(philo->lock_sim_over);
	return (sim_over || i_am_dead);
}

int	init_mutexes_philo(t_data *data, int i)
{
	data->philos[i]->lock_time_last_meal_initialized = false;
	data->philos[i]->lock_meals_eaten_initialized = false;
	if (pthread_mutex_init(&data->philos[i]->lock_time_last_meal, NULL) != 0)
		return (-1);
	data->philos[i]->lock_time_last_meal_initialized = true;
	if (pthread_mutex_init(&data->philos[i]->lock_meals_eaten, NULL) != 0)
		return (-1);
	data->philos[i]->lock_meals_eaten_initialized = true;
	return (0);
}
