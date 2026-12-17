#include "CatsAndCougars.h"

// Contructor initializes the counters
CatsAndCougars::CatsAndCougars()
{
	reset();
}

//Returns the number of cats counted
int CatsAndCougars::getCats()
{
	return cats;
}

//Returns the number of cougars counted
int CatsAndCougars::getCougars()
{
    return cougars;
}

//Counts the cats and cougars for guess.
void CatsAndCougars::count(string lword, string rword)
{
	reset();

	for (int i = 0; i < lword.length(); i++)
	{
		if (lword[i] == rword[i])
		{
			cats++;
		}
		else if (lword.find(rword[i]) != string::npos)
		{
			cougars++;
		}
	}
}

//Resets both counters to 0.
void CatsAndCougars::reset()
{
	cats = 0;
	cougars = 0;
}