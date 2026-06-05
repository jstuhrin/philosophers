/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   initialize.c                                        :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:16:41 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:16:52 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_data(t_data *data)
{
	data->threads = NULL;
	data->forks = NULL;
	data->philos = NULL;
	data->sim_over = false;
	data->writing_initialized = false;
	data->lock_sim_over_initialized = false;
	data->forks_initialized = false;
	if (data->num_philos % 2 == 1)
	{
		data->time_to_think = (data->time_to_die
				- (data->time_to_eat + data->time_to_sleep)) * 0.8;
	}
	else
	{
		data->time_to_think = (data->time_to_die
				- (data->time_to_eat + data->time_to_sleep)) * 0.2;
	}
}

static int	init_mutexes(t_data *data)
{
	int	i;

	if (pthread_mutex_init(&data->writing, NULL) != 0)
		return (-1);
	data->writing_initialized = true;
	if (pthread_mutex_init(&data->lock_sim_over, NULL) != 0)
		return (-1);
	data->lock_sim_over_initialized = true;
	data->forks = malloc(data->num_philos * sizeof(pthread_mutex_t));
	if (data->forks == NULL)
		return (write(2, "ERROR: memory allocation failed\n", 32), -1);
	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->forks[i]);
			return (write(2, "ERROR: failed to create mutex\n", 30), -1);
		}
		data->forks_initialized = true;
		i++;
	}
	return (0);
}

static int	make_philos(t_data *data)
{
	int	i;

	data->philos = malloc(data->num_philos * sizeof(t_philo *));
	if (data->philos == NULL)
	{
		return (-1);
	}
	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i] = malloc(sizeof(t_philo));
		if (data->philos[i] == NULL)
		{
			while (--i >= 0)
			{
				free(data->philos[i]);
			}
			free(data->philos);
			data->philos = NULL;
			return (-1);
		}
		i++;
	}
	return (0);
}

static int	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		data->philos[i]->num_philos = data->num_philos;
		data->philos[i]->time_to_die = data->time_to_die;
		data->philos[i]->time_to_eat = data->time_to_eat;
		data->philos[i]->time_to_sleep = data->time_to_sleep;
		data->philos[i]->time_to_think = data->time_to_think;
		data->philos[i]->meals_to_eat = data->meals_to_eat;
		data->philos[i]->self = i + 1;
		data->philos[i]->right_fork = data->philos[i]->self % data->num_philos;
		data->philos[i]->left_fork = data->philos[i]->self - 1;
		data->philos[i]->meals_eaten = 0;
		data->philos[i]->forks = data->forks;
		data->philos[i]->writing = &data->writing;
		data->philos[i]->sim_over = &data->sim_over;
		data->philos[i]->lock_sim_over = &data->lock_sim_over;
		if (init_mutexes_philo(data, i) == -1)
			return (-1);
		i++;
	}
	return (0);
}

int	initialize(t_data *data)
{
	init_data(data);
	if (init_mutexes(data) == -1)
	{
		return (-1);
	}
	if (make_philos(data) == -1)
	{
		return (-1);
	}
	if (init_philos(data) == -1)
	{
		return (-1);
	}
	return (0);
}
