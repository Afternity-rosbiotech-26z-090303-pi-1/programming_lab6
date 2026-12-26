#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <limits>
#include "Worker.h"

using namespace std;

void Worker::Start(const vector<function<void()>>& tasks, bool allowLetterExit)
{
    const bool repeat = !TaskTextReader::SubMenu->empty();
    const int count = (int)(tasks.size());

    if (count != (int)(TaskTextReader::Descriptions->size()))
    {
        ViewPrinter::Error("Количество задач не совпадает с меню.\n");

        return;
    }

    while (true)
    {
        ViewPrinter::Menu();

        if (repeat)
            cout << "\nВыберите задачу: ";
        else
            cout << '\n';

        int number{};

        if (!ReadChoice(number, repeat ? 0 : 1, count, allowLetterExit, repeat) ||
            number == 0)
            return;

        if (!RunTask(tasks[number - 1], number, repeat))
            return;

        cout << '\n';
    }
}

bool Worker::RunTask(const function<void()>& task, int number, bool repeat)
{
    while (true)
    {
        cout << '\n';
        ViewPrinter::TaskText(number);
        cout << '\n';

        task();

        if (!ValidateInput(repeat))
            return false;

        if (!repeat)
        {
            cout << '\n';

            return true;
        }

        cout << '\n';
        ViewPrinter::SubMenu();


        int action{};

        if (!ReadChoice(action, 1, 2, false, repeat))
            return false;

        if (action == 2)
            return true;
    }
}

bool Worker::ReadChoice(int& number, int minimum, int maximum, bool allowExit, bool repeat)
{
    auto input = make_unique<string>();

    while (true)
    {
        if (repeat)
            getline(cin >> ws, *input);
        else
            cin >> *input;

        if (!cin)
            return false;

        if (allowExit &&
            (*input == "X" || *input == "x"))
        {
            number = 0;

            return true;
        }

        auto stream = make_unique<istringstream>(*input);
        int value{};
        char extra{};

        if ((*stream >> value) &&
            !(*stream >> extra) &&
            value >= minimum &&
            value <= maximum)
        {
            number = value;

            return true;
        }

        ViewPrinter::Error(repeat ? "Неверный ввод. Повторите: " : "Неверный ввод\n\n");
    }
}

bool Worker::ValidateInput(bool repeat)
{
    if (cin.eof() ||
        cin.bad())
        return false;

    if (!cin)
    {
        if (!repeat)
            return false;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ViewPrinter::Error("Неверный ввод в задании.\n");
    }

    return true;
}
