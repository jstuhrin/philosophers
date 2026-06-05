/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   launch_thanatos.c                                   :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:17:28 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:17:29 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	end_dinner(t_data *data, int i, bool death, bool error)
{
	int	j;

	pthread_mutex_lock(&data->lock_sim_over);
	data->sim_over = true;
	pthread_mutex_unlock(&data->lock_sim_over);
	j = 0;
	while (j < data->num_philos)
	{
		pthread_join(data->threads[j], NULL);
		j++;
	}
	if (error == true)
		printf("ERROR: failed to create thread\n");
	else if (death == true)
		printf("%ld %d has died\n", get_elapsed_time(data->starttime), i + 1);
	else
		printf("%ld every philosopher has eaten %d meals\n",
			get_elapsed_time(data->starttime), data->meals_to_eat);
}

static void	check_mutexes(t_data *data,
	int i,
	bool *eaten_enough,
	long *elapsed_time)
{
	pthread_mutex_lock(&data->philos[i]->lock_time_last_meal);
	*elapsed_time = get_elapsed_time(data->philos[i]->time_last_meal);
	pthread_mutex_unlock(&data->philos[i]->lock_time_last_meal);
	pthread_mutex_lock(&data->philos[i]->lock_meals_eaten);
	if (data->meals_to_eat == -1
		|| data->philos[i]->meals_eaten < data->meals_to_eat)
	{
		*eaten_enough = false;
	}
	pthread_mutex_unlock(&data->philos[i]->lock_meals_eaten);
}

static void	check_if_sim_over(t_data *data)
{
	long	elapsed_time;
	int		i;
	bool	eaten_enough;

	while (1)
	{
		eaten_enough = true;
		i = 0;
		while (i < data->num_philos)
		{
			check_mutexes(data, i, &eaten_enough, &elapsed_time);
			if (elapsed_time >= data->time_to_die)
			{
				end_dinner(data, i, true, false);
				return ;
			}
			i++;
		}
		if (eaten_enough == true)
		{
			end_dinner(data, i, false, false);
			return ;
		}
		usleep(5);
	}
}

static void	*thanatos_function(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	check_if_sim_over(data);
	return (NULL);
}

int	launch_thanatos(t_data *data)
{
	if (pthread_create(&data->thanatos, NULL, thanatos_function, data) != 0)
	{
		end_dinner(data, -1, false, true);
		return (-1);
	}
	pthread_join(data->thanatos, NULL);
	return (0);
}
