// Перевірка функції hasSequence на граничних значеннях.
// Очікувані значення записано ДО першого запуску.
// Збирання з кореня проєкту:  g++ -std=c++17 tests/sequence_check.cpp -o sequence_check
#include <iostream>
#include <string>
#include "../sequence.h"

struct Case
{
    std::string input;
    std::string note;
    bool expected;
};

int main()
{
    std::string longNoSeq;                       // 128 символів без послідовностей
    for (int i = 0; i < 64; ++i) longNoSeq += "a1";
    std::string longSeqAtEnd = longNoSeq.substr(0, 125) + "xyz"; // 128 символів, «xyz» у самому кінці

    Case cases[] = {
        { "",           "порожньо",                         false },
        { "0",          "нуль, один символ",                false },
        { "ab",         "два символи",                      false },
        { "abc",        "рівно три символи",                true  },
        { "321",        "спадна послідовність цифр",        true  },
        { "QWE",        "великі літери, клавіатура",        true  },
        { "890",        "цифри на межі 8-9-0",              false },
        { "/01",        "символ перед «0» у таблиці кодів", false },
        { "!\"#",       "розділові знаки підряд за кодом",  false },
        { "абв",        "кирилиця за алфавітом",            true  },
        { longNoSeq,    "128 символів без послідовності",   false },
        { longSeqAtEnd, "128 символів, «xyz» у кінці",      true  },
    };

    int passed = 0, total = 0;
    for (const Case& c : cases)
    {
        bool actual = hasSequence(c.input);
        bool ok = (actual == c.expected);
        passed += ok; ++total;
        std::string shown = c.input.size() > 20 ? c.input.substr(0, 8) + "...(" + std::to_string(c.input.size()) + ")" : c.input;
        std::cout << (ok ? "збіг         " : "РОЗБІЖНІСТЬ  ")
                  << "«" << shown << "» (" << c.note << "): очікується "
                  << (c.expected ? "true" : "false") << ", фактично " << (actual ? "true" : "false") << std::endl;
    }
    std::cout << "Пройшло " << passed << " з " << total << std::endl;
    return total - passed;
}
