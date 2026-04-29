#ifndef TASK4_H
#define TASK4_H

#include <cstddef>

// Базовый класс итератора
template <typename T>
class BaseIterator
{
protected:
    T *ptr;

public:
    BaseIterator() : ptr(nullptr) {}
    BaseIterator(T *p) : ptr(p) {}

    // Разыменование
    T &operator*() { return *ptr; }
    const T &operator*() const { return *ptr; }

    // Префиксный инкремент
    BaseIterator &operator++()
    {
        ++ptr;
        return *this;
    }

    // Постфиксный инкремент
    BaseIterator operator++(int)
    {
        BaseIterator tmp = *this;
        ++ptr;
        return tmp;
    }

    // Префиксный декремент (для двунаправленности)
    BaseIterator &operator--()
    {
        --ptr;
        return *this;
    }

    // Постфиксный декремент
    BaseIterator operator--(int)
    {
        BaseIterator tmp = *this;
        --ptr;
        return tmp;
    }

    // Операторы сравнения
    bool operator!=(const BaseIterator &other) const { return ptr != other.ptr; }
    bool operator==(const BaseIterator &other) const { return ptr == other.ptr; }

    // Арифметика указателей
    BaseIterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    BaseIterator &operator-=(int n)
    {
        ptr -= n;
        return *this;
    }

    // Доступ к сырому указателю
    T *get() const { return ptr; }
};

// Класс обратного итератора

template <typename T>
class ReverseIterator : public BaseIterator<T>
{
public:
    ReverseIterator() : BaseIterator<T>() {}
    ReverseIterator(T *p) : BaseIterator<T>(p) {}

    // Для reverse-итератора ++ двигается назад
    ReverseIterator &operator++()
    {
        --this->ptr;
        return *this;
    }
    ReverseIterator operator++(int)
    {
        ReverseIterator tmp = *this;
        --this->ptr;
        return tmp;
    }

    ReverseIterator &operator--()
    {
        ++this->ptr;
        return *this;
    }
    ReverseIterator operator--(int)
    {
        ReverseIterator tmp = *this;
        ++this->ptr;
        return tmp;
    }
};

// Основной класс Vector
template <typename T>
class Vector
{
private:
    T *m_data;
    unsigned int m_size;
    unsigned int m_capacity;

    // Вспомогательный метод изменения ёмкости
    void resize_capacity(unsigned int new_cap)
    {
        if (new_cap < m_size)
            new_cap = m_size;
        if (new_cap == 0)
        {
            delete[] m_data;
            m_data = nullptr;
            m_capacity = 0;
            return;
        }
        T *new_data = new T[new_cap];
        for (unsigned int i = 0; i < m_size; ++i)
        {
            new_data[i] = m_data[i];
        }
        delete[] m_data;
        m_data = new_data;
        m_capacity = new_cap;
    }

public:
    // Итератор
    class Iterator : public BaseIterator<T>
    {
    public:
        Iterator() : BaseIterator<T>() {}
        Iterator(T *p) : BaseIterator<T>(p) {}
    };

    // Конст итератор
    class ConstIterator : public BaseIterator<const T>
    {
    public:
        ConstIterator() : BaseIterator<const T>() {}
        ConstIterator(const T *p) : BaseIterator<const T>(p) {}
        ConstIterator(T *p) : BaseIterator<const T>(p) {}
    };

    // Конструкторы / деструктор / оператор присваивания
    Vector() : m_data(nullptr), m_size(0), m_capacity(0) {}

    Vector(unsigned int n, const T &val = T()) : m_size(n), m_capacity(n)
    {
        m_data = n > 0 ? new T[n] : nullptr;
        for (unsigned int i = 0; i < n; ++i)
            m_data[i] = val;
    }

    Vector(const Vector &other) : m_size(other.m_size), m_capacity(other.m_capacity)
    {
        if (other.m_capacity == 0)
        {
            m_data = nullptr;
        }
        else
        {
            m_data = new T[m_capacity];
            for (unsigned int i = 0; i < m_size; ++i)
                m_data[i] = other.m_data[i];
        }
    }

    ~Vector() { delete[] m_data; }

