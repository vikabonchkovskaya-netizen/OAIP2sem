#ifndef TASK5_H
#define TASK5_H

#include <vector>
#include <cstddef>
#include <stdexcept>

template<typename T>
class Task5
{
private:
    static const size_t BLOCK_SIZE = 16;

    struct Block
    {
        T data[BLOCK_SIZE];
        bool occupied[BLOCK_SIZE];
        Block() { for (size_t i = 0; i < BLOCK_SIZE; ++i) occupied[i] = false; }
    };

    std::vector<Block*> m_blocks;
    size_t m_size;
    size_t m_beginBlock;
    size_t m_beginIndex;
    size_t m_endBlock;
    size_t m_endIndex;

    void resize()
    {
        size_t oldCap = m_blocks.size();
        m_blocks.resize(oldCap * 2);
        for (size_t i = oldCap; i < m_blocks.size(); ++i)
            m_blocks[i] = new Block();
    }

    void ensureBlockExists(size_t blockIndex)
    {
        while (blockIndex >= m_blocks.size())
            m_blocks.push_back(new Block());
    }

public:
    class Iterator
    {
    private:
        Task5* m_deque;
        size_t m_block;
        size_t m_index;

    public:
        Iterator(Task5* dq, size_t blk, size_t idx) : m_deque(dq), m_block(blk), m_index(idx) {}

        T& operator*() { return m_deque->m_blocks[m_block]->data[m_index]; }
        T* operator->() { return &m_deque->m_blocks[m_block]->data[m_index]; }

        Iterator& operator++()
        {
            ++m_index;
            if (m_index >= BLOCK_SIZE) { m_index = 0; ++m_block; }
            return *this;
        }

        Iterator operator++(int) { Iterator tmp = *this; ++(*this); return tmp; }

        Iterator& operator--()
        {
            if (m_index == 0) { --m_block; m_index = BLOCK_SIZE - 1; }
            else --m_index;
            return *this;
        }

        Iterator operator--(int) { Iterator tmp = *this; --(*this); return tmp; }

        bool operator==(const Iterator& other) const { return m_deque == other.m_deque && m_block == other.m_block && m_index == other.m_index; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }

        Iterator& operator+=(int n)
        {
            int total = m_block * BLOCK_SIZE + m_index + n;
            m_block = total / BLOCK_SIZE;
            m_index = total % BLOCK_SIZE;
            return *this;
        }

        Iterator& operator-=(int n) { return *this += (-n); }
        Iterator operator+(int n) const { Iterator tmp = *this; tmp += n; return tmp; }
        Iterator operator-(int n) const { Iterator tmp = *this; tmp -= n; return tmp; }
        int operator-(const Iterator& other) const { return (m_block * BLOCK_SIZE + m_index) - (other.m_block * BLOCK_SIZE + other.m_index); }
    };

    Task5() : m_size(0), m_beginBlock(0), m_beginIndex(0), m_endBlock(0), m_endIndex(0)
    {
        m_blocks.push_back(new Block());
    }

    ~Task5()
    {
        for (auto blk : m_blocks) delete blk;
    }

    Task5(const Task5& other) : m_size(other.m_size), m_beginBlock(other.m_beginBlock),
        m_beginIndex(other.m_beginIndex), m_endBlock(other.m_endBlock),
        m_endIndex(other.m_endIndex)
    {
        for (auto blk : other.m_blocks)
        {
            Block* newBlk = new Block();
            *newBlk = *blk;
            m_blocks.push_back(newBlk);
        }
    }

    Task5& operator=(const Task5& other)
    {
        if (this != &other)
        {
            for (auto blk : m_blocks) delete blk;
            m_blocks.clear();
            m_size = other.m_size;
            m_beginBlock = other.m_beginBlock;
            m_beginIndex = other.m_beginIndex;
            m_endBlock = other.m_endBlock;
            m_endIndex = other.m_endIndex;
            for (auto blk : other.m_blocks)
            {
                Block* newBlk = new Block();
                *newBlk = *blk;
                m_blocks.push_back(newBlk);
            }
        }
        return *this;
    }

