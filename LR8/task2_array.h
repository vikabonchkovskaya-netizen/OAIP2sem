#pragma once
#include <vector>
#include <functional>
#include <stdexcept>
#include <algorithm>

template<typename T, typename Compare = std::less<T>>
class BinaryHeapArray {
private:
    std::vector<T> data;
    Compare comp;

    void heapifyUp(size_t index) {
        while (index > 0) {
            size_t parent = (index - 1) / 2;
            if (comp(data[parent], data[index])) {
                std::swap(data[index], data[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(size_t index) {
        size_t size = data.size();
        while (true) {
            size_t extremum = index;
            size_t left = 2 * index + 1;
            size_t right = 2 * index + 2;

            if (left < size && comp(data[extremum], data[left]))
                extremum = left;
            if (right < size && comp(data[extremum], data[right]))
                extremum = right;

            if (extremum == index) break;

            std::swap(data[index], data[extremum]);
            index = extremum;
        }
    }

public:
    explicit BinaryHeapArray(Compare cmp = Compare()) : comp(cmp) {}

    void push(const T& value) {
        data.push_back(value);
        heapifyUp(data.size() - 1);
    }

    void pop() {
        if (empty()) throw std::underflow_error("Куча пуста");
        data[0] = data.back();
        data.pop_back();
        if (!empty()) heapifyDown(0);
    }

    const T& top() const {
        if (empty()) throw std::underflow_error("Куча пуста");
        return data.front();
    }

    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
    void clear() { data.clear(); }

    bool contains(const T& value) const {
        return std::find(data.begin(), data.end(), value) != data.end();
    }

    std::vector<std::vector<T>> getLevels() const {
        std::vector<std::vector<T>> levels;
        if (empty()) return levels;

        size_t start = 0;
        size_t levelSize = 1;

        while (start < data.size()) {
            size_t end = std::min(start + levelSize, data.size());
            levels.emplace_back(data.begin() + start, data.begin() + end);
            start = end;
            levelSize *= 2;
        }
        return levels;
    }
     std::vector<T> toArray() const { return data; }
};
