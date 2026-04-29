#pragma once
#include "task1.h"
#include <forward_list>
#include <vector>
#include <functional>
#include <utility>

template<typename Key, typename Value, typename Compare = std::less<Key>>
class Map : public BinarySearchTree<Key, Value, Compare> {
    using Base = BinarySearchTree<Key, Value, Compare>;
public:
    using Base::Base;
    using iterator = typename Base::iterator;

    std::pair<iterator, bool> insert(const std::pair<const Key, Value>& p) {
        if (Base::contains(p.first))
            return {Base::begin(), false};
        Base::add(p.first, p.second);
        auto it = Base::begin();
        while (it != Base::end() && it->first != p.first) ++it;
        return {it, true};
    }

    Value& operator[](const Key& key) {
        auto n = Base::findRec(Base::getRoot(), key);
        if (n) return n->data.second;
        Base::add(key, Value{});
        auto node = Base::findRec(Base::getRoot(), key);
        return node->data.second;
    }

    Value operator[](const Key& key) const {
        auto n = Base::findRec(Base::getRoot(), key);
        return n ? n->data.second : Value{};
    }

    size_t erase(const Key& key) { return Base::remove(key) ? 1 : 0; }
    bool contains(const Key& key) const { return Base::contains(key); }
    void clear() { Base::clear(); }
    size_t size() const { return Base::size(); }
    bool empty() const { return Base::empty(); }
};

template<typename Key, typename Compare = std::less<Key>>
class Set : public Map<Key, char, Compare> {
    using Base = Map<Key, char, Compare>;
public:
    using Base::Base;

    std::pair<typename Base::iterator, bool> insert(const Key& key) {
        return Base::insert({key, char{}});
    }

    size_t erase(const Key& key) { return Base::erase(key); }
    bool contains(const Key& key) const { return Base::contains(key); }
    void clear() { Base::clear(); }
    size_t size() const { return Base::size(); }
};

template<typename Key, typename Value,
         typename Hash = std::hash<Key>,
         typename KeyEq = std::equal_to<Key>>
class UnorderedMap {
private:
    using Bucket = std::forward_list<std::pair<const Key, Value>>;
    std::vector<Bucket> buckets;
    size_t elemCount = 0;
    float maxLoad = 1.0f;
    Hash hasher;
    KeyEq keyEq;

    size_t bucketIndex(const Key& k) const {
        return buckets.empty() ? 0 : hasher(k) % buckets.size();
    }

    void rehashIfNeeded() {
        if (buckets.empty() || (float)elemCount / buckets.size() > maxLoad)
            rehash(buckets.empty() ? 16 : buckets.size() * 2);
    }

public:
    UnorderedMap(size_t bucketCnt = 16, Hash h = Hash{}, KeyEq eq = KeyEq{}, float ml = 1.0f)
        : buckets(bucketCnt), hasher(h), keyEq(eq), maxLoad(ml) {}

    bool contains(const Key& key) const {
        size_t idx = bucketIndex(key);
        for (const auto& p : buckets[idx])
            if (keyEq(p.first, key)) return true;
        return false;
    }

    Value& operator[](const Key& key) {
        size_t idx = bucketIndex(key);
        for (auto& p : buckets[idx])
            if (keyEq(p.first, key)) return p.second;

        rehashIfNeeded();
        idx = bucketIndex(key);
        buckets[idx].emplace_front(key, Value{});
        ++elemCount;
        return buckets[idx].front().second;
    }

    Value operator[](const Key& key) const {
        size_t idx = bucketIndex(key);
        for (const auto& p : buckets[idx])
            if (keyEq(p.first, key)) return p.second;
        return Value{};
    }

    std::pair<typename Bucket::iterator, bool> insert(const std::pair<const Key, Value>& p) {
        size_t idx = bucketIndex(p.first);
        for (auto& item : buckets[idx])
            if (keyEq(item.first, p.first))
                return {buckets[idx].before_begin(), false};

        rehashIfNeeded();
        idx = bucketIndex(p.first);
        buckets[idx].push_front(p);
        ++elemCount;
        return {buckets[idx].begin(), true};
    }

    size_t erase(const Key& key) {
        size_t idx = bucketIndex(key);
        auto& bucket = buckets[idx];
        auto prev = bucket.before_begin();
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (keyEq(it->first, key)) {
                bucket.erase_after(prev);
                --elemCount;
                return 1;
            }
            prev = it;
        }
        return 0;
    }

    void clear() {
        for (auto& b : buckets) b.clear();
        elemCount = 0;
    }

    void rehash(size_t newCount) {
        if (newCount <= buckets.size()) return;
        std::vector<Bucket> newBuckets(newCount);
        for (auto& bucket : buckets)
            for (auto& p : bucket) {
                size_t newIdx = hasher(p.first) % newCount;
                newBuckets[newIdx].emplace_front(p.first, p.second);
            }
        buckets = std::move(newBuckets);
    }

    size_t size() const { return elemCount; }
    bool empty() const { return elemCount == 0; }
    size_t bucket_count() const { return buckets.size(); }
    float load_factor() const {
        return buckets.empty() ? 0 : (float)elemCount / buckets.size();
    }
    void max_load_factor(float ml) { maxLoad = ml; }
    Hash hash_function() const { return hasher; }
    KeyEq key_eq() const { return keyEq; }
};
