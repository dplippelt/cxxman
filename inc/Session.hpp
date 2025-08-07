/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Session.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dlippelt <dlippelt@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:27:49 by dlippelt          #+#    #+#             */
/*   Updated: 2025/08/07 16:30:52 by dlippelt         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <vector>
#include <string_view>
#include <random>
#include <iostream>

namespace WordList
{
	extern std::vector<std::string_view> words;
	std::string_view	getRandomWord();
}

class Session
{
	public:
		~Session();
		Session();
		Session( std::size_t );
		Session( const Session& );
		Session& operator=( const Session& ) = delete;

		bool					getLetterState( std::size_t ) const;
		std::string_view		getWord( void ) const;
		std::size_t				getNumLettersGuessed( void ) const;
		std::size_t				getWordLength( void ) const;
		std::size_t				getGuessesLeft( void ) const;
		const std::vector<char>	getLettersTried( void ) const;
		const std::vector<char>	getWrongGuesses( void ) const;

		void				checkLetter( char letter );

	private:
		std::string_view	m_word {};
		std::vector<char>	m_letter_states {};
		std::vector<char>	m_letters_tried {};
		std::vector<char>	m_wrong_guesses {};
		std::size_t			m_num_letters_guessed {};
		std::size_t			m_word_length {};
		std::size_t			m_guesses_left {};

		void				updateNumLettersGuessed( std::size_t );
		void				changeLetterState( std::size_t );
		void				trackTriedLetter( char );
		void				trackWrongGuesses( char );
		void				updateGuessesLeft( void );
};
