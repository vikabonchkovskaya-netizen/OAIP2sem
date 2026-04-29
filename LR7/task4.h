#ifndef TASK4_H
#define TASK4_H

#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include <QString>
#include <stdexcept>

template<typename Key, typename Value>
class Task4
{
private:
    // Структура для хранения элемента в таблице
    struct Bucket
    {
        Key key;
        Value value;
        bool occupied; // Занята ли ячейка
        bool deleted;  // Удален ли элемент (для lazy deletion)

        Bucket() : occupied(false), deleted(false) {}
        Bucket(const Key& k, const Value& v) : key(k), value(v), occupied(true), deleted(false) {}
    };

    std::vector<Bucket> m_table;
    size_t m_size;
    size_t m_capacity;

    // Константа для мультипликативного метода (Золотое сечение)
    const double A = 0.6180339887498948482;

public:
    explicit Task4(size_t capacity = 16)
        : m_table(capacity), m_size(0), m_capacity(capacity) {}

    // === МЕТОДЫ ВСТАВКИ И УДАЛЕНИЯ ===

    bool insert(const Key& key, const Value& value)
    {
        if (static_cast<double>(m_size) / m_capacity > 0.7)
            return false; // Таблица слишком заполнена

        // Пробуем вставить
        for (size_t i = 0; i < m_capacity; ++i)
        {
            size_t idx = (hashModular(key) + i) % m_capacity;

            if (!m_table[idx].occupied || m_table[idx].deleted)
            {
                m_table[idx] = Bucket(key, value);
                ++m_size;
                return true;
            }

            if (m_table[idx].key == key && !m_table[idx].deleted)
            {
                m_table[idx].value = value; // Обновляем, если ключ уже есть
                return true;
            }
        }
        return false;
    }

    bool remove(const Key& key)
    {
        for (size_t i = 0; i < m_capacity; ++i)
        {
            size_t idx = (hashModular(key) + i) % m_capacity;

            if (!m_table[idx].occupied)
                return false; // Дошли до пустой ячейки

            if (m_table[idx].key == key && !m_table[idx].deleted)
            {
                m_table[idx].deleted = true; // Soft delete
                --m_size;
                return true;
            }
        }
        return false;
    }

    void clear()
    {
        m_table.clear();
        m_table.resize(m_capacity);
        m_size = 0;
    }

    // === ПОЛУЧЕНИЕ ИНФОРМАЦИИ ===

    size_t size() const { return m_size; }
    size_t capacity() const { return m_capacity; }

    double getLoadFactor() const
    {
        if (m_capacity == 0) return 0;
        return static_cast<double>(m_size) / m_capacity;
    }

    // === ХЕШ-ФУНКЦИИ ===

    // 1. Модульный метод: key % size
    size_t hashModular(Key key) const
    {
        return std::abs((int)key) % m_capacity;
    }

    // 2. Мультипликативный метод: floor(size * ((key * A) % 1))
    size_t hashMultiplicative(Key key) const
    {
        double val = key * A;
        double fractional = val - std::floor(val); // Берем только дробную часть
        return static_cast<size_t>(m_capacity * fractional);
    }

    // === ЗАМЕРЫ ВРЕМЕНИ (С усреднением для точности) ===

    long long searchTimeMultiplicative(const Key& key) const
    {
        // Чтобы измерение было точным, повторяем поиск 1000 раз
        const int iterations = 1000;

        auto start = std::chrono::high_resolution_clock::now();

        for (int k = 0; k < iterations; ++k)
        {
            for (size_t i = 0; i < m_capacity; ++i)
            {
                size_t idx = (hashMultiplicative(key) + i) % m_capacity;

                if (!m_table[idx].occupied) break; // Не нашли

                if (m_table[idx].key == key && !m_table[idx].deleted)
                {
                    auto end = std::chrono::high_resolution_clock::now();
                    long long total = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
                    return total / iterations; // Возвращаем среднее время
                }
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / iterations;
    }

    long long searchTimeModular(const Key& key) const
    {
        const int iterations = 1000;

        auto start = std::chrono::high_resolution_clock::now();

        for (int k = 0; k < iterations; ++k)
        {
            for (size_t i = 0; i < m_capacity; ++i)
            {
                size_t idx = (hashModular(key) + i) % m_capacity;

                if (!m_table[idx].occupied) break;

                if (m_table[idx].key == key && !m_table[idx].deleted)
                {
                    auto end = std::chrono::high_resolution_clock::now();
                    long long total = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
                    return total / iterations;
                }
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / iterations;
    }
};

#endif // TASK4_H
