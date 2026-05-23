#pragma once

#include <cstddef>
#include <cstring>
#include <cstdarg>
#include <cstdio>

namespace cstring
{
    void* memchr(const void* str, int c, size_t n)
    {
        const unsigned char* p = static_cast<const unsigned char*>(str);
        unsigned char uc = static_cast<unsigned char>(c);
        for (size_t i = 0; i < n; ++i)
        {
            if (p[i] == uc)
                return const_cast<unsigned char*>(p + i);
        }
        return nullptr;
    }

    int memcmp(const void* str1, const void* str2, size_t n)
    {
        const unsigned char* p1 = static_cast<const unsigned char*>(str1);
        const unsigned char* p2 = static_cast<const unsigned char*>(str2);
        for (size_t i = 0; i < n; ++i)
        {
            if (p1[i] != p2[i])
                return (int)(p1[i]) - (int)(p2[i]);
        }
        return 0;
    }

    void* memcpy(void* dest, const void* src, size_t n)
    {
        unsigned char* d = static_cast<unsigned char*>(dest);
        const unsigned char* s = static_cast<const unsigned char*>(src);
        for (size_t i = 0; i < n; ++i)
            d[i] = s[i];
        return dest;
    }

    void* memset(void* str, int c, size_t n)
    {
        unsigned char* p = static_cast<unsigned char*>(str);
        unsigned char uc = static_cast<unsigned char>(c);
        for (size_t i = 0; i < n; ++i)
            p[i] = uc;
        return str;
    }

    char* strncat(char* dest, const char* src, size_t n)
    {
        char* d = dest;
        // find end of dest
        while (*d)
            ++d;
        size_t i = 0;
        while (i < n && src[i])
        {
            d[i] = src[i];
            ++i;
        }
        d[i] = '\0';
        return dest;
    }

    char* strchr(const char* str, int c)
    {
        const char ch = static_cast<char>(c);
        for (; *str; ++str)
        {
            if (*str == ch)
                return const_cast<char*>(str);
        }
        if (ch == '\0')
            return const_cast<char*>(str);
        return nullptr;
    }

    int strncmp(const char* str1, const char* str2, size_t n)
    {
        if (n == 0) return 0;
        for (size_t i = 0; i < n; ++i)
        {
            unsigned char c1 = static_cast<unsigned char>(str1[i]);
            unsigned char c2 = static_cast<unsigned char>(str2[i]);
            if (c1 != c2)
                return (int)c1 - (int)c2;
            if (c1 == '\0')
                return 0;
        }
        return 0;
    }

    char* strncpy(char* dest, const char* src, size_t n)
    {
        size_t i = 0;
        for (; i < n && src[i]; ++i)
            dest[i] = src[i];
        for (; i < n; ++i)
            dest[i] = '\0';
        return dest;
    }

    size_t strcspn(const char* str1, const char* str2)
    {
        size_t i = 0;
        for (; str1[i]; ++i)
        {
            for (size_t j = 0; str2[j]; ++j)
            {
                if (str1[i] == str2[j])
                    return i;
            }
        }
        return i;
    }

    /*char *strerror(int errnum)
    {
        return const_cast<char*>(std::strerror(errnum));
    }*/

    size_t strlen(const char* str)
    {
        const char* s = str;
        while (*s) ++s;
        return static_cast<size_t>(s - str);
    }

    char* strpbrk(const char* str1, const char* str2)
    {
        for (; *str1; ++str1)
        {
            for (const char* p = str2; *p; ++p)
            {
                if (*str1 == *p)
                    return const_cast<char*>(str1);
            }
        }
        return nullptr;
    }