    void push_back(const T& value)
    {
        if (m_size > 0 && m_endBlock >= m_blocks.size() - 1 && m_endIndex >= BLOCK_SIZE - 1)
            resize();
        ensureBlockExists(m_endBlock);
        m_blocks[m_endBlock]->data[m_endIndex] = value;
        m_blocks[m_endBlock]->occupied[m_endIndex] = true;
        ++m_endIndex;
        if (m_endIndex >= BLOCK_SIZE) { m_endIndex = 0; ++m_endBlock; }
        ++m_size;
    }

    void push_front(const T& value)
    {
        if (m_beginBlock == 0 && m_beginIndex == 0)
        {
            m_blocks.insert(m_blocks.begin(), new Block());
            m_beginBlock = 1;
            m_endBlock++;
        }
        if (m_beginIndex == 0) { --m_beginBlock; m_beginIndex = BLOCK_SIZE - 1; }
        else --m_beginIndex;
        m_blocks[m_beginBlock]->data[m_beginIndex] = value;
        m_blocks[m_beginBlock]->occupied[m_beginIndex] = true;
        ++m_size;
    }

    void pop_back()
    {
        if (empty()) throw std::runtime_error("Deque is empty");
        if (m_endIndex == 0) { --m_endBlock; m_endIndex = BLOCK_SIZE - 1; }
        else --m_endIndex;
        m_blocks[m_endBlock]->occupied[m_endIndex] = false;
        --m_size;
    }

    void pop_front()
    {
        if (empty()) throw std::runtime_error("Deque is empty");
        m_blocks[m_beginBlock]->occupied[m_beginIndex] = false;
        ++m_beginIndex;
        if (m_beginIndex >= BLOCK_SIZE) { m_beginIndex = 0; ++m_beginBlock; }
        --m_size;
    }

    T& back()
    {
        if (empty()) throw std::runtime_error("Deque is empty");
        size_t idx = m_endIndex, blk = m_endBlock;
        if (idx == 0) { --blk; idx = BLOCK_SIZE - 1; }
        else --idx;
        return m_blocks[blk]->data[idx];
    }

    const T& back() const
    {
        if (empty()) throw std::runtime_error("Deque is empty");
        size_t idx = m_endIndex, blk = m_endBlock;
        if (idx == 0) { --blk; idx = BLOCK_SIZE - 1; }
        else --idx;
        return m_blocks[blk]->data[idx];
    }

    T& front()
    {
        if (empty()) throw std::runtime_error("Deque is empty");
        return m_blocks[m_beginBlock]->data[m_beginIndex];
    }

    const T& front() const
    {
        if (empty()) throw std::runtime_error("Deque is empty");
        return m_blocks[m_beginBlock]->data[m_beginIndex];
    }

    T& at(size_t index)
    {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        size_t absIdx = m_beginBlock * BLOCK_SIZE + m_beginIndex + index;
        size_t blk = absIdx / BLOCK_SIZE;
        size_t idx = absIdx % BLOCK_SIZE;
        return m_blocks[blk]->data[idx];
    }

    const T& at(size_t index) const
    {
        if (index >= m_size) throw std::out_of_range("Index out of range");
        size_t absIdx = m_beginBlock * BLOCK_SIZE + m_beginIndex + index;
        size_t blk = absIdx / BLOCK_SIZE;
        size_t idx = absIdx % BLOCK_SIZE;
        return m_blocks[blk]->data[idx];
    }

    T& operator[](size_t index) { return at(index); }
    const T& operator[](size_t index) const { return at(index); }

    bool empty() const { return m_size == 0; }
    size_t size() const { return m_size; }

    void clear()
    {
        for (size_t blk = m_beginBlock; blk <= m_endBlock; ++blk)
            if (blk < m_blocks.size())
                for (size_t i = 0; i < BLOCK_SIZE; ++i)
                    m_blocks[blk]->occupied[i] = false;
        m_size = 0;
        m_beginBlock = 0;
        m_beginIndex = 0;
        m_endBlock = 0;
        m_endIndex = 0;
    }

    Iterator begin() { return Iterator(this, m_beginBlock, m_beginIndex); }
    Iterator end() { return Iterator(this, m_endBlock, m_endIndex); }
};

#endif // TASK5_H
