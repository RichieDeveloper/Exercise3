#include "Engine.h"
/**
*@file exercise3.cpp
* @author Richie
* @brief This program is a word guessing game where the player has to guess a hidden word.
*The player has a limited number of guesses and receives feedback on their guesses in the form of "Cats" and "Cougars".
*A "Cat" indicates a correct letter in the correct position, while a "Cougar" indicates a correct letter in the wrong position. 
*The game continues until the player either guesses the hidden word correctly or runs out of guesses.
* @date 2026-12-16
*
*/

// Creates the objects needed for the game to run.
Engine::Engine()
{
	catsAndCougars = new CatsAndCougars();
	validation = new Validator();
	wordGenerator = new WordGenerator(IS_DEBUG);
}


//Releases the memory by the game objects.
Engine::~Engine()
{
	delete catsAndCougars;
	delete validation;
	delete wordGenerator;
}


//Controls the game and manages each round.
void Engine::play()
{
	Instructions::print();

	do
	{
		bool winner = false;
		int currentRound = 1;
		string hiddenWord = wordGenerator->getRandomizedWord();

		while (currentRound <= NUM_LIVES)
		{
			string playerGuess = getPlayerGuess(currentRound);

			if (didPlayerWin(hiddenWord, playerGuess))
			{
				playerWins();
				winner = true;
				break;
			}
			else
			{
				incorrectGuess(hiddenWord, playerGuess);
				currentRound++;
			}
		}

		if (!winner)
		{
			playerLoses();
		}
	} while (playAgain());
	}


//Asks the player if they want to play again.
bool Engine::playAgain()
{
	char again = 'n';
	cout << "Do you wish to play again? (y or n): ";
	cin >> again;

	return toupper(again) == 'Y';
}

// Displays an error message if the player guess is invalid.
void Engine::invalidPlayerGuess()
{
	cout << "Each guess must be an isogram " << WORD_LEN <<  " letters in length.Please try again." << endl;
}


//Gets and validates the player's guess.
string Engine::getPlayerGuess(int currentRound)
{
	string word = "";

	do
	{
		cout << "Round: " << currentRound << ". Please make your guess. " << NUM_LIVES - currentRound + 1 << " guesses remain: ";
		cin >> word;

		if (!validation->isPlayerGuessValid(word, WORD_LEN))
		{
			invalidPlayerGuess();
		}
	} while (!validation->isPlayerGuessValid(word, WORD_LEN));

	return Utility::toLowerCase(word);
}

// Displays a message to the player if they win.
void Engine::playerWins()
{
	cout << "Congratulations! You guessed correctly!" << endl;
}

// Checks whether the player guessed the hidden word correctly.
bool Engine::didPlayerWin(string hiddenWord, string playerGuess)
{
	return hiddenWord == playerGuess;
}

// Displays a message to the player if they lose.
void Engine::playerLoses()
{
	cout << "You lost but don't get discouraged!" << endl;
}

void Engine::incorrectGuess(string hiddenWord, string playerGuess)
{
	catsAndCougars->count(hiddenWord, playerGuess);
	cout << "Sorry, " << playerGuess << " is not the hidden word. You have " <<
		catsAndCougars->getCats() << " Cats and " << catsAndCougars->getCougars() <<
		" Cougars." << endl;
}
