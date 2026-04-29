#pragma once
#include <memory>
#include <functional>
#include <vector>
#include <stdexcept>

template<typename Key, typename Value = int, typename Compare = std::less<Key>>
class BinarySearchTree {
public:
    struct Node {
        std::pair<const Key, Value> data;
        std::weak_ptr<Node> parent;
        std::shared_ptr<Node> left;
        std::shared_ptr<Node> right;

        Node(const Key& k, const Value& v = Value{}) : data(k, v) {}
    };

private:
    using NodePtr = std::shared_ptr<Node>;
    NodePtr root;
    Compare comp;
    size_t count;

    NodePtr addRec(NodePtr n, const Key& k, const Value& v);
    NodePtr removeRec(NodePtr n, const Key& k);
    NodePtr findRec(NodePtr n, const Key& k) const;
    void traverseInOrderRec(NodePtr n, const std::function<void(const Key&, const Value&)>& cb) const;
    NodePtr findMin(NodePtr n) const;
    NodePtr findMax(NodePtr n) const;
    NodePtr findLCARec(NodePtr n, const Key& k1, const Key& k2) const;

public:
    BinarySearchTree(Compare c = Compare{}) : root(nullptr), comp(c), count(0) {}

    bool add(const Key& key, const Value& val = Value{});
    bool remove(const Key& key);
    bool find(const Key& key, Value& outVal) const;
    bool contains(const Key& key) const;

    // ИСПРАВЛЕНО: const & вместо &
    void traverseInOrder(const std::function<void(const Key&, const Value&)>& cb) const;
    void traversePreOrder(const std::function<void(const Key&, const Value&)>& cb) const;
    void traversePostOrder(const std::function<void(const Key&, const Value&)>& cb) const;
    std::vector<std::pair<Key, Value>> toVector() const;

    bool insertSubtree(const Key& parentKey, BinarySearchTree&& subtree, bool asLeft);
    bool removeSubtree(const Key& rootKey);
    bool insertAtPosition(const Key& target, const Key& newKey, const Value& newVal, bool after = true);
    Key findLCA(const Key& k1, const Key& k2) const;

    class iterator {
    private:
        NodePtr cur;
        static NodePtr findNext(NodePtr n);
    public:
        explicit iterator(NodePtr p = nullptr) : cur(p) {}
        std::pair<const Key, Value>& operator*() { return cur->data; }
        std::pair<const Key, Value>* operator->() { return &(cur->data); }
        iterator& operator++() { cur = findNext(cur); return *this; }
        bool operator!=(const iterator& o) const { return cur != o.cur; }
        bool operator==(const iterator& o) const { return cur == o.cur; }
    };

    iterator begin() const;
    iterator end() const { return iterator(nullptr); }

    size_t size() const { return count; }
    bool empty() const { return count == 0; }
    void clear();
    NodePtr getRoot() const { return root; }
};

#include "task1_impl.h"
