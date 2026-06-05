/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   parse.c                                             :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:17:46 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:17:47 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	check_num_args(int argc, bool *error)
{
	if (argc != 5 && argc != 6)
	{
		write(1, "ERROR: philo needs 4 or 5 args\n", 31);
		*error = true;
	}
}

static int	parse_arg(char *arg, bool *error)
{
	int	n;

	n = 0;
	if (*arg == '0' && *(arg + 1) != '\0')
	{
		write (1, "ERROR: leading zero\n", 20);
		return (*error = true, -1);
	}
	while (*arg != '\0')
	{
		if (*arg < '0' || *arg > '9')
		{
			write(1, "ERROR: only chars '0' through '9'\n", 34);
			return (*error = true, -1);
		}
		if (n > (INT_MAX - (*arg - '0')) / 10)
		{
			write(1, "ERROR: int overflow\n", 20);
			return (*error = true, -1);
		}
		n = n * 10 + (*arg - '0');
		arg++;
	}
	return (n);
}

int	parse(int argc, char **argv, t_data *data)
{
	bool	error;

	error = false;
	check_num_args(argc, &error);
	if (error == true)
		return (-1);
	data->num_philos = parse_arg(argv[1], &error);
	if (error == true)
		return (-1);
	data->time_to_die = parse_arg(argv[2], &error);
	if (error == true)
		return (-1);
	data->time_to_eat = parse_arg(argv[3], &error);
	if (error == true)
		return (-1);
	data->time_to_sleep = parse_arg(argv[4], &error);
	if (error == true)
		return (-1);
	if (argc == 6)
		data->meals_to_eat = parse_arg(argv[5], &error);
	else
		data->meals_to_eat = -1;
	if (error == true)
		return (-1);
	return (0);
}
