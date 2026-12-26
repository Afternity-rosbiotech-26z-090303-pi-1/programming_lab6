#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
#include "Tasks.h"
#include "Book.h"

using namespace std;

/// <summary>
/// Задача 4. Система управления библиотекой
/// Тип: vector, map, struct
/// Функционал:
/// Создать полный каталог книг: книги с авторами, годами, жанрами
/// Добавить учет выдачи: статус доступности каждой книги
/// Добавить поисковую систему: по названию, автору, жанру
/// Сортировка: в алфавитном порядке по жанрам, от меньшего в большему по годам
/// </summary>
void Tasks::Task4()
{
    auto books = make_unique<vector<Book>>();
    auto line = make_unique<string>();
    bool firstMenu = true;

    while (true)
    {
        int action{};
        char extra{};

        if (!firstMenu)
            cout << '\n';

        firstMenu = false;

        cout << "1. Добавить книгу\n2. Каталог\n3. Поиск по названию\n4. Поиск по автору\n";
        cout << "5. Поиск по жанру\n6. Выдать книгу\n7. Вернуть книгу\n8. Сортировать по жанру и году\n0. Завершить задачу\n";
        cout << "Выберите действие: ";
        if (!getline(cin, *line))
            return;

        auto input = make_unique<istringstream>(*line);

        if (!(*input >> action) ||
            (*input >> extra) ||
            action < 0 ||
            action > 8)
        {
            ViewPrinter::Error("Неверный ввод.\n");

            continue;
        }

        if (action == 0)
            return;

        cout << '\n';

        if (action == 1)
        {
            if (books->size() >= 1000)
            {
                cout << "Каталог заполнен.\n";

                continue;
            }

            Book book{};

            if (!readCatalogBook(book))
            {
                if (!cin)
                    return;

                continue;
            }

            books->push_back(book);

            cout << "\nКнига добавлена.\n";
        }
        else if (action >= 3 &&
                 action <= 5)
        {
            searchCatalog(*books, action);

            if (!cin)
                return;
        }
        else
        {
            if (books->empty())
            {
                cout << "Каталог пуст.\n";

                continue;
            }

            if (action == 8)
            {
                sort(books->begin(), books->end(),
                    [](const auto& left, const auto& right)
                    {
                        return left.genre == right.genre ? left.year < right.year : left.genre < right.genre;
                    });

                cout << "Каталог отсортирован по жанру и году:\n";
            }
            else
                cout << "Каталог:\n";

            printCatalog(*books);

            if (action == 2 ||
                action == 8)
                continue;

            changeBookAvailability(*books, action);

            if (!cin)
                return;
        }
    }
}

bool Tasks::readCatalogBook(Book& book)
{
    auto line = make_unique<string>();
    char extra{};

    cout << "Название: ";
    if (!getline(cin, book.title))
        return false;

    cout << "Автор: ";
    if (!getline(cin, book.author))
        return false;

    cout << "Год издания: ";
    if (!getline(cin, *line))
        return false;

    auto input = make_unique<istringstream>(*line);

    cout << "Жанр: ";
    if (!getline(cin, book.genre))
        return false;

    if (!(*input >> book.year) ||
        (*input >> extra) ||
        book.year < 1 ||
        book.year > 9999 ||
        book.title.find_first_not_of(" \t") == string::npos ||
        book.author.find_first_not_of(" \t") == string::npos ||
        book.genre.find_first_not_of(" \t") == string::npos)
    {
        ViewPrinter::Error("Некорректные данные книги.\n");

        return false;
    }

    return true;
}


void Tasks::searchCatalog(const vector<Book>& books, int action)
{
    auto line = make_unique<string>();

    auto index = make_unique<map<string, vector<int>>>();

    for (int i = 0; i < (int)(books.size()); i++)
    {
        const auto& book = books[i];
        const string& field = action == 3 ? book.title : (action == 4 ? book.author : book.genre);

        (*index)[field].push_back(i);
    }

    cout << "Введите значение для поиска: ";
    if (!getline(cin, *line))
        return;

    const auto found = index->find(*line);

    if (found == index->end())
    {
        cout << "\nКниги не найдены.\n";

        return;
    }

    cout << "\nРезультаты поиска:\n";
    for (const auto& i : found->second)
    {
        const auto& book = books[i];

        printCatalogBook(book, i);
    }
}


void Tasks::printCatalog(const vector<Book>& books)
{
    for (int i = 0; i < (int)(books.size()); i++)
    {
        printCatalogBook(books[i], i);
    }
}


void Tasks::printCatalogBook(const Book& book, int i)
{
    cout << i + 1 << ". " << book.title << " | " << book.author << " | " << book.year
        << " | " << book.genre << " | " << (book.available ? "доступна" : "выдана") << '\n';
}


void Tasks::changeBookAvailability(vector<Book>& books, int action)
{
    auto line = make_unique<string>();
    char extra{};
    int index{};

    cout << "\nВведите номер книги: ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> index) ||
        (*input >> extra) ||
        index < 1 ||
        index > (int)(books.size()))
    {
        ViewPrinter::Error("Некорректный номер книги.\n");

        return;
    }

    auto& book = books[index - 1];

    cout << '\n';


    if (action == 6)
    {
        if (!book.available)
            cout << "Книга уже выдана.\n";
        else
        {
            book.available = false;

            cout << "Книга выдана.\n";
        }
    }
    else
    {
        if (book.available)
            cout << "Книга уже доступна.\n";
        else
        {
            book.available = true;

            cout << "Книга возвращена.\n";
        }
    }
}
