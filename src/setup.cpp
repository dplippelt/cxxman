/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlippelt <dlippelt@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 15:41:46 by dlippelt          #+#    #+#             */
/*   Updated: 2025/08/07 16:49:17 by dlippelt         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "setup.hpp"

std::size_t	getMaxGuesses()
{
	std::size_t	max_guesses {};

	while (true)
	{
		std::cout << "What should the maximum number of guesses be? ";
		std::cin >> max_guesses;
		if (!max_guesses || max_guesses > 26)
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Number of guesses must be between 1 and 26. Try again." << std::endl;
			continue ;
		}
		if (!std::cin)
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Try again." << std::endl;
			continue ;
		}
		break ;
	}
	std::cout << std::endl;
	return (max_guesses);
}
