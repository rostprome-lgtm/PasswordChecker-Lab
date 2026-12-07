#include <fstream>  // для читання переліку паролів із файлу
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h> // налаштування консолі Windows на UTF-8
#endif

#define UNICORN_STATIC
extern "C" {
#include "third_party/unicorn/unicorn.h" // стороння складова Unicorn, ліцензія GPL-3.0
}
#include "utf8.h"     // розкладання UTF-8 рядка на символи
#include "sequence.h" // пошук послідовностей на зразок «123» і «qwe» (згенеровано мовною моделлю)

// Межі правил перевірки
const std::size_t MIN_LENGTH = 6;     // мінімальна довжина пароля
const std::size_t MAX_LENGTH = 128;   // максимальна довжина пароля
const std::size_t MAX_REPEAT = 2;     // скільки однакових символів поспіль дозволено

struct Report
{
    std::vector<std::string> problems; // які правила порушено
    int score = 0;                     // оцінка від 0 до 100
    std::string breakdown;             // з чого склалася оцінка
};

// Класифікація символів виконується сторонньою складовою Unicorn (GPL-3.0):
// функція uni_gc повертає категорію символу Юнікоду (General_Category).
// Деталі - у файлі АТРИБУЦІЯ.md.
bool isUpper(char32_t c)
{
    return uni_gc(c) == UNI_UPPERCASE_LETTER;
}

bool isLower(char32_t c)
{
    return uni_gc(c) == UNI_LOWERCASE_LETTER;
}

bool isDigit(char32_t c)
{
    return uni_gc(c) == UNI_DECIMAL_NUMBER;
}

// Спеціальний символ: розділовий знак (категорії P*) або символ (категорії S*).
// Літери інших абеток (é, ö) спеціальними символами більше не вважаються.
bool isSpecial(char32_t c)
{
    switch (uni_gc(c))
    {
    case UNI_CONNECTOR_PUNCTUATION: case UNI_DASH_PUNCTUATION:
    case UNI_OPEN_PUNCTUATION:      case UNI_CLOSE_PUNCTUATION:
    case UNI_INITIAL_PUNCTUATION:   case UNI_FINAL_PUNCTUATION:
    case UNI_OTHER_PUNCTUATION:
    case UNI_MATH_SYMBOL:     case UNI_CURRENCY_SYMBOL:
    case UNI_MODIFIER_SYMBOL: case UNI_OTHER_SYMBOL:
        return true;
    default:
        return false;
    }
}

// Чи є MAX_REPEAT + 1 однакових символів поспіль
bool hasRepeats(const std::vector<char32_t>& chars)
{
    std::size_t run = 1;
    for (std::size_t i = 1; i < chars.size(); ++i)
    {
        run = (chars[i] == chars[i - 1]) ? run + 1 : 1;
        if (run > MAX_REPEAT)
            return true;
    }
    return false;
}

// Робить велику літеру малою (латиниця та українська абетка)
char32_t toLowerChar(char32_t c)
{
    if (c >= 'A' && c <= 'Z') return c + 32;       // A–Z
    if (c >= 0x410 && c <= 0x42F) return c + 32;   // А–Я
    if (c == 0x404 || c == 0x406 || c == 0x407) return c + 80; // Є, І, Ї
    if (c == 0x490) return c + 1;                  // Ґ
    return c;
}

// Чи однакові два рядки, якщо не зважати на регістр літер
bool sameIgnoringCase(const std::string& a, const std::string& b)
{
    std::vector<char32_t> x = decodeUtf8(a);
    std::vector<char32_t> y = decodeUtf8(b);
    if (x.size() != y.size())
        return false;
    for (std::size_t i = 0; i < x.size(); ++i)
        if (toLowerChar(x[i]) != toLowerChar(y[i]))
            return false;
    return true;
}

// Чи входить пароль до переліку найпоширеніших.
// Перелік лежить у файлі common_passwords.txt поруч із програмою, по одному паролю в рядку.
bool commonListMissing = false; // true, якщо файл переліку не вдалося відкрити

bool isCommonPassword(const std::string& password)
{
    std::ifstream file("common_passwords.txt"); // відкриваємо файл для читання
    commonListMissing = !file.is_open();
    std::string line;
    while (std::getline(file, line))            // читаємо файл рядок за рядком
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();                     // прибираємо символ кінця рядка Windows
        if (sameIgnoringCase(line, password))
            return true;
    }
    return false;
}

