#include <iostream>
#include <cstdlib>
#include <ctime>
#include "game_coroutines.h"

int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    int secret = 1 + std::rand() % 100;

    int currentGuess = 0;
    int feedback = 0;

    FiniteGenerator holder = secret_holder(secret, currentGuess);
    FiniteGenerator player = guesser(feedback);

    std::cout << "Гра \"Вгадай число\" (1..100)\n";
    std::cout << "Загадане число згенеровано випадково.\n\n";

    int step = 0;
    bool guessed = false;

    while (true)
    {
        if (!player.in_progress())
        {
            std::cout << "Сопрограма-\"вгадувач\" більше не може робити ходи.\n";
            break;
        }

        ++step;

        player.move_next();
        currentGuess = player.current_value();

        std::cout << "Крок " << step << ": вгадувач пропонує число " << currentGuess << "\n";

        if (!holder.in_progress())
        {
            std::cout << "Сопрограма-\"загадувач\" вже завершена, гра зупинена.\n";
            break;
        }

        holder.move_next();
        feedback = holder.current_value();

        std::cout << "  Загадувач відповідає: ";
        if (feedback < 0)
        {
            std::cout << "занадто мале число\n";
        }
        else if (feedback > 0)
        {
            std::cout << "занадто велике число\n";
        }
        else
        {
            std::cout << "Точне вгадування!\n";
            guessed = true;
            break;
        }

        std::cout << "\n";
    }

    std::cout << "\n--РЕЗУЛЬТАТ ГРИ--\n";
    std::cout << "Загадане число було: " << secret << "\n";

    if (guessed)
    {
        std::cout << "Число було вгадано на кроці: " << step << "\n";

        if (step % 2 == 0)
        {
            std::cout << "Крок парний → перемогла сопрограма, що ЗАГАДУВАЛА число.\n";
        }
        else
        {
            std::cout << "Крок непарний → перемогла сопрограма, що ВГАДУВАЛА число.\n";
        }
    }
    else
    {
        std::cout << "Число так і не було вгадано. Переможця немає.\n";
    }

    return 0;
}
