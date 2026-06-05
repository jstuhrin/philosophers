/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   philosophers.c                                      :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:17:54 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:18:04 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	philo_wait(t_philo *philo, long wait_period)
{
	long	start;

	start = get_time();
	while (1)
	{
		if (check_sim_over(philo))
		{
			return ;
		}
		if (get_elapsed_time(start) >= wait_period)
		{
			return ;
		}
		usleep(500);
	}
}

static void	grab_fork(t_philo *philo)
{
	if (philo->right_fork > philo->left_fork)
	{
		pthread_mutex_lock(&philo->forks[philo->right_fork]);
		print_status(philo, "has taken right fork");
		pthread_mutex_lock(&philo->forks[philo->left_fork]);
		print_status(philo, "has taken left fork");
	}
	else
	{
		pthread_mutex_lock(&philo->forks[philo->left_fork]);
		print_status(philo, "has taken left fork");
		pthread_mutex_lock(&philo->forks[philo->right_fork]);
		print_status(philo, "has taken right fork");
	}
}

void	philo_eat_sleep(t_philo *philo)
{
	grab_fork(philo);
	pthread_mutex_lock(&philo->lock_time_last_meal);
	philo->time_last_meal = get_time();
	pthread_mutex_unlock(&philo->lock_time_last_meal);
	if (check_sim_over(philo) == true)
	{
		pthread_mutex_unlock(&philo->forks[philo->right_fork]);
		pthread_mutex_unlock(&philo->forks[philo->left_fork]);
		return ;
	}
	print_status(philo, "is eating");
	philo_wait(philo, philo->time_to_eat);
	pthread_mutex_lock(&philo->lock_meals_eaten);
	philo->meals_eaten += 1;
	pthread_mutex_unlock(&philo->lock_meals_eaten);
	pthread_mutex_unlock(&philo->forks[philo->right_fork]);
	pthread_mutex_unlock(&philo->forks[philo->left_fork]);
	print_status(philo, "is sleeping");
	philo_wait(philo, philo->time_to_sleep);
}

void	philo_think(t_philo *philo)
{
	print_status(philo, "is thinking");
	philo_wait(philo, philo->time_to_think);
}
