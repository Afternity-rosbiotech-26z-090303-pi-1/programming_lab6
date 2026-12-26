#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <memory>
#include "TaskTextReader.h"
#include "Worker.h"
#include "Tasks.h"

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand((unsigned int)(time(nullptr)));

    try
    {
        TaskTextReader::Load();
    }
    catch (const exception& error)
    {
        cerr << "Ошибка загрузки task_texts.json: " << error.what() << '\n';

        return 1;
    }

    auto tasks = make_unique<Tasks>();

    Worker::Start({
        [&tasks]() { tasks->Task1(); },
        [&tasks]() { tasks->Task2(); },
        [&tasks]() { tasks->Task3(); },
        [&tasks]() { tasks->Task4(); }
    });
    return 0;
}