// Основна функція: оцінює пароль, без жодного вводу-виводу
Report evaluatePassword(const std::string& password)
{
    Report report;
    std::vector<char32_t> chars = decodeUtf8(password);

    bool upper = false, lower = false, digit = false, special = false;
    for (char32_t c : chars)
    {
        if (isUpper(c)) upper = true;
        else if (isLower(c)) lower = true;
        else if (isDigit(c)) digit = true;
        else if (isSpecial(c)) special = true;
    }

    if (chars.size() < MIN_LENGTH)
        report.problems.push_back("занадто короткий (менше " + std::to_string(MIN_LENGTH) + " символів)");
    if (!digit)
        report.problems.push_back("немає цифр");
    if (!upper)
        report.problems.push_back("немає великих літер");
    if (!lower)
        report.problems.push_back("немає малих літер");
    if (!special)
        report.problems.push_back("немає спеціальних символів");
    if (hasRepeats(chars))
        report.problems.push_back("є повтори (" + std::to_string(MAX_REPEAT + 1) + " і більше однакових символів поспіль)");
    bool common = isCommonPassword(password);
    if (common)
        report.problems.push_back("входить до переліку найпоширеніших паролів");

    // Оцінка від 0 до 100: кожне правило додає свої бали
    int lengthPoints = 0;
    if (chars.size() >= 12) lengthPoints = 30;
    else if (chars.size() >= 8) lengthPoints = 20;
    else if (chars.size() >= MIN_LENGTH) lengthPoints = 10;
    int digitPoints = digit ? 15 : 0;
    int upperPoints = upper ? 15 : 0;
    int lowerPoints = lower ? 15 : 0;
    int specialPoints = special ? 15 : 0;
    int repeatPoints = hasRepeats(chars) ? 0 : 10;

    report.score = lengthPoints + digitPoints + upperPoints + lowerPoints + specialPoints + repeatPoints;
    report.breakdown = "довжина +" + std::to_string(lengthPoints) +
                       ", цифри +" + std::to_string(digitPoints) +
                       ", великі літери +" + std::to_string(upperPoints) +
                       ", малі літери +" + std::to_string(lowerPoints) +
                       ", спеціальні символи +" + std::to_string(specialPoints) +
                       ", повтори +" + std::to_string(repeatPoints);

    // Задача А: пароль із переліку найпоширеніших отримує не більше 10 балів
    if (common)
    {
        const int maxScore = 10;
        if (report.score > maxScore)
            report.score = maxScore;
        report.breakdown += "; пароль із переліку найпоширеніших, оцінку обмежено до " + std::to_string(maxScore);
    }

    return report;
}

bool isBlank(const std::string& text)
{
    for (char c : text)
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
            return false;
    return true;
}

// Обробляє введений пароль і повертає рядки відповіді програми.
// Нічого не виводить у консоль, тому її можна перевіряти автоматично.
std::vector<std::string> process(const std::string& password)
{
    std::vector<std::string> out;
    if (isBlank(password))
    {
        out.push_back("Помилка: пароль не може бути порожнім.");
        return out;
    }
    if (decodeUtf8(password).size() > MAX_LENGTH)
    {
        out.push_back("Помилка: пароль довший за " + std::to_string(MAX_LENGTH) + " символів.");
        return out;
    }
    // Пробіл на краю пароля майже завжди випадковий (скопійовано разом із паролем)
    // і його легко не помітити, тому такий ввід відхиляється з поясненням.
    const char first = password.front(), last = password.back();
    if (first == ' ' || first == '\t' || last == ' ' || last == '\t')
    {
        out.push_back("Помилка: пароль не може починатися або закінчуватися пробілом.");
        return out;
    }

    Report report = evaluatePassword(password);
    out.push_back("Оцінка: " + std::to_string(report.score) + "/100");
    out.push_back("Склад оцінки: " + report.breakdown);
    if (report.problems.empty())
    {
        out.push_back("Порушених правил немає.");
    }
    else
    {
        std::string line = "Порушено правила: ";
        for (std::size_t i = 0; i < report.problems.size(); ++i)
        {
            if (i > 0) line += ", ";
            line += report.problems[i];
        }
        out.push_back(line);
    }
    if (hasSequence(password))
        out.push_back("Попередження: пароль містить передбачувану послідовність на зразок «123» або «qwe».");
    if (commonListMissing)
        out.push_back("Попередження: файл common_passwords.txt не знайдено поруч із програмою, перевірку за переліком найпоширеніших паролів пропущено.");
    return out;
}

// ---------------- Набір контрольних прикладів (запуск: password_checker --test) ----------------
// Очікувані виходи обчислено вручну ДО запуску програми.
struct TestCase
{
    std::string input;      // що подаємо на вхід
    std::string expected;   // що очікуємо на виході (рядки через « | »)
};

std::string joinLines(const std::vector<std::string>& lines)
{
    std::string s;
    for (std::size_t i = 0; i < lines.size(); ++i)
        s += (i > 0 ? " | " : "") + lines[i];
    return s;
}

