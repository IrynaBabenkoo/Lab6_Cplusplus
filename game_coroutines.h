#pragma once
#include "finite_generator.h"

inline FiniteGenerator secret_holder(int secret, int &currentGuess)
{
    while (true)
    {
        int cmp = 0;
        if (currentGuess < secret)
            cmp = -1;
        else if (currentGuess > secret)
            cmp = 1;
        else
            cmp = 0;

        co_yield cmp;

        if (cmp == 0)
            co_return;
    }
}

inline FiniteGenerator guesser(int &feedback)
{
    int low = 1;
    int high = 100;

    while (true)
    {
        if (low > high)
            co_return;

        int guess = (low + high) / 2;
        co_yield guess;

        if (feedback == 0)
        {
            co_return;
        }
        else if (feedback < 0)
        {
            low = guess + 1;
        }
        else
        {
            high = guess - 1;
        }
    }
}
