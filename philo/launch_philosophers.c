/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   launch_philosophers.c                               :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:17:15 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:17:17 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	single_philo(t_philo *philo)
{
	pthread_mutex_lock(&philo->forks[philo->right_fork]);
	print_status(philo, "has taken a fork");
	while (1)
	{
		if (check_sim_over(philo))
		{
			pthread_mutex_unlock(&philo->forks[philo->right_fork]);
			break ;
		}
		usleep(50);
	}
}

static void	odd_philo(t_philo *philo)
{
	while (1)
	{
		if (check_sim_over(philo))
			break ;
		philo_eat_sleep(philo);
		if (check_sim_over(philo))
			break ;
		philo_think(philo);
	}
}

static void	even_philo(t_philo *philo)
{
	usleep(1000);
	while (1)
	{
		if (check_sim_over(philo))
			break ;
		philo_think(philo);
		if (check_sim_over(philo))
			break ;
		philo_eat_sleep(philo);
	}
}

static void	*philo_function(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->num_philos == 1)
	{
		single_philo(philo);
	}
	else if (philo->self % 2 == 1)
	{
		odd_philo(philo);
	}
	else
	{
		even_philo(philo);
	}
	return (NULL);
}

int	launch_philosophers(t_data *data)
{
	int	i;

	data->threads = malloc(data->num_philos * sizeof(pthread_t));
	if (data->threads == NULL)
		return (write(2, "ERROR: memory allocation failed\n", 32), -1);
	data->starttime = get_time();
	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i]->time_last_meal = data->starttime;
		data->philos[i]->starttime = data->starttime;
		if (pthread_create(&data->threads[i], NULL,
				philo_function, data->philos[i]) != 0)
		{
			pthread_mutex_lock(&data->lock_sim_over);
			data->sim_over = true;
			pthread_mutex_unlock(&data->lock_sim_over);
			while (--i >= 0)
				pthread_join(data->threads[i], NULL);
			return (write(2, "ERROR: failed to create thread\n", 31), -1);
		}
		i++;
	}
	return (0);
}
