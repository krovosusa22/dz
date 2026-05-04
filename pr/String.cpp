#include "String.h"
#include <iostream>
#include <conio.h>
#include <cstring>

String::String()
    :String(80)
{
}

String::String(const size_t& size)
    :size{ size }
{
    this->str = new char[this->size] {};
    ++counter;
}

String::String(const char* str)
{
    this->size = strlen(str) + 1;
    copyStr(this->str, str);
    ++counter;
}

String::String(const String& other)
    :String(other.str)
{
}

String::~String()
{
    if (this->str != nullptr)
    {
        delete[] this->str;
        this->str = nullptr;
        --counter;
    }
}

void String::operator=(const String& other)
{
    if (this != &other)
    {
        this->size = other.size;
        copyStr(this->str, other.str);
    }
}

void String::input()
{
    int c;
    size_t i = 0;

    while (true)
    {
        c = _getch();

        if (c == 13)
            break;

        if (i == size - 1)
        {
            auto tmp = new char[size * 2] {};
            strcpy_s(tmp, size, this->str);
            delete[] this->str;

            this->size *= 2;
            this->str = tmp;
        }

        std::cout << (char)c;
        this->str[i++] = c;
    }

    this->str[i] = '\0';
}

void String::print() const
{
    if (str != nullptr)
        std::cout << str;
}

char* String::concat(const char* other)
{
    size_t newSize = strlen(this->str) + strlen(other) + 1;
    char* result = new char[newSize];

    strcpy_s(result, newSize, this->str);
    strcat_s(result, newSize, other);

    return result;
}

char* String::intersect(const char* other)
{
    size_t len1 = strlen(this->str);
    size_t len2 = strlen(other);

    char* result = new char[len1 + 1] {};

    size_t k = 0;

    for (size_t i = 0; i < len1; i++)
    {
        for (size_t j = 0; j < len2; j++)
        {
            if (this->str[i] == other[j])
            {
                result[k++] = this->str[i];
                break;
            }
        }
    }

    result[k] = '\0';
    return result;
}

size_t String::getCounter()
{
    return counter;
}

int String::compare(const String& str1, const String& str2)
{
    int res = strcmp(str1.str, str2.str);

    if (res == 0) return 0;
    if (res > 0) return 1;
    return -1;
}

void String::sort(String* lines)
{
    for (int i = 0; lines[i].str != nullptr; i++)
    {
        for (int j = i + 1; lines[j].str != nullptr; j++)
        {
            if (compare(lines[i], lines[j]) > 0)
            {
                String temp = lines[i];
                lines[i] = lines[j];
                lines[j] = temp;
            }
        }
    }
}

void String::copyStr(char*& dest, const char* source)
{
    size_t size = strlen(source);

    if (dest != nullptr)
        delete[] dest;

    dest = new char[size + 1];
    strcpy_s(dest, size + 1, source);
}

size_t String::counter = 0;