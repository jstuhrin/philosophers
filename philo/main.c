/* ************************************************************************** */
/*                                                                            */
/*                                                         ::::::::           */
/*   main.c                                              :+:    :+:           */
/*                                                      +:+                   */
/*   By: jstuhrin <jstuhrin@student.codam.nl>          +#+                    */
/*                                                    +#+                     */
/*   Created: 2025/07/20 16:17:38 by jstuhrin       #+#    #+#                */
/*   Updated: 2025/07/20 16:17:39 by jstuhrin       ########   odam.nl        */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data	data;	

	if (parse(argc, argv, &data) == -1)
		return (-1);
	if (data.num_philos == 0)
		return (0);
	if (initialize(&data) == -1)
	{
		free_all(&data);
		return (-1);
	}
	if (launch_philosophers(&data) == -1)
	{
		free_all(&data);
		return (-1);
	}
	if (launch_thanatos(&data) == -1)
	{
		free_all(&data);
		return (-1);
	}
	free_all(&data);
	return (0);
}
