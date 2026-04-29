#include "date.h"
#include <QDate>  // Используем Qt для получения текущей даты
#include <sstream>
#include <iomanip>

// Конструктор по умолчанию - устанавливает текущую дату
Date::Date() {
    QDate currentDate = QDate::currentDate();
    this->day = currentDate.day();
    this->month = currentDate.month();
    this->year = currentDate.year();
}

// Конструктор с параметрами
Date::Date(int d, int m, int y) {
    if (!isValidDate(d, m, y)) {
        throw std::invalid_argument("Некорректная дата: " +
                                    std::to_string(d) + "." + std::to_string(m) + "." + std::to_string(y));
    }
    this->day = d;
    this->month = m;
    this->year = y;
}

// Проверка корректности даты
bool Date::isValidDate(int d, int m, int y) const {
    if (y < 1 || y > 9999) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1) return false;

    int days = daysInMonth(m, y);
    return d <= days;
}

// Количество дней в месяце
int Date::daysInMonth(int m, int y) const {
    switch(m) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        return IsLeap() ? 29 : 28;
    default:
        return 0;
    }
}

// Установка даты с проверкой
void Date::setDate(int d, int m, int y) {
    if (!isValidDate(d, m, y)) {
        throw std::invalid_argument("Некорректная дата");
    }
    day = d;
    month = m;
    year = y;
}

// Проверка на високосный год
bool Date::IsLeap() const {
    // Год високосный, если:
    // - делится на 4, но не делится на 100
    // - или делится на 400
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Следующий день
Date Date::NextDay() const {
    int d = day;
    int m = month;
    int y = year;

    d++;
    if (d > daysInMonth(m, y)) {
        d = 1;
        m++;
        if (m > 12) {
            m = 1;
            y++;
        }
    }

    return Date(d, m, y);
}

// Предыдущий день
Date Date::PreviousDay() const {
    int d = day;
    int m = month;
    int y = year;

    d--;
    if (d < 1) {
        m--;
        if (m < 1) {
            m = 12;
            y--;
        }
        d = daysInMonth(m, y);
    }

    return Date(d, m, y);
}

// Номер недели в году
short Date::WeekNumber() const {
    // Используем алгоритм ISO 8601
    QDate qDate(year, month, day);
    return qDate.weekNumber();
}

// Дней до дня рождения
int Date::DaysTillYourBirthday(Date birthdaydate) const {
    // Создаем дату дня рождения в текущем году
    int currentYear = year;
    Date nextBirthday(birthdaydate.getDay(), birthdaydate.getMonth(), currentYear);

    // Если день рождения уже прошел в этом году
    if (*this > nextBirthday) {
        nextBirthday = Date(birthdaydate.getDay(), birthdaydate.getMonth(), currentYear + 1);
    }

    return Duration(nextBirthday);
}

// Разница в днях между датами
int Date::Duration(Date date) const {
    // Преобразуем даты в количество дней от начала эры
    auto daysFromDate = [](const Date& d) -> int {
        int y = d.getYear();
        int m = d.getMonth();
        int day = d.getDay();

        // Алгоритм преобразования даты в количество дней
        if (m <= 2) {
            y--;
            m += 12;
        }

        return 365 * y + y / 4 - y / 100 + y / 400 +
               (153 * (m - 3) + 2) / 5 + day - 1;
    };

    return abs(daysFromDate(*this) - daysFromDate(date));
}

// Преобразование в строку
std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << day << "."
        << std::setfill('0') << std::setw(2) << month << "."
        << std::setfill('0') << std::setw(4) << year;
    return oss.str();
}

// Перегрузка операторов сравнения
bool Date::operator==(const Date& other) const {
    return (day == other.day && month == other.month && year == other.year);
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator>(const Date& other) const {
    return !(*this < other || *this == other);
}
