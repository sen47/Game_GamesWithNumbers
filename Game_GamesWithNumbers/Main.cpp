#include<iostream>
#include<string>
#include<vector>
#include<random>

#define DEBUG

namespace Difficult
{
	enum Level { EASY, NORM, HARD };
}

void printError(const std::string& function, const std::string& error_locate = "")
{
	std::cerr << "Error, try again!\n";
#ifdef DEBUG
	std::cerr << "Error location " << error_locate << ", " << function << '\n';
#endif // DEBUG
}

template<typename T>
T getInput(const std::string& output, const std::string& error_locate = "")
{
	while (true)
	{
		std::cout << output;
		T input;
		std::cin >> input;

		if (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(32767, '\n');
			printError("getInput(), cin fail", error_locate);
		}
		else
		{
			std::cin.ignore(32767, '\n');
			if (std::cin.gcount() > 1)
			{
				printError("getInput(), gcount error", error_locate);
			}
			else
			{
				return input;
			}
		}
	}
}

bool checkSignCount(int number, int signCount)
{
	while (number)
	{
		--signCount;
		number /= 10;
	}

	return !signCount;
}

std::vector<int> splitToDigits(int number)
{
	std::vector<int>digits;

	while (number)
	{
		digits.insert(digits.begin(), number % 10);
		number /= 10;
	}

	return digits;
}

int rightDigits(const std::vector<int>& digitsGuess, const std::vector<int>& digitsAnswer)
{
	int count(0);

	for (const auto digitGuess : digitsGuess)
	{
		for (const auto digitAnswer : digitsAnswer)
		{
			if (digitAnswer == digitGuess)
			{
				++count;
				break;
			}
		}
	}

	return count;
}

int rightPlaces(const std::vector<int>& digitsGuess, const std::vector<int>& digitsAnswer)
{
	int count(0);

	if (digitsAnswer.size() == digitsGuess.size())
	{
		for (int i = 0; i < digitsAnswer.size(); ++i)
			if (digitsAnswer[i] == digitsGuess[i])
				++count;
	}

	return count;
}

int getNumberInPeriod(const int min, const int max)
{
	std::random_device rd;
	std::mt19937 mt(rd());

	return min + mt() % (max - min + 1);
}

void GuessNumber(int difficult = Difficult::EASY)
{
	int min(0), max(0);

	switch (difficult)
	{
	case Difficult::EASY:
	{
		min = 100;
		max = 999;
		break;
	}
	case Difficult::NORM:
	{
		min = 1000;
		max = 9999;
		break;
	}
	case Difficult::HARD:
	{
		min = 10000;
		max = 99999;
		break;
	}
	default:
		min = 100;
		max = 999;
	}

	int numberGuess{ getNumberInPeriod(min,max) };
	std::vector<int>digitsGuess{ splitToDigits(numberGuess) };
#ifdef DEBUG
	std::cout << "numberGuess = " << numberGuess << '\n';
#endif

	while (true)
	{
		int numberAnswer(0);
		while (true)
		{
			numberAnswer = getInput<int>("Try to guess: ", "enter number answer");
			if (checkSignCount(numberAnswer, digitsGuess.size()))
				break;
			else
				printError("enter number answer", "wrong size");
		}

		std::vector<int>digitsAnswer{ splitToDigits(numberAnswer) };

		std::cout << "Guess digits: " << rightDigits(digitsGuess, digitsAnswer)
			<< ", on right plases: " << rightPlaces(digitsGuess, digitsAnswer) << '\n';

		if (numberGuess == numberAnswer)
			break;
	}

	std::cout << "***You guess number " << numberGuess << "!***\n";
}

int main()
{
	GuessNumber();

	return 0;
}