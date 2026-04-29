#ifndef TASK1_H
#define TASK1_H

#include <cstddef>
#include <cstdlib>

template<typename T>
class Task1
{
private:
    struct Node
    {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* m_front;
    Node* m_back;
    size_t m_size;

public:
    Task1();
    ~Task1();
    Task1(const Task1& other);
    Task1& operator=(const Task1& other);

    void enqueue(const T& value);
    void dequeue();
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;
    bool empty() const;
    size_t size() const;
    void clear();

    void generateRandomIntegers(int count, int minVal, int maxVal);
    void removeNegativeElements();

    template<typename Func>
    void forEach(Func func) const;

private:
    void destroy();
    void copyFrom(const Task1& other);
};

template<typename T>
Task1<T>::Task1() : m_front(nullptr), m_back(nullptr), m_size(0) {}

template<typename T>
Task1<T>::~Task1() { destroy(); }

template<typename T>
void Task1<T>::destroy()
{
    while (m_front)
    {
        Node* temp = m_front;
        m_front = m_front->next;
        delete temp;
    }
    m_back = nullptr;
    m_size = 0;
}

template<typename T>
void Task1<T>::enqueue(const T& value)
{
    Node* newNode = new Node(value);
    if (!m_front)
        m_front = m_back = newNode;
    else
    {
        m_back->next = newNode;
        newNode->prev = m_back;
        m_back = newNode;
    }
    ++m_size;
}

template<typename T>
void Task1<T>::dequeue()
{
    if (!m_front) return;
    Node* temp = m_front;
    if (m_front == m_back)
        m_front = m_back = nullptr;
    else
    {
        m_front = m_front->next;
        m_front->prev = nullptr;
    }
    delete temp;
    --m_size;
}

template<typename T>
T& Task1<T>::front() { return m_front->data; }

template<typename T>
const T& Task1<T>::front() const { return m_front->data; }

template<typename T>
T& Task1<T>::back() { return m_back->data; }

template<typename T>
const T& Task1<T>::back() const { return m_back->data; }

template<typename T>
bool Task1<T>::empty() const { return m_size == 0; }

template<typename T>
size_t Task1<T>::size() const { return m_size; }

template<typename T>
void Task1<T>::clear() { destroy(); }

template<typename T>
void Task1<T>::generateRandomIntegers(int count, int minVal, int maxVal)
{
    clear();
    for (int i = 0; i < count; ++i)
    {
        int val = minVal + rand() % (maxVal - minVal + 1);
        enqueue(static_cast<T>(val));
    }
}

template<typename T>
void Task1<T>::removeNegativeElements()
{
    Node* current = m_front;
    while (current)
    {
        Node* next = current->next;
        if (current->data < 0)
        {
            if (current == m_front && current == m_back)
                m_front = m_back = nullptr;
            else if (current == m_front)
            {
                m_front = m_front->next;
                if (m_front) m_front->prev = nullptr;
            }
            else if (current == m_back)
            {
                m_back = m_back->prev;
                if (m_back) m_back->next = nullptr;
            }
            else
            {
                current->prev->next = current->next;
                current->next->prev = current->prev;
            }
            delete current;
            --m_size;
        }
        current = next;
    }
}

template<typename T>
template<typename Func>
void Task1<T>::forEach(Func func) const
{
    Node* cur = m_front;
    while (cur)
    {
        func(cur->data);
        cur = cur->next;
    }
}

template<typename T>
void Task1<T>::copyFrom(const Task1& other)
{
    Node* cur = other.m_front;
    while (cur)
    {
        enqueue(cur->data);
        cur = cur->next;
    }
}

template<typename T>
Task1<T>::Task1(const Task1& other) : m_front(nullptr), m_back(nullptr), m_size(0)
{
    copyFrom(other);
}

template<typename T>
Task1<T>& Task1<T>::operator=(const Task1& other)
{
    if (this != &other)
    {
        destroy();
        copyFrom(other);
    }
    return *this;
}

#endif // TASK1_H
