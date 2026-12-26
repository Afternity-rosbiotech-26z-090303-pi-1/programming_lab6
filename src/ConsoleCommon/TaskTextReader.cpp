#include <memory>
#include <windows.h>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include "TaskTextReader.h"
#include "third_party/nlohmann/json.hpp"

using namespace std;

void TaskTextReader::Load()
{
    constexpr DWORD pathCapacity = 32768;

    wchar_t executablePath[pathCapacity]{};
    const auto length = GetModuleFileNameW(
        nullptr,
        executablePath,
        pathCapacity);

    if (length == 0 ||
        length >= pathCapacity)
        throw runtime_error("Не удалось определить путь к программе.");

    const auto path = filesystem::path(executablePath).parent_path() / "task_texts.json";
    auto reader = make_unique<ifstream>(path);

    if (!*reader)
        throw runtime_error("Не удалось открыть task_texts.json.");

    auto data = make_unique<const nlohmann::json>(nlohmann::json::parse(*reader));
    auto menu = make_unique<vector<string>>(data->at("menu").get<vector<string>>());
    auto submenu = make_unique<vector<string>>(data->at("submenu").get<vector<string>>());
    auto descriptions = make_unique<const vector<vector<string>>>(data->at("descriptions").get<vector<vector<string>>>());
    auto texts = make_unique<vector<string>>();

    if (menu->empty() ||
        descriptions->empty())
        throw runtime_error("В task_texts.json отсутствует меню или условия задач.");

    if (!submenu->empty() &&
        submenu->size() != 3)
        throw runtime_error("Некорректное подменю в task_texts.json.");

    for (const auto& lines : *descriptions)
    {
        if (lines.empty())
            throw runtime_error("В task_texts.json отсутствует условие задачи.");

        auto text = make_unique<string>();

        for (int i = 0; i < (int)(lines.size()); i++)
        {
            if (i != 0)
                *text += '\n';

            *text += lines[i];
        }

        texts->push_back(move(*text));
    }

    Menu = move(menu);
    SubMenu = move(submenu);
    Descriptions = move(texts);
}
