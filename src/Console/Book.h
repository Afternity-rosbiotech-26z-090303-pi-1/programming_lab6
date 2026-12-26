#pragma once
#include <string>

using namespace std;

struct Book
{
    string title{};
    string author{};
    int year{};
    string genre{};
    bool available = true;
};