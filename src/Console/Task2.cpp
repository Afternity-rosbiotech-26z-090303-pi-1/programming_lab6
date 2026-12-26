#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <sstream>
#include <vector>
#include <map>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 2. Текст-шифровальщик
/// Тип: string, map
/// Функционал:
/// Шифр Цезаря: сдвиг букв на заданное количество позиций (как для положительного, так и для отрицательного числа)
/// Анализ частоты букв: привести статистику о количестве вхождений каждого символа в строку
/// Поиск палиндромов: найти и вывести все слова-палиндромы
/// Полная статистика текста: указать количество символов, слов, предложений и цифр
/// </summary>
void Tasks::Task2()
{
    int shift{};
    char extra{};
    auto text = make_unique<string>();
    auto line = make_unique<string>();

    cout << "Введите текст (до 4096 байт): ";
    if (!getline(cin, *text))
        return;

    if (text->size() > 4096)
    {
        ViewPrinter::Error("Текст слишком длинный.\n");

        return;
    }

    cout << "Введите сдвиг: ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> shift) ||
        (*input >> extra))
    {
        ViewPrinter::Error("Некорректный сдвиг.\n");

        return;
    }

    auto symbols = make_unique<vector<int>>();
    auto offsets = make_unique<vector<int>>();
    auto encrypted = make_unique<string>();

    if (!decodeText(*text, *symbols, *offsets))
        return;

    encryptText(*text, *symbols, *offsets, shift, *encrypted);

    cout << "\nЗашифрованный текст: " << *encrypted << '\n';

    printTextStatistics(*text, *symbols, *offsets);
}

bool Tasks::decodeText(const string& text, vector<int>& symbols, vector<int>& offsets)
{
    for (int i = 0; i < (int)(text.size());)
    {
        offsets.push_back(i);

        const unsigned char first = (unsigned char)(text[i++]);
        int value{}, length{};

        if (first < 128)
            value = first;
        else if (first >= 192 &&
                 first < 224)
        {
            length = 1;
            value = first & 31;
        }
        else if (first >= 224 &&
                 first < 240)
        {
            length = 2;
            value = first & 15;
        }
        else if (first >= 240 &&
                 first < 248)
        {
            length = 3;
            value = first & 7;
        }
        else
            value = -1;

        for (int j = 0; j < length; j++)
        {
            if (i == (int)(text.size()) ||
                ((unsigned char)(text[i]) & 192) != 128)
            {
                value = -1;

                break;
            }

            value = (value << 6) | ((unsigned char)(text[i++]) & 63);
        }

        if (value < 0 ||
            (length == 1 && value < 128) ||
            (length == 2 && value < 2048) ||
            (length == 3 && value < 65536) ||
            (value >= 0xD800 && value <= 0xDFFF) ||
            value > 0x10FFFF)
        {
            ViewPrinter::Error("Некорректная кодировка UTF-8.\n");

            return false;
        }

        symbols.push_back(value);
    }

    offsets.push_back((int)(text.size()));

    return true;
}

void Tasks::encryptText(const string& text, const vector<int>& symbols, const vector<int>& offsets, int shift, string& encrypted)
{
    const u32string_view russianLower = U"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    const u32string_view russianUpper = U"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const int englishShift = (shift % 26 + 26) % 26;
    const int russianShift = (shift % 33 + 33) % 33;

    for (int i = 0; i < (int)(symbols.size()); i++)
    {
        const int value = symbols[i];
        const auto lowerIndex = russianLower.find((char32_t)(value));
        const auto upperIndex = russianUpper.find((char32_t)(value));
        int shifted = value;

        if (value >= 'a' &&
            value <= 'z')
            shifted = 'a' + (value - 'a' + englishShift) % 26;
        else if (value >= 'A' &&
                 value <= 'Z')
            shifted = 'A' + (value - 'A' + englishShift) % 26;
        else if (lowerIndex != u32string_view::npos)
            shifted = (int)(russianLower[(lowerIndex + russianShift) % 33]);
        else if (upperIndex != u32string_view::npos)
            shifted = (int)(russianUpper[(upperIndex + russianShift) % 33]);

        if (shifted == value)
            encrypted += text.substr(offsets[i], offsets[i + 1] - offsets[i]);
        else if (shifted < 128)
            encrypted += (char)(shifted);
        else
        {
            encrypted += (char)(192 | (shifted >> 6));
            encrypted += (char)(128 | (shifted & 63));
        }
    }
}

