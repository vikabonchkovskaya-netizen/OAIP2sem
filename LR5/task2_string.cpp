#include "task2_string.h"
#include <algorithm>
#include <cstdio>

// ==================== MyString ====================
MyString::MyString() : length(0) {
    data = std::make_unique<char[]>(1);
    data[0] = '\0';
}

MyString::MyString(const char* str) {
    if (str == nullptr) {
        length = 0;
        data = std::make_unique<char[]>(1);
        data[0] = '\0';
    } else {
        length = StringFunctions::strlen(str);
        data = std::make_unique<char[]>(length + 1);
        StringFunctions::strcpy(data.get(), str);
    }
}

MyString::MyString(const MyString& other) : length(other.length) {
    data = std::make_unique<char[]>(length + 1);
    StringFunctions::strcpy(data.get(), other.data.get());
}

MyString::MyString(MyString&& other) noexcept
    : data(std::move(other.data)), length(other.length) {
    other.length = 0;
}

MyString::~MyString() {}

MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        length = other.length;
        data = std::make_unique<char[]>(length + 1);
        StringFunctions::strcpy(data.get(), other.data.get());
    }
    return *this;
}

MyString& MyString::operator=(MyString&& other) noexcept {
    if (this != &other) {
        data = std::move(other.data);
        length = other.length;
        other.length = 0;
    }
    return *this;
}

MyString& MyString::operator=(const char* str) {
    if (str == nullptr) {
        length = 0;
        data = std::make_unique<char[]>(1);
        data[0] = '\0';
    } else {
        length = StringFunctions::strlen(str);
        data = std::make_unique<char[]>(length + 1);
        StringFunctions::strcpy(data.get(), str);
    }
    return *this;
}

char& MyString::operator[](size_t index) {
    if (index >= length) throw std::out_of_range("Index out of range");
    return data[index];
}

const char& MyString::operator[](size_t index) const {
    if (index >= length) throw std::out_of_range("Index out of range");
    return data[index];
}

bool MyString::operator==(const MyString& other) const {
    return StringFunctions::strcmp(data.get(), other.data.get()) == 0;
}

bool MyString::operator!=(const MyString& other) const {
    return StringFunctions::strcmp(data.get(), other.data.get()) != 0;
}

bool MyString::operator<(const MyString& other) const {
    return StringFunctions::strcmp(data.get(), other.data.get()) < 0;
}

bool MyString::operator>(const MyString& other) const {
    return StringFunctions::strcmp(data.get(), other.data.get()) > 0;
}

MyString MyString::operator+(const MyString& other) const {
    MyString result;
    result.length = length + other.length;
    result.data = std::make_unique<char[]>(result.length + 1);
    StringFunctions::strcpy(result.data.get(), data.get());
    StringFunctions::strcat(result.data.get(), other.data.get());
    return result;
}

MyString& MyString::operator+=(const MyString& other) {
    *this = *this + other;
    return *this;
}

// ==================== StringFunctions ====================
namespace StringFunctions {

void* memcpy(void* s1, const void* s2, size_t n) {
    unsigned char* dest = static_cast<unsigned char*>(s1);
    const unsigned char* src = static_cast<const unsigned char*>(s2);
    for (size_t i = 0; i < n; ++i) {
        dest[i] = src[i];
    }
    return s1;
}

void* memmove(void* s1, const void* s2, size_t n) {
    unsigned char* dest = static_cast<unsigned char*>(s1);
    const unsigned char* src = static_cast<const unsigned char*>(s2);

    if (dest < src) {
        for (size_t i = 0; i < n; ++i) {
            dest[i] = src[i];
        }
    } else {
        for (size_t i = n; i > 0; --i) {
            dest[i-1] = src[i-1];
        }
    }
    return s1;
}

char* strcpy(char* s1, const char* s2) {
    char* dest = s1;
    while ((*dest++ = *s2++) != '\0');
    return s1;
}

char* strncpy(char* s1, const char* s2, size_t n) {
    char* dest = s1;
    size_t i;
    for (i = 0; i < n && s2[i] != '\0'; ++i) {
        dest[i] = s2[i];
    }
    for (; i < n; ++i) {
        dest[i] = '\0';
    }
    return s1;
}

char* strcat(char* s1, const char* s2) {
    char* dest = s1;
    while (*dest != '\0') ++dest;
    while ((*dest++ = *s2++) != '\0');
    return s1;
}

char* strncat(char* s1, const char* s2, size_t n) {
    char* dest = s1;
    while (*dest != '\0') ++dest;
    size_t i;
    for (i = 0; i < n && s2[i] != '\0'; ++i) {
        *dest++ = s2[i];
    }
    *dest = '\0';
    return s1;
}

int memcmp(const void* s1, const void* s2, size_t n) {
    const unsigned char* str1 = static_cast<const unsigned char*>(s1);
    const unsigned char* str2 = static_cast<const unsigned char*>(s2);

    for (size_t i = 0; i < n; ++i) {
        if (str1[i] != str2[i]) {
            return str1[i] - str2[i];
        }
    }
    return 0;
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        ++s1;
        ++s2;
    }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

int strncmp(const char* s1, const char* s2, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        if (s1[i] == '\0') return 0;
    }
    return 0;
}

int strcoll(const char* s1, const char* s2) {
    return strcmp(s1, s2);
}

size_t strxfrm(char* s1, const char* s2, size_t n) {
    size_t len = strlen(s2);
    if (n > 0) {
        strncpy(s1, s2, n);
        s1[n-1] = '\0';
    }
    return len;
}

char* strtok(char* s1, const char* s2) {
    static char* saved = nullptr;

    if (s1 == nullptr) s1 = saved;
    if (s1 == nullptr) return nullptr;

    while (*s1 && strchr(s2, *s1)) ++s1;
    if (*s1 == '\0') return nullptr;

    char* start = s1;
    while (*s1 && !strchr(s2, *s1)) ++s1;

    if (*s1) {
        *s1 = '\0';
        saved = s1 + 1;
    } else {
        saved = nullptr;
    }

    return start;
}

void* memset(void* s, int c, size_t n) {
    unsigned char* str = static_cast<unsigned char*>(s);
    for (size_t i = 0; i < n; ++i) {
        str[i] = static_cast<unsigned char>(c);
    }
    return s;
}

char* strerror(int errnum) {
    static char buffer[100];
    snprintf(buffer, sizeof(buffer), "Error %d", errnum);
    return buffer;
}

size_t strlen(const char* s) {
    size_t len = 0;
    while (s[len] != '\0') ++len;
    return len;
}

} // namespace StringFunctions