    //Переменное кол-во параметров
    //(вариадические функции)
    int sprintf(char* str, const char* format, ...)
    {
        va_list args;//набор параметров
        va_start(args, format);//установка указателя
        char* out = str;

        //%c - char                 %d(%i) %s
        auto append_char = [&](char c)
            {
                *out = c;
                out++;
            };

        auto append_str = [&](const char* s)
            {
                if (s == nullptr)
                {
                    return;
                }

                while (*s != '\0')
                {
                    *out = *s;
                    out++;
                    s++;
                }
            };

        auto append_unsigned = [&](const unsigned long long value, const int base)
            {
                //Перевести число из 10-чной в другую систему счисления
                //и представить это число в виде строки
                char buff[65];
                const char digits[] = "0123456789ABCDEF";

                unsigned long long val = value;

                size_t i = 0;

                if (val == 0)
                {
                    buff[i] = '0';
                    i++;
                }
                else
                {
                    for (; val != 0; ++i)
                    {
                        buff[i] = digits[val % base];
                        val /= base;
                    }
                }

                //Реверс числа
                for (int j = i - 1; j >= 0; --j)
                {
                    *out = buff[j];
                    out++;
                }
            };

        auto append_signed = [&](const long long value, const int base)
            {
                if (value < 0)
                {
                    append_char('-');
                    append_unsigned(-value, base);
                }
                else
                {
                    append_unsigned(value, base);
                }
            };

        auto append_float_unsigned = [&](const double value)
            {
                append_unsigned(value, 10);//Запихнули 5
                append_char('.');

                double val = value - (unsigned long long)value;//0.75

                while (val != 0.0)
                {
                    val *= 10;//7.5
                    append_unsigned(val, 10);
                    val = val - (unsigned long long)val;
                }

            };

        auto append_float_signed = [&](const double value)
            {
                if (value < 0)
                {
                    append_char('-');
                    append_float_unsigned(-value);
                }
                else
                {
                    append_float_unsigned(value);
                }
            };



        //sprintf("%i", buff, num);
        const char* f = format;
        while (f != nullptr && *f != '\0')
        {
            if (*f != '%')
            {
                append_char(*f++);
                continue;
            }
            f++; //Под вопросом

            if (*f == '%')
            {
                append_char('%');
                f++;
                continue;
            }

            char spec = *f;
            f++;
            switch (spec)
            {
            case 'd': case 'i':
            {
                int value = va_arg(args, int);
                append_signed(value, 10);
                break;
            }
            case 'c':
            {
                char value = va_arg(args, char);
                append_char(value);
                break;
            }
            case 's':
            {
                const char* str = va_arg(args, const char*);
                append_str(str);
                break;
            }
            case 'f':
            {
                double value = va_arg(args, double);
                append_float_signed(value);
                break;
            }
            }
        }

        *out = '\0';
        va_end(args);//освобождение va_list (сброс указ.)

        return 0;
    }

    int sscanf(const char* str, const char* format, ...)
    {
        va_list args;
        va_start(args, format);

        int assigned = 0;

        char* str_ptr = (char*)str;

        while (format && *format != '\0')// (*format)
        {
            //Скипаем все пробелы
            if (isspace(*format))
            {
                while (isspace(*format)) format++;
                while (isspace(*str_ptr)) str_ptr++;
                continue;
            }
            //Скипаем все пробелы

            //если какой-то обычный символ попался
            if (*format != '%')
            {
                if (*str_ptr != *format) break;

                str_ptr++;
                format++;

                continue;
            }

            //здесь ситуация, когда встретили неприятеля-вонючку
            //вот тут я наткнулся на процент;
            format++;//тут я проспустил %
            //тут у меня уже буква после процента (      точно ли буква? :(    )

            switch (*format)
            {
            case 'd': case 'i':
            {
                int* param = va_arg(args, int*);
                char* end;

                long number = std::strtol(str_ptr, &end, 10);
                if (str_ptr == end) break;

                *param = number;
                str_ptr = end;

                assigned++;
                break;
            }
            case 's':
            {
                //Сделаем сейчас!
                break;
            }
            case 'c':
            {

                break;
            }
            case 'f':
            {
                double* param = va_arg(args, double*);
                char* end;

                double val = std::strtod(str_ptr, &end);
                if (str_ptr == end) break;

                *param = val;

                str_ptr = end;
                assigned++;
                break;
            }
            case 'p':
            {
                void** param = va_arg(args, void**);
                char* end;

                unsigned long long val = std::strtoull(str_ptr, &end, 16);
                if (str_ptr == end) break;

                *param = (void*)(uintptr_t)val;

                str_ptr = end;
                assigned++;
                break;
            }
            case 'x':
            case 'X':
            {
                unsigned long long* param = va_arg(args, unsigned long long*);
                char* end;

                unsigned long long val = std::strtoull(str_ptr, &end, 16);
                if (str_ptr == end) break;

                *param = val;

                str_ptr = end;
                assigned++;
                break;
            }



            default:
            {
                std::cout << "DEBUG BREAK" << std::endl;
                break;
            }
            }

            format++;
        }

        va_end(args);
        return assigned;
    }
}