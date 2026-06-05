/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   free_all.c                                          :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:16:30 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:16:32 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	destroy_mutexes(t_data *data)
{
	int	i;

	if (data->forks_initialized == true)
	{
		i = 0;
		while (i < data->num_philos)
			pthread_mutex_destroy(&data->forks[i++]);
	}
	if (data->writing_initialized == true)
		pthread_mutex_destroy(&data->writing);
	if (data->lock_sim_over_initialized == true)
		pthread_mutex_destroy(&data->lock_sim_over);
	i = 0;
	if (data->philos != NULL)
	{
		while (i < data->num_philos)
		{
			if (data->philos[i]->lock_time_last_meal_initialized == true)
				pthread_mutex_destroy(&data->philos[i]->lock_time_last_meal);
			if (data->philos[i]->lock_meals_eaten_initialized == true)
				pthread_mutex_destroy(&data->philos[i]->lock_meals_eaten);
			i++;
		}
	}
}

void	free_all(t_data *data)
{
	int	i;

	destroy_mutexes(data);
	free(data->threads);
	free(data->forks);
	if (data->philos != NULL)
	{
		i = 0;
		while (i < data->num_philos)
		{
			free(data->philos[i]);
			i++;
		}
		free(data->philos);
	}
}
