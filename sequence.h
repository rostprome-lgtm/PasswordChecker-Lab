#pragma once
// Фрагмент згенеровано мовною моделлю (Claude), запит і відповідь дослівно: llm/запит-і-відповідь.md
// Виправлено після перевірки на граничних значеннях (tests/sequence_check.cpp):
//  1) рядок розглядається посимвольно (UTF-8), а не побайтно, тому кирилиця «абв» тепер знаходиться;
//  2) послідовністю вважаються лише символи, що йдуть підряд в одному з рядів нижче
//     (абетка, цифри, ряд клавіатури), а не будь-які сусідні коди таблиці,
//     тому «/01» і «!"#» більше не вважаються послідовностями.
#include <string>
#include <vector>
#include "utf8.h"

// Мала літера для латиниці й української абетки (інші символи без змін)
inline char32_t sequenceToLower(char32_t c)
{
    if (c >= U'A' && c <= U'Z') return c + 32;
    if (c >= U'А' && c <= U'Я') return c + 32;
    if (c == U'Є' || c == U'І' || c == U'Ї') return c + 80;
    if (c == U'Ґ') return c + 1;
    return c;
}

// Перевіряє, чи містить рядок послідовність із трьох символів поспіль,
// що йдуть за абеткою/цифрами (abc, 123, абв) або сусідніми клавішами (qwe, йцу),
// у прямому чи зворотному порядку.
bool hasSequence(const std::string& s)
{
    static const std::u32string rows[] = {
        U"abcdefghijklmnopqrstuvwxyz",
        U"абвгґдеєжзиіїйклмнопрстуфхцчшщьюя",
        U"0123456789",
        U"qwertyuiop", U"asdfghjkl", U"zxcvbnm",
        U"йцукенгшщзхї", U"фівапролджє", U"ячсмитьбю",
    };

    std::vector<char32_t> chars = decodeUtf8(s);
    for (std::size_t i = 0; i + 2 < chars.size(); ++i)
    {
        char32_t a = sequenceToLower(chars[i]);
        char32_t b = sequenceToLower(chars[i + 1]);
        char32_t c = sequenceToLower(chars[i + 2]);

        for (const std::u32string& row : rows)
        {
            std::size_t pos = row.find(b); // середній символ має бути в ряду
            if (pos == std::u32string::npos || pos == 0 || pos + 1 >= row.size())
                continue;
            if ((row[pos - 1] == a && row[pos + 1] == c) ||   // зростаюча: abc, 123
                (row[pos + 1] == a && row[pos - 1] == c))     // спадна: cba, 321
                return true;
        }
    }
    return false;
}
