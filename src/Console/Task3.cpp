#include "ViewPrinter.h"
#include <windows.h>
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include "Tasks.h"
#include "Student.h"

using namespace std;

/// <summary>
/// Задача 3. База данных студентов
/// Тип: vector, работа с файлами
/// Функционал:
/// CRUD операции: добавление, удаление и изменение данных студента, а также возможность просмотра всех студентов
/// Для хранения студента использовать структуру: имя, возраст, средний балл, список предметов
/// Статистика: нахождение топ 5 студентов по среднему баллу
/// Экспорт данных: иметь возможность сохранения списка студентов в файл с форматированием
/// </summary>
void Tasks::Task3()
{
    auto students = make_unique<vector<Student>>();
    auto line = make_unique<string>();
    bool firstMenu = true;

    while (true)
    {
        int action{};
        char extra{};

        if (!firstMenu)
            cout << '\n';

        firstMenu = false;

        cout << "1. Добавить студента\n2. Все студенты\n3. Изменить студента\n4. Удалить студента\n";
        cout << "5. Топ 5 по среднему баллу\n6. Экспорт в файл\n0. Завершить задачу\n";
        cout << "Выберите действие: ";
        if (!getline(cin, *line))
            return;

        auto input = make_unique<istringstream>(*line);

        if (!(*input >> action) ||
            (*input >> extra) ||
            action < 0 ||
            action > 6)
        {
            ViewPrinter::Error("Неверный ввод.\n");

            continue;
        }

        if (action == 0)
            return;

        cout << '\n';

        int index{};

        if (action == 2 ||
            action == 3 ||
            action == 4)
        {
            if (students->empty())
            {
                cout << "Список студентов пуст.\n";

                continue;
            }

            printStudents(*students);

            if (action == 2)
                continue;

            cout << "\nВведите номер студента: ";
            if (!getline(cin, *line))
                return;

            input = make_unique<istringstream>(*line);

            if (!(*input >> index) ||
                (*input >> extra) ||
                index < 1 ||
                index > (int)(students->size()))
            {
                ViewPrinter::Error("Некорректный номер студента.\n");

                continue;
            }

            if (action == 4)
            {
                students->erase(students->begin() + index - 1);

                cout << "\nСтудент удалён.\n";

                continue;
            }
        }

        if (action == 1 ||
            action == 3)
        {
            if (action == 1 &&
                students->size() >= 1000)
            {
                cout << "Список заполнен.\n";

                continue;
            }

            Student student{};
            if (action == 3)
                cout << '\n';

            if (!readStudent(student))
            {
                if (!cin)
                    return;

                continue;
            }

            if (action == 1)
            {
                students->push_back(student);

                cout << "\nСтудент добавлен.\n";
            }
            else
            {
                (*students)[index - 1] = student;

                cout << "\nДанные студента изменены.\n";
            }
        }
        else if (action == 5)
            showStudentRanking(*students);
        else if (action == 6)
            exportStudents(*students);
    }
}

void Tasks::printStudents(const vector<Student>& students)
{
    for (int i = 0; i < (int)(students.size()); i++)
    {
        const auto& student = students[i];

        cout << i + 1 << ". " << student.name << " | возраст: " << student.age
            << " | средний балл: " << student.average << " | предметы:";
        for (const auto& subject : student.subjects)
        {
            cout << ' ' << subject;
        }

        cout << '\n';
    }
}


bool Tasks::readStudent(Student& student)
{
    auto line = make_unique<string>();
    char extra{};
    int subjectCount{};

    cout << "Имя студента: ";
    if (!getline(cin, student.name))
        return false;

    cout << "Введите возраст и средний балл (через пробел): ";
    if (!getline(cin, *line))
        return false;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> student.age >> student.average) ||
        (*input >> extra) ||
        student.name.find_first_not_of(" \t") == string::npos ||
        student.age < 1 ||
        student.age > 120 ||
        !isfinite(student.average) ||
        student.average < 2 ||
        student.average > 5)
    {
        ViewPrinter::Error("Некорректное имя, возраст или средний балл.\n");

        return false;
    }

    cout << "Количество предметов (от 0 до 30): ";
    if (!getline(cin, *line))
        return false;

    input = make_unique<istringstream>(*line);

    if (!(*input >> subjectCount) ||
        (*input >> extra) ||
        subjectCount < 0 ||
        subjectCount > 30)
    {
        ViewPrinter::Error("Некорректное количество предметов.\n");

        return false;
    }

    for (int i = 0; i < subjectCount;)
    {
        cout << "Предмет " << i + 1 << ": ";
        if (!getline(cin, *line))
            return false;

        if (line->find_first_not_of(" \t") == string::npos ||
            find(student.subjects.begin(), student.subjects.end(), *line) != student.subjects.end())
        {
            ViewPrinter::Error("Название должно быть непустым и уникальным.\n");

            continue;
        }

        student.subjects.push_back(*line);
        i++;
    }

    return true;
}


void Tasks::showStudentRanking(const vector<Student>& students)
{
    auto ranking = make_unique<vector<Student>>(students);

    sort(ranking->begin(), ranking->end(),
        [](const auto& left, const auto& right) { return left.average > right.average; });

    cout << "Топ 5 студентов:\n";
    if (ranking->empty())
        cout << "Список студентов пуст.\n";

    for (int i = 0; i < min(5, (int)(ranking->size())); i++)
    {
        cout << i + 1 << ". " << (*ranking)[i].name << ": " << (*ranking)[i].average << '\n';
    }
}


void Tasks::exportStudents(const vector<Student>& students)
{
    constexpr DWORD pathCapacity = 32768;

    wchar_t executablePath[pathCapacity]{};
    const auto length = GetModuleFileNameW(
        nullptr,
        executablePath,
        pathCapacity);

    if (length == 0 ||
        length >= pathCapacity)
    {
        ViewPrinter::Error("Не удалось определить путь программы.\n");

        return;
    }

    auto folder = make_unique<filesystem::path>(filesystem::path(executablePath).parent_path() / "data");
    error_code error;

    filesystem::create_directories(*folder, error);

    if (error)
    {
        ViewPrinter::Error("Не удалось создать каталог data.\n");

        return;
    }

    auto file = make_unique<ofstream>(*folder / "students.txt", ios::out | ios::trunc);

    if (!*file)
    {
        ViewPrinter::Error("Не удалось открыть файл для записи.\n");

        return;
    }

    *file << "Список студентов\n";

    for (int i = 0; i < (int)(students.size()); i++)
    {
        const auto& student = students[i];

        *file << i + 1 << ". " << student.name << '\n';
        *file << "Возраст: " << student.age << '\n';
        *file << "Средний балл: " << student.average << '\n';
        *file << "Предметы:";

        for (const auto& subject : student.subjects)
        {
            *file << ' ' << subject;
        }

        *file << "\n\n";
    }

    file->close();

    if (!*file)
        ViewPrinter::Error("Ошибка записи файла.\n");
    else
        cout << "Список экспортирован в data/students.txt.\n";
}
