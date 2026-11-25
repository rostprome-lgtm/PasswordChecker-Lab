#include <iostream>
#include <string>
#include <vector>

bool isBlank(const std::string& text)
{
    for (char c : text)
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n')
            return false;
    return true;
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
    std::cout << "Пароль прийнято." << std::endl;
    return 0;
}
