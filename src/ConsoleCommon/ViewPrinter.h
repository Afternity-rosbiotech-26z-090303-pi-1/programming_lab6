#pragma once
#include <windows.h>
#include <iostream>
#include <iterator>
#include <string>
#include <thread>
#include <chrono>
#include "TaskTextReader.h"

using namespace std;

class ViewPrinter
{
public:
    static void Menu()
    {
        Deley(500);

        Printer(TaskTextReader::Menu->data(), (int)(TaskTextReader::Menu->size()));

        Deley(500);
    }

    static void TaskText(int number)
    {
        Deley(1000);

        if (number >= 1 &&
            number <= (int)(TaskTextReader::Descriptions->size()))
        {
            const WORD originalColor = SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

            cout << (*TaskTextReader::Descriptions)[number - 1] << '\n';

            RestoreColor(originalColor);
        }

        Deley(1000);
    }

    static void SubMenu()
    {
        const WORD originalColor = SetColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

        Printer(TaskTextReader::SubMenu->data(), (int)(TaskTextReader::SubMenu->size()));
        cout << "\nВыберите действие: ";

        RestoreColor(originalColor);
    }

    template<typename... Values>
    static void Error(const Values&... values)
    {
        const WORD originalColor = SetColor(FOREGROUND_RED | FOREGROUND_INTENSITY);

        (cout << ... << values);

        RestoreColor(originalColor);
    }

private:
    static void Printer(const string message[], int length)
    {
        for (int i = 0; i < length; i++)
        {
            cout << message[i] << '\n';
        }
    }

    static WORD SetColor(WORD color)
    {
        cout.flush();

        const HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO info{};

        if (!GetConsoleScreenBufferInfo(console, &info))
            return 7;

        SetConsoleTextAttribute(console, (info.wAttributes & 0xFFF0) | color);

        return info.wAttributes;
    }

    static void RestoreColor(WORD color)
    {
        cout.flush();

        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    static void Deley(int milliseconds)
    {
        this_thread::sleep_for(chrono::milliseconds(milliseconds));
    }
};
