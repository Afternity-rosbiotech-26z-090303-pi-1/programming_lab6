#pragma once
#include <memory>
#include <string>
#include <vector>

using namespace std;

class TaskTextReader
{
public:
    static void Load();

    inline static auto Menu = make_unique<vector<string>>();
    inline static auto SubMenu = make_unique<vector<string>>();
    inline static auto Descriptions = make_unique<vector<string>>();
};
