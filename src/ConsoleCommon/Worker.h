#pragma once
#include <functional>
#include <vector>

using namespace std;

class Worker
{
public:
    static void Start(const vector<function<void()>>& tasks, bool allowLetterExit = true);

private:
    static bool RunTask(const function<void()>& task, int number, bool repeat);
    static bool ReadChoice(int& number, int minimum, int maximum, bool allowExit, bool repeat);
    static bool ValidateInput(bool repeat);
};
