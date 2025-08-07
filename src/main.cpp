/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlippelt <dlippelt@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 13:47:06 by dlippelt          #+#    #+#             */
/*   Updated: 2025/08/07 16:26:09 by dlippelt         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <random>
#include <vector>
#include <limits>
#include "Session.hpp"
#include "gameLoop.hpp"
#include "setup.hpp"

int	main( void )
{
	std::cout << "Welcome to C++man (a variant of Hangman)\n";
	std::cout << "To win: guess the word. To lose: run out of pluses.\n" << std::endl;

	Session	s { getMaxGuesses() };
	char	letter {};

	while (!gameOver(s))
	{
		letter = getLetter(s);
		s.checkLetter(letter);
		std::cout << std::endl;
	}

	return (0);
}
