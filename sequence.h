#pragma once
// Фрагмент згенеровано мовною моделлю (Claude), вставлено без змін.
// Запит і відповідь дослівно: llm/запит-і-відповідь.md
#include <string>
#include <cctype>

// Перевіряє, чи містить рядок послідовність із трьох символів поспіль,
// що йдуть за алфавітом/цифрами (abc, 123) або сусідніми клавішами (qwe).
bool hasSequence(const std::string& s)
{
    const std::string rows[] = { "qwertyuiop", "asdfghjkl", "zxcvbnm" };

    for (size_t i = 0; i + 2 < s.size(); ++i)
    {
        char a = std::tolower(s[i]);
        char b = std::tolower(s[i + 1]);
        char c = std::tolower(s[i + 2]);

        // зростаюча або спадна послідовність кодів: abc, 123, cba, 321
        if ((b == a + 1 && c == b + 1) || (b == a - 1 && c == b - 1))
            return true;

        // сусідні клавіші в одному ряду клавіатури
        for (const std::string& row : rows)
        {
            size_t pos = row.find(a);
            if (pos != std::string::npos && pos + 2 < row.size() &&
                row[pos + 1] == b && row[pos + 2] == c)
                return true;
        }
    }
    return false;
}
