/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gameLoop.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlippelt <dlippelt@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 15:37:13 by dlippelt          #+#    #+#             */
/*   Updated: 2025/08/07 16:36:14 by dlippelt         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gameLoop.hpp"

static bool	letterTriedBefore( const Session& s, char letter )
{
	for(const auto& e : s.getLettersTried())
	{
		if (e == letter)
			return (true);
	}
	return (false);
}

static void	printWord( const Session& s )
{
	std::cout << "The word: ";
	for (std::size_t i {}; i < s.getWordLength(); i++)
	{
		if (s.getLetterState(i))
			std::cout << s.getWord()[i];
		else
			std::cout << "_";
	}

	std::cout << "\tWrong guesses: " << std::string(s.getGuessesLeft(), '+');
	for(const auto& e : s.getWrongGuesses())
		std::cout << e;

	std::cout << std::endl;
}

char	getLetter( const Session& s )
{
	char	letter {};

	while (true)
	{
		printWord(s);
		std::cout << "Enter your next letter: ";
		std::cin >> letter;
		if (letter >= 'A' && letter <= 'Z')
			letter += 32;
		if (letterTriedBefore(s, letter))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "You already guessed that.  Try again.\n" << std::endl;
			continue ;
		}
		if (!std::cin || letter < 'a' || letter > 'z')
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "That wasn't a valid input.  Try again.\n" << std::endl;
			continue ;
		}
		break ;
	}

	return (letter);
}

bool	gameOver( const Session& s )
{
	if (!s.getGuessesLeft())
	{
		std::cout << "You lost!  The word was: " << s.getWord() << std::endl;
		return (true);
	}

	if (s.getWordLength() == s.getNumLettersGuessed())
	{
		std::cout << "Congratulations, you won!  The word was: " << s.getWord() << std::endl;
		return (true);
	}

	return (false);
}