    // Оператор присваивания (копирование)
    Vector &operator=(const Vector &other)
    {
        if (this != &other)
        {
            delete[] m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            if (m_capacity == 0)
            {
                m_data = nullptr;
            }
            else
            {
                m_data = new T[m_capacity];
                for (unsigned int i = 0; i < m_size; ++i)
                    m_data[i] = other.m_data[i];
            }
        }
        return *this;
    }

    // Методы доступа к элементам
    T &at(unsigned int idx)
    {
        if (idx >= m_size)
            throw "Out of range";
        return m_data[idx];
    }

    const T &at(unsigned int idx) const
    {
        if (idx >= m_size)
            throw "Out of range";
        return m_data[idx];
    }

    T &operator[](unsigned int idx) { return m_data[idx]; }
    const T &operator[](unsigned int idx) const { return m_data[idx]; }

    T &front() { return m_data[0]; }
    const T &front() const { return m_data[0]; }

    T &back() { return m_data[m_size - 1]; }
    const T &back() const { return m_data[m_size - 1]; }

    T *data() { return m_data; }
    const T *data() const { return m_data; }

    // Итераторы
    Iterator begin() { return Iterator(m_data); }
    Iterator end() { return Iterator(m_data + m_size); }

    ConstIterator begin() const { return ConstIterator(m_data); }
    ConstIterator end() const { return ConstIterator(m_data + m_size); }

    ConstIterator cbegin() const { return ConstIterator(m_data); }
    ConstIterator cend() const { return ConstIterator(m_data + m_size); }

    // Обратные итераторы
    ReverseIterator<T> rbegin()
    {
        return m_size > 0 ? ReverseIterator<T>(m_data + m_size - 1) : ReverseIterator<T>(m_data);
    }
    ReverseIterator<T> rend() { return ReverseIterator<T>(m_data - 1); }

    ConstIterator rbegin() const
    {
        return m_size > 0 ? ConstIterator(m_data + m_size - 1) : ConstIterator(m_data);
    }
    ConstIterator rend() const { return ConstIterator(m_data - 1); }

    // Методы ёмкости
    unsigned int size() const { return m_size; }
    unsigned int capacity() const { return m_capacity; }
    bool empty() const { return m_size == 0; }
    unsigned int max_size() const { return 100000000; }

    // Модификаторы
    void push_back(const T &val)
    {
        if (m_size >= m_capacity)
        {
            unsigned int new_cap = (m_capacity == 0) ? 1 : m_capacity * 2;
            resize_capacity(new_cap);
        }
        m_data[m_size++] = val;
    }

    void pop_back()
    {
        if (m_size > 0)
            --m_size;
    }

    void clear()
    {
        delete[] m_data;
        m_data = nullptr;
        m_size = 0;
        m_capacity = 0;
    }

    void reserve(unsigned int n)
    {
        if (n > m_capacity)
            resize_capacity(n);
    }

    void resize(unsigned int n, const T &val = T())
    {
        if (n > m_capacity)
            resize_capacity(n);
        if (n > m_size)
        {
            for (unsigned int i = m_size; i < n; ++i)
                m_data[i] = val;
        }
        m_size = n;
    }

    void assign(unsigned int n, const T &val)
    {
        clear();
        resize(n, val);
    }

    void insert(unsigned int pos, const T &val)
    {
        if (pos > m_size)
            return;
        if (m_size >= m_capacity)
        {
            unsigned int new_cap = (m_capacity == 0) ? 1 : m_capacity * 2;
            resize_capacity(new_cap);
        }
        // Сдвигаем элементы вправо
        for (unsigned int i = m_size; i > pos; --i)
        {
            m_data[i] = m_data[i - 1];
        }
        m_data[pos] = val;
        ++m_size;
    }

    void erase(unsigned int pos)
    {
        if (pos >= m_size)
            return;
        for (unsigned int i = pos; i < m_size - 1; ++i)
        {
            m_data[i] = m_data[i + 1];
        }
        --m_size;
    }

    void emplace_back(const T &val) { push_back(val); }
    void emplace(unsigned int pos, const T &val) { insert(pos, val); }

    void swap(Vector &other)
    {
        T *tmp_d = m_data;
        m_data = other.m_data;
        other.m_data = tmp_d;
        unsigned int tmp_s = m_size;
        m_size = other.m_size;
        other.m_size = tmp_s;
        unsigned int tmp_c = m_capacity;
        m_capacity = other.m_capacity;
        other.m_capacity = tmp_c;
    }
};

#endif // TASK4_H