int runTests()
{
    std::string max128, over129;                // межа довжини: 128 і 129 символів
    for (int i = 0; i < 32; ++i) max128 += "Aa1!";
    over129 = max128 + "A";
    const std::string seqWarn = "Попередження: пароль містить передбачувану послідовність на зразок «123» або «qwe».";

    std::vector<TestCase> cases = {
        // обов'язкові приклади варіанта 14
        { "",          "Помилка: пароль не може бути порожнім." },
        { "a",         "Оцінка: 25/100 | Склад оцінки: довжина +0, цифри +0, великі літери +0, малі літери +15, спеціальні символи +0, повтори +10 | Порушено правила: занадто короткий (менше 6 символів), немає цифр, немає великих літер, немає спеціальних символів" },
        { "P@ssw0rd",  "Оцінка: 10/100 | Склад оцінки: довжина +20, цифри +15, великі літери +15, малі літери +15, спеціальні символи +15, повтори +10; пароль із переліку найпоширеніших, оцінку обмежено до 10 | Порушено правила: входить до переліку найпоширеніших паролів" },
        // звичайні входи
        { "MyS3cure#Pass", "Оцінка: 100/100 | Склад оцінки: довжина +30, цифри +15, великі літери +15, малі літери +15, спеціальні символи +15, повтори +10 | Порушених правил немає." },
        { "Qwert1!",   "Оцінка: 80/100 | Склад оцінки: довжина +10, цифри +15, великі літери +15, малі літери +15, спеціальні символи +15, повтори +10 | Порушених правил немає. | " + seqWarn },
        { "Пароль123", "Оцінка: 75/100 | Склад оцінки: довжина +20, цифри +15, великі літери +15, малі літери +15, спеціальні символи +0, повтори +10 | Порушено правила: немає спеціальних символів | " + seqWarn },
        // межові значення довжини
        { max128,      "Оцінка: 100/100 | Склад оцінки: довжина +30, цифри +15, великі літери +15, малі літери +15, спеціальні символи +15, повтори +10 | Порушених правил немає." },
        { over129,     "Помилка: пароль довший за 128 символів." },
        // некоректний вхід: пробіл на початку або в кінці
        { " Qwerty1!", "Помилка: пароль не може починатися або закінчуватися пробілом." },
        { "Qwerty1! ", "Помилка: пароль не може починатися або закінчуватися пробілом." },
    };

    int passed = 0;
    for (const TestCase& c : cases)
    {
        std::string actual = joinLines(process(c.input));
        bool ok = (actual == c.expected);
        if (ok) passed++;
        std::string shown = c.input.size() > 20 ? c.input.substr(0, 8) + "…(" + std::to_string(c.input.size()) + " симв.)" : c.input;
        std::cout << (ok ? "ЗБІГ     " : "ПОМИЛКА  ") << "вхід «" << shown << "»" << std::endl;
        if (!ok)
        {
            std::cout << "    очікується: " << c.expected << std::endl;
            std::cout << "    фактично:   " << actual << std::endl;
        }
    }
    std::cout << "Пройшло " << passed << " з " << cases.size() << std::endl;
    return static_cast<int>(cases.size()) - passed;
}

#ifdef _WIN32
// Чи підключено стандартний ввід до вікна консолі (а не до файлу чи каналу)
bool stdinIsConsole()
{
    DWORD mode;
    return GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode) != 0;
}
#endif

// Читає рядок вводу в UTF-8. У консолі Windows кирилиця читається через ReadConsoleW,
// бо звичайне читання байтів у консолі повертає її неправильно.
std::string readLine()
{
    std::string text;
#ifdef _WIN32
    if (stdinIsConsole())
    {
        wchar_t buf[1024];
        DWORD read = 0;
        std::wstring w;
        while (ReadConsoleW(GetStdHandle(STD_INPUT_HANDLE), buf, 1024, &read, nullptr) && read > 0)
        {
            w.append(buf, read);
            if (w.back() == L'\n') break;
        }
        while (!w.empty() && (w.back() == L'\n' || w.back() == L'\r'))
            w.pop_back();
        int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
        text.resize(n);
        WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &text[0], n, nullptr, nullptr);
        return text;
    }
#endif
    std::getline(std::cin, text);
    if (!text.empty() && text.back() == '\r')
        text.pop_back();
    return text;
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // українські літери у вікні консолі Windows
#endif
    if (argc > 1 && std::string(argv[1]) == "--test")
        return runTests();

    std::cout << "Перевірка надійності пароля" << std::endl;
    std::cout << "Введіть пароль: ";

    std::string password = readLine();

    std::vector<std::string> lines = process(password);
    for (const std::string& line : lines)
        std::cout << line << std::endl;

#ifdef _WIN32
    // Якщо програму запущено подвійним клацанням, вікно не повинно закритися одразу
    if (stdinIsConsole())
    {
        std::cout << std::endl << "Натисніть Enter, щоб вийти..." << std::flush;
        readLine();
    }
#endif
    return lines[0].rfind("Помилка", 0) == 0 ? 1 : 0;
}
