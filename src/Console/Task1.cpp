#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 1. Умный анализатор успеваемости
/// Тип: vector, map
/// Описание: журнал оценок по нескольким предметам для группы студентов
/// Функционал:
/// Определить средний балл по каждому предмету
/// Поиск и вывод проблемных предметов (средний балл < 3.5)
/// Визуализация оценок в табличном виде
/// </summary>
void Tasks::Task1()
{
    int studentCount{}, subjectCount{};
    char extra{};
    auto line = make_unique<string>();

    cout << "Введите количество студентов и предметов (1-100 и 1-30): ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> studentCount >> subjectCount) ||
        (*input >> extra) ||
        studentCount < 1 ||
        studentCount > 100 ||
        subjectCount < 1 ||
        subjectCount > 30)
    {
        ViewPrinter::Error("Некорректное количество студентов или предметов.\n");

        return;
    }

    auto subjects = make_unique<vector<string>>();
    auto students = make_unique<vector<string>>();
    auto grades = make_unique<vector<vector<int>>>();

    if (!readSubjects(subjectCount, *subjects))
        return;

    if (!readGrades(studentCount, subjectCount, *students, *grades))
        return;

    printGradeJournal(*subjects, *students, *grades);

    printSubjectStatistics(*subjects, *grades);


}

bool Tasks::readSubjects(int subjectCount, vector<string>& subjects)
{
    auto line = make_unique<string>();

    cout << '\n';

    for (int i = 0; i < subjectCount;)
    {
        cout << "Предмет " << i + 1 << ": ";
        if (!getline(cin, *line))
            return false;

        if (line->find_first_not_of(" \t") == string::npos ||
            find(subjects.begin(), subjects.end(), *line) != subjects.end())
        {
            ViewPrinter::Error("Предмет должен иметь уникальное непустое название.\n");

            continue;
        }

        subjects.push_back(*line);
        i++;
    }

    return true;
}


bool Tasks::readGrades(int studentCount, int subjectCount, vector<string>& students, vector<vector<int>>& grades)
{
    auto line = make_unique<string>();
    char extra{};

    for (int i = 0; i < studentCount; i++)
    {
        cout << '\n';

        while (true)
        {
            cout << "Студент " << i + 1 << ". Имя: ";
            if (!getline(cin, *line))
                return false;

            if (line->find_first_not_of(" \t") != string::npos)
                break;

            ViewPrinter::Error("Имя не может быть пустым.\n");
        }

        students.push_back(*line);

        while (true)
        {
            cout << "Введите оценки от 2 до 5 в порядке предметов через пробел: ";
            if (!getline(cin, *line))
                return false;

            auto input = make_unique<istringstream>(*line);
            auto row = make_unique<vector<int>>();

            for (int j = 0; j < subjectCount; j++)
            {
                int grade{};

                if (!(*input >> grade) ||
                    grade < 2 ||
                    grade > 5)
                    break;

                row->push_back(grade);
            }

            if ((int)(row->size()) != subjectCount ||
                (*input >> extra))
            {
                ViewPrinter::Error("Некорректный набор оценок. Повторите ввод.\n");

                continue;
            }

            grades.push_back(*row);

            break;
        }
    }

    return true;
}


void Tasks::printGradeJournal(const vector<string>& subjects, const vector<string>& students, const vector<vector<int>>& grades)
{
    cout << "\nЖурнал оценок:\n";
    cout << "Студент";

    for (const auto& subject : subjects)
    {
        cout << '\t' << subject;
    }

    cout << '\n';

    for (int i = 0; i < (int)(students.size()); i++)
    {
        cout << students[i];

        for (const auto& grade : grades[i])
        {
            cout << '\t' << grade;
        }

        cout << '\n';
    }
}


void Tasks::printSubjectStatistics(const vector<string>& subjects, const vector<vector<int>>& grades)
{
    auto averages = make_unique<map<string, double>>();

    for (int j = 0; j < (int)(subjects.size()); j++)
    {
        int sum{};

        for (int i = 0; i < (int)(grades.size()); i++)
        {
            sum += grades[i][j];
        }

        (*averages)[subjects[j]] = (double)(sum) / (int)(grades.size());
    }

    cout << "\nСредний балл по предметам:\n";
    for (const auto& subject : subjects)
    {
        cout << subject << ": " << averages->at(subject) << '\n';
    }

    cout << "\nПроблемные предметы (средний балл < 3.5):\n";

    bool found{};

    for (const auto& subject : subjects)
    {
        if (averages->at(subject) < 3.5)
        {
            cout << subject << ": " << averages->at(subject) << '\n';

            found = true;
        }
    }

    if (!found)
        cout << "Проблемных предметов нет.\n";
}
