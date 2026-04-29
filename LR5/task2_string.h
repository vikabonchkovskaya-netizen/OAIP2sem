#ifndef TASK2_STRING_H
#define TASK2_STRING_H

#include <iostream>
#include <memory>
#include <cstring>
#include <stdexcept>

class MyString {
private:
    std::unique_ptr<char[]> data;
    size_t length;

public:
    // Конструкторы
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    MyString(MyString&& other) noexcept;

    // Деструктор
    ~MyString();

    // Операторы присваивания
    MyString& operator=(const MyString& other);
    MyString& operator=(MyString&& other) noexcept;
    MyString& operator=(const char* str);

    // Оператор доступа к символу
    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    // Операторы сравнения
    bool operator==(const MyString& other) const;
    bool operator!=(const MyString& other) const;
    bool operator<(const MyString& other) const;
    bool operator>(const MyString& other) const;

    // Оператор конкатенации
    MyString operator+(const MyString& other) const;
    MyString& operator+=(const MyString& other);

    // Геттеры
    size_t size() const { return length; }
    const char* c_str() const { return data.get(); }
    bool empty() const { return length == 0; }

    // Итератор
    class Iterator {
    private:
        char* ptr;
    public:
        Iterator(char* p) : ptr(p) {}
        char& operator*() { return *ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& other) const { return ptr != other.ptr; }
    };

    Iterator begin() { return Iterator(data.get()); }
    Iterator end() { return Iterator(data.get() + length); }
};

// Глобальные функции
namespace StringFunctions {
void* memcpy(void* s1, const void* s2, size_t n);
void* memmove(void* s1, const void* s2, size_t n);
char* strcpy(char* s1, const char* s2);
char* strncpy(char* s1, const char* s2, size_t n);
char* strcat(char* s1, const char* s2);
char* strncat(char* s1, const char* s2, size_t n);
int memcmp(const void* s1, const void* s2, size_t n);
int strcmp(const char* s1, const char* s2);
int strncmp(const char* s1, const char* s2, size_t n);
int strcoll(const char* s1, const char* s2);
size_t strxfrm(char* s1, const char* s2, size_t n);
char* strtok(char* s1, const char* s2);
void* memset(void* s, int c, size_t n);
char* strerror(int errnum);
size_t strlen(const char* s);
}

#endif // TASK2_STRING_H