int Tasks::findTextPalindromes(const string& text, const vector<int>& symbols, const vector<int>& offsets, vector<string>& palindromes)
{
    const u32string_view russianLower = U"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    const u32string_view russianUpper = U"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    auto word = make_unique<vector<int>>();
    int wordStart{}, words{};

    for (int i = 0; i <= (int)(symbols.size()); i++)
    {
        const bool finished = i == (int)(symbols.size());
        const int value = finished ? 0 : symbols[i];
        const auto lowerIndex = russianLower.find((char32_t)(value));
        const auto upperIndex = russianUpper.find((char32_t)(value));
        const bool englishLower = value >= 'a' && value <= 'z';
        const bool englishUpper = value >= 'A' && value <= 'Z';
        const bool letter = englishLower || englishUpper ||
            lowerIndex != u32string_view::npos || upperIndex != u32string_view::npos;

        if (letter)
        {
            if (word->empty())
                wordStart = i;

            int lowercase = value;

            if (englishUpper)
                lowercase += 'a' - 'A';
            else if (upperIndex != u32string_view::npos)
                lowercase = (int)(russianLower[upperIndex]);

            word->push_back(lowercase);
        }
        else if (!word->empty())
        {
            words++;
            bool palindrome = true;

            for (int j = 0; j < (int)(word->size()) / 2; j++)
            {
                if ((*word)[j] != (*word)[word->size() - 1 - j])
                {
                    palindrome = false;

                    break;
                }
            }

            if (palindrome)
                palindromes.push_back(text.substr(offsets[wordStart], offsets[i] - offsets[wordStart]));

            word->clear();
        }
    }

    return words;
}

void Tasks::printTextStatistics(const string& text, const vector<int>& symbols, const vector<int>& offsets)
{
    auto frequencies = make_unique<map<string, int>>();
    auto palindromes = make_unique<vector<string>>();
    int sentences{}, digits{};
    bool sentenceHasText{};

    for (int i = 0; i < (int)(symbols.size()); i++)
    {
        const int value = symbols[i];

        (*frequencies)[text.substr(offsets[i], offsets[i + 1] - offsets[i])]++;

        if (value >= '0' &&
            value <= '9')
            digits++;

        if (value == '.' ||
            value == '!' ||
            value == '?')
        {
            if (sentenceHasText)
            {
                sentences++;
                sentenceHasText = false;
            }
        }
        else if (value != ' ' &&
                 value != '\t' &&
                 value != '\r' &&
                 value != '\n')
            sentenceHasText = true;
    }

    if (sentenceHasText)
        sentences++;

    const int words = findTextPalindromes(text, symbols, offsets, *palindromes);

    cout << "\nЧастота символов:\n";
    for (const auto& entry : *frequencies)
    {
        if (entry.first == " ")
            cout << "[пробел]";
        else if (entry.first == "\t")
            cout << "[табуляция]";
        else
            cout << entry.first;

        cout << ": " << entry.second << '\n';
    }

    cout << "\nСлова-палиндромы:\n";
    if (palindromes->empty())
        cout << "Не найдены.\n";

    for (const auto& palindrome : *palindromes)
    {
        cout << palindrome << '\n';
    }

    cout << "\nСимволов: " << symbols.size() << '\n';
    cout << "Слов: " << words << '\n';
    cout << "Предложений: " << sentences << '\n';
    cout << "Цифр: " << digits << '\n';
}
