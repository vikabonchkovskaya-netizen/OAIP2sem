#ifndef TASK3_H
#define TASK3_H

#include <cstddef>
#include <vector>
#include <stack>
#include <string>
#include <functional>

template<typename Key, typename Value>
class Task3
{
private:
    struct Bucket { Key key; Value value; Bucket(const Key& k, const Value& v) : key(k), value(v) {} };
    std::vector<std::stack<Bucket>> m_buckets;
    size_t m_size;
    size_t m_bucketCount;

    size_t hash(const Key& key) const { return std::hash<Key>{}(key) % m_bucketCount; }

public:
    explicit Task3(size_t bucketCount = 16) : m_buckets(bucketCount), m_size(0), m_bucketCount(bucketCount) {}

    void insert(const Key& key, const Value& value)
    {
        size_t idx = hash(key);
        std::stack<Bucket> temp;
        bool found = false;
        while (!m_buckets[idx].empty())
        {
            Bucket b = m_buckets[idx].top(); m_buckets[idx].pop();
            if (b.key == key) { temp.push(Bucket(key, value)); found = true; }
            else temp.push(b);
        }
        while (!temp.empty()) { m_buckets[idx].push(temp.top()); temp.pop(); }
        if (!found) { m_buckets[idx].push(Bucket(key, value)); ++m_size; }
    }

    bool remove(const Key& key)
    {
        size_t idx = hash(key);
        std::stack<Bucket> temp;
        bool found = false;
        while (!m_buckets[idx].empty())
        {
            Bucket b = m_buckets[idx].top(); m_buckets[idx].pop();
            if (b.key == key && !found) found = true;
            else temp.push(b);
        }
        while (!temp.empty()) { m_buckets[idx].push(temp.top()); temp.pop(); }
        if (found) --m_size;
        return found;
    }

    Value* find(const Key& key)
    {
        size_t idx = hash(key);
        std::stack<Bucket> temp;
        Value* res = nullptr;
        while (!m_buckets[idx].empty())
        {
            Bucket b = m_buckets[idx].top(); m_buckets[idx].pop(); temp.push(b);
            if (b.key == key && !res) res = &temp.top().value;
        }
        while (!temp.empty()) { m_buckets[idx].push(temp.top()); temp.pop(); }
        return res;
    }

    const Value* find(const Key& key) const
    {
        size_t idx = hash(key);
        std::stack<Bucket> temp = m_buckets[idx];
        while (!temp.empty())
        {
            if (temp.top().key == key) return &temp.top().value;
            temp.pop();
        }
        return nullptr;
    }

    bool empty() const { return m_size == 0; }
    size_t size() const { return m_size; }
    size_t bucketCount() const { return m_bucketCount; }

    void clear()
    {
        for (auto& s : m_buckets) while (!s.empty()) s.pop();
        m_size = 0;
    }

    size_t countElementsAboveAverage() const
    {
        if (m_size == 0) return 0;
        long long sum = 0;
        size_t cnt = 0;
        for (const auto& s : m_buckets)
        {
            std::stack<Bucket> temp = s;
            while (!temp.empty()) { sum += temp.top().key; ++cnt; temp.pop(); }
        }
        double avg = static_cast<double>(sum) / cnt;
        size_t above = 0;
        for (const auto& s : m_buckets)
        {
            std::stack<Bucket> temp = s;
            while (!temp.empty()) { if (static_cast<double>(temp.top().key) > avg) ++above; temp.pop(); }
        }
        return above;
    }

    template<typename Func>
    void forEach(Func func) const
    {
        for (size_t i = 0; i < m_bucketCount; ++i)
        {
            std::stack<Bucket> temp = m_buckets[i];
            while (!temp.empty()) { func(temp.top().key, temp.top().value); temp.pop(); }
        }
    }

    std::vector<std::string> printToMemo() const
    {
        std::vector<std::string> res;
        for (size_t i = 0; i < m_bucketCount; ++i)
        {
            std::string line = "Bucket " + std::to_string(i) + ": ";
            std::stack<Bucket> temp = m_buckets[i];
            while (!temp.empty())
            {
                line += "[" + std::to_string(temp.top().key) + "," + std::to_string(temp.top().value) + "] ";
                temp.pop();
            }
            res.push_back(line);
        }
        return res;
    }
};

#endif // TASK3_H
