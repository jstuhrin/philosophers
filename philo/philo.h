/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   philo.h                                             :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:16:04 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:16:11 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <unistd.h>
# include <stdbool.h>
# include <limits.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_philo
{
	int				num_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				time_to_think;
	int				meals_to_eat;
	long			starttime;
	long			time_last_meal;
	pthread_mutex_t	lock_time_last_meal;
	bool			lock_time_last_meal_initialized;
	int				meals_eaten;
	pthread_mutex_t	lock_meals_eaten;
	bool			lock_meals_eaten_initialized;
	int				self;
	int				right_fork;
	int				left_fork;
	pthread_mutex_t	*forks;
	pthread_mutex_t	*writing;
	bool			*sim_over;
	pthread_mutex_t	*lock_sim_over;
}	t_philo;

typedef struct s_data
{
	int				num_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				time_to_think;
	int				meals_to_eat;
	long			starttime;
	pthread_t		*threads;
	pthread_t		thanatos;
	pthread_mutex_t	*forks;
	bool			forks_initialized;
	pthread_mutex_t	writing;
	bool			writing_initialized;
	t_philo			**philos;
	bool			sim_over;
	pthread_mutex_t	lock_sim_over;
	bool			lock_sim_over_initialized;
}	t_data;

int		parse(int argc, char **argv, t_data *data);
int		launch_philosophers(t_data *data);
void	free_all(t_data *data);
void	destroy_mutexes(t_data *data);
int		initialize(t_data *data);
int		launch_thanatos(t_data *data);
long	get_elapsed_time(long time);
long	get_time(void);
void	print_status(t_philo *philo, char *status);
bool	check_sim_over(t_philo *philo);
void	philo_eat_sleep(t_philo *philo);
void	philo_think(t_philo *philo);
int		init_mutexes_philo(t_data *data, int i);

#endif
