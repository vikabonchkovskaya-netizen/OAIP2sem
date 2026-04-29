#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <stdexcept>
#include <string>

class Date {
private:
    // Инкапсуляция: все переменные объявлены как private
    int day;
    int month;
    int year;

    // Вспомогательный метод для проверки корректности даты
    bool isValidDate(int d, int m, int y) const;

    // Количество дней в месяце
    int daysInMonth(int m, int y) const;

public:
    // Конструкторы
    Date();  // Конструктор по умолчанию (текущая дата)
    Date(int d, int m, int y);  // Конструктор с параметрами

    // Геттеры (доступ к private полям)
    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }

    // Сеттеры с проверкой
    void setDate(int d, int m, int y);

    // Основные методы по заданию
    Date NextDay() const;  // Следующий день
    Date PreviousDay() const;  // Предыдущий день
    bool IsLeap() const;  // Високосный год
    short WeekNumber() const;  // Номер недели в году
    int DaysTillYourBirthday(Date birthdaydate) const;  // Дней до дня рождения
    int Duration(Date date) const;  // Разница в днях между датами

    // Преобразование в строку
    std::string toString() const;

    // Перегрузка оператора сравнения
    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
};

#endif // DATE_H
