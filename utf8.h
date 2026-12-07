#pragma once
#include <string>
#include <vector>

// Розкладає UTF-8 рядок на символи (кирилиця займає 2 байти)
inline std::vector<char32_t> decodeUtf8(const std::string& text)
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
