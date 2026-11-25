#include <iostream>
#include <string>
#include <vector>

// Межі правил перевірки
const std::size_t MIN_LENGTH = 6;     // мінімальна довжина пароля
const std::size_t MAX_LENGTH = 128;   // максимальна довжина пароля

struct Report
{
    std::vector<std::string> problems; // які правила порушено
    std::string level;                 // слабкий / середній / сильний
};

// Розкладає UTF-8 рядок на символи (кирилиця займає 2 байти)
std::vector<char32_t> decodeUtf8(const std::string& text)
{
    std::vector<char32_t> result;
    std::size_t i = 0;
    while (i < text.size())
    {
        unsigned char c = static_cast<unsigned char>(text[i]);
        std::size_t len = 1;
        char32_t cp = c;
        if ((c >> 5) == 0x6) { len = 2; cp = c & 0x1F; }
        else if ((c >> 4) == 0xE) { len = 3; cp = c & 0x0F; }
        else if ((c >> 3) == 0x1E) { len = 4; cp = c & 0x07; }
        if (i + len > text.size()) { len = 1; cp = c; }
        for (std::size_t k = 1; k < len; ++k)
            cp = (cp << 6) | (static_cast<unsigned char>(text[i + k]) & 0x3F);
        result.push_back(cp);
        i += len;
    }
    return result;
}

bool isBlank(const std::string& text)
{
    for (char c : text)
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
            return false;
    return true;
}

// Основна функція: оцінює пароль, без жодного вводу-виводу
Report evaluatePassword(const std::string& password)
{
    Report report;
    std::vector<char32_t> chars = decodeUtf8(password);

    if (chars.size() < MIN_LENGTH)
        report.problems.push_back("занадто короткий (менше " + std::to_string(MIN_LENGTH) + " символів)");

    return report;
}

int main()
{
    std::cout << "Перевірка надійності пароля" << std::endl;
    std::cout << "Введіть пароль: ";

    std::string password;
    std::getline(std::cin, password);
    if (!password.empty() && password.back() == '\r')
        password.pop_back();

    if (isBlank(password))
    {
        std::cout << "Помилка: пароль не може бути порожнім." << std::endl;
        return 1;
    }
    if (decodeUtf8(password).size() > MAX_LENGTH)
    {
        std::cout << "Помилка: пароль довший за " << MAX_LENGTH << " символів." << std::endl;
        return 1;
    }

    Report report = evaluatePassword(password);
    if (report.problems.empty())
    {
        std::cout << "Усі правила виконано." << std::endl;
    }
    else
    {
        std::cout << "Порушено правила: ";
        for (std::size_t i = 0; i < report.problems.size(); ++i)
        {
            if (i > 0) std::cout << ", ";
            std::cout << report.problems[i];
        }
        std::cout << std::endl;
    }
    return 0;
}
