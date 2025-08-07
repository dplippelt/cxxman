/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Session.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlippelt <dlippelt@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:32:14 by dlippelt          #+#    #+#             */
/*   Updated: 2025/08/07 16:33:01 by dlippelt         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Session.hpp"

/* ======================= Constructors & Destructos ======================= */

Session::~Session() = default;

Session::Session()
	: m_word { WordList::getRandomWord() }
	, m_word_length { m_word.length() }
	, m_guesses_left { 6 }
{
	m_letter_states.resize(m_word_length);
}

Session::Session( std::size_t max_guesses )
	: m_word { WordList::getRandomWord() }
	, m_word_length { m_word.length() }
	, m_guesses_left { max_guesses }
{
	m_letter_states.resize(m_word_length);
}

Session::Session( const Session& ) = default;





/* ======================= Namespaces ======================= */

namespace WordList
{
	std::vector<std::string_view> words { "mystery", "broccoli", "account", "almost", "spaghetti", "opinion", "beautiful", "distance", "luggage" };

	std::string_view	getRandomWord()
	{
		std::random_device				rd {};
		std::mt19937					gen {rd()};
		std::uniform_int_distribution	dis {0, 8};

		return (words[dis(gen)]);
	}
}





/* ======================= Getters ======================= */

std::string_view	Session::getWord( void ) const
{
	return (m_word);
}

std::size_t	Session::getWordLength( void ) const
{
	return (m_word_length);
}

std::size_t	Session::getNumLettersGuessed( void ) const
{
	return (m_num_letters_guessed);
}

std::size_t	Session::getGuessesLeft( void ) const
{
	return (m_guesses_left);
}

bool	Session::getLetterState( std::size_t index ) const
{
	return (m_letter_states[index]);
}

const std::vector<char>	Session::getLettersTried( void ) const
{
	return(m_letters_tried);
}

const std::vector<char>	Session::getWrongGuesses( void ) const
{
	return (m_wrong_guesses);
}





/* ======================= Setters ======================= */

void	Session::changeLetterState( std::size_t index )
{
	m_letter_states[index] = !m_letter_states[index];
}

void	Session::updateNumLettersGuessed( std::size_t nmatches )
{
	m_num_letters_guessed += nmatches;
}

void	Session::updateGuessesLeft( void )
{
	if (m_guesses_left)
		m_guesses_left--;
}

void	Session::trackTriedLetter( char letter )
{
	m_letters_tried.push_back(letter);
}

void	Session::trackWrongGuesses( char letter )
{
	m_wrong_guesses.push_back(letter);
}





/* ======================= Class Behavior ======================= */

void	Session::checkLetter( char letter )
{
	std::size_t	nmatches {};

	for (std::size_t i {}; i < getWordLength(); i++)
	{
		if (getWord()[i] == letter)
		{
			changeLetterState(i);
			nmatches++;
		}
	}
	updateNumLettersGuessed(nmatches);
	trackTriedLetter(letter);
	if (nmatches)
		std::cout << "Yes, '" << letter << "' is in the word!" << std::endl;
	else
	{
		std::cout << "No, '" << letter << "' is not in the word!" << std::endl;
		trackWrongGuesses(letter);
		updateGuessesLeft();
	}
}
