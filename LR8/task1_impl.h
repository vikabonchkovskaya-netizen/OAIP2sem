#pragma once

// === ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ ===

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::addRec(NodePtr n, const K& k, const V& v) {
    if (!n) {
        ++count;
        return std::make_shared<Node>(k, v);
    }
    if (comp(k, n->data.first)) {
        n->left = addRec(n->left, k, v);
        n->left->parent = n;
    } else if (comp(n->data.first, k)) {
        n->right = addRec(n->right, k, v);
        n->right->parent = n;
    }
    return n;
}

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::add(const K& key, const V& val) {
    if (contains(key)) return false;
    root = addRec(root, key, val);
    return true;
}

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::findMin(NodePtr n) const {
    while (n && n->left) n = n->left;
    return n;
}

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::findMax(NodePtr n) const {
    while (n && n->right) n = n->right;
    return n;
}

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::removeRec(NodePtr n, const K& k) {
    if (!n) return nullptr;

    if (comp(k, n->data.first)) {
        n->left = removeRec(n->left, k);
        if (n->left) n->left->parent = n;
    } else if (comp(n->data.first, k)) {
        n->right = removeRec(n->right, k);
        if (n->right) n->right->parent = n;
    } else {
        --count;
        if (!n->left && !n->right) {
            return nullptr;
        } else if (!n->left) {
            auto result = n->right;
            if (result) result->parent = n->parent;
            return result;
        } else if (!n->right) {
            auto result = n->left;
            if (result) result->parent = n->parent;
            return result;
        } else {
            // Два потомка: копируем ТОЛЬКО значение, ключ остаётся const
            auto successor = findMin(n->right);
            n->data.second = successor->data.second;
            n->right = removeRec(n->right, successor->data.first);
            if (n->right) n->right->parent = n;
        }
    }
    return n;
}

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::remove(const K& key) {
    if (!contains(key)) return false;
    root = removeRec(root, key);
    return true;
}

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::findRec(NodePtr n, const K& k) const {
    if (!n) return nullptr;
    if (k == n->data.first) return n;
    if (comp(k, n->data.first))
        return findRec(n->left, k);
    return findRec(n->right, k);
}

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::contains(const K& key) const {
    return findRec(root, key) != nullptr;
}

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::find(const K& k, V& out) const {
    auto n = findRec(root, k);
    if (n) {
        out = n->data.second;
        return true;
    }
    return false;
}

// === ОБХОДЫ (ИСПРАВЛЕНО: const & в параметрах) ===

template<typename K, typename V, typename C>
void BinarySearchTree<K,V,C>::traverseInOrderRec(NodePtr n, const std::function<void(const K&, const V&)>& cb) const {
    if (!n) return;
    traverseInOrderRec(n->left, cb);
    cb(n->data.first, n->data.second);
    traverseInOrderRec(n->right, cb);
}

template<typename K, typename V, typename C>
void BinarySearchTree<K,V,C>::traverseInOrder(const std::function<void(const K&, const V&)>& cb) const {
    traverseInOrderRec(root, cb);
}

template<typename K, typename V, typename C>
void BinarySearchTree<K,V,C>::traversePreOrder(const std::function<void(const K&, const V&)>& cb) const {
    std::function<void(NodePtr)> helper = [&](NodePtr n) {
        if (!n) return;
        cb(n->data.first, n->data.second);
        helper(n->left);
        helper(n->right);
    };
    helper(root);
}

template<typename K, typename V, typename C>
void BinarySearchTree<K,V,C>::traversePostOrder(const std::function<void(const K&, const V&)>& cb) const {
    std::function<void(NodePtr)> helper = [&](NodePtr n) {
        if (!n) return;
        helper(n->left);
        helper(n->right);
        cb(n->data.first, n->data.second);
    };
    helper(root);
}

template<typename K, typename V, typename C>
std::vector<std::pair<K,V>> BinarySearchTree<K,V,C>::toVector() const {
    std::vector<std::pair<K,V>> result;
    traverseInOrder([&result](const K& k, const V& v) {
        result.emplace_back(k, v);
    });
    return result;
}

// === LCA И ИТЕРАТОРЫ ===

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::findLCARec(NodePtr n, const K& k1, const K& k2) const {
    if (!n) return nullptr;

    if (comp(k1, n->data.first) && comp(k2, n->data.first))
        return findLCARec(n->left, k1, k2);
    if (comp(n->data.first, k1) && comp(n->data.first, k2))
        return findLCARec(n->right, k1, k2);

    return n;
}

template<typename K, typename V, typename C>
K BinarySearchTree<K,V,C>::findLCA(const K& k1, const K& k2) const {
    if (!contains(k1) || !contains(k2))
        throw std::invalid_argument("Один или оба ключа не найдены");

    auto lca = findLCARec(root, k1, k2);
    if (!lca) throw std::runtime_error("LCA не найден");
    return lca->data.first;
}

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::NodePtr
BinarySearchTree<K,V,C>::iterator::findNext(NodePtr n) {
    if (!n) return nullptr;

    if (n->right) {
        n = n->right;
        while (n->left) n = n->left;
        return n;
    }

    while (auto parent = n->parent.lock()) {
        if (parent->left && parent->left.get() == n.get())
            return parent;
        n = parent;
    }
    return nullptr;
}

template<typename K, typename V, typename C>
typename BinarySearchTree<K,V,C>::iterator
BinarySearchTree<K,V,C>::begin() const {
    return iterator(findMin(root));
}

template<typename K, typename V, typename C>
void BinarySearchTree<K,V,C>::clear() {
    root = nullptr;
    count = 0;
}

// === ДОПОЛНИТЕЛЬНЫЕ ОПЕРАЦИИ ===

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::insertSubtree(const K& parentKey, BinarySearchTree&& subtree, bool asLeft) {
    auto parent = findRec(root, parentKey);
    if (!parent || subtree.root == nullptr) return false;

    if (asLeft) {
        parent->left = subtree.root;
        subtree.root->parent = parent;
    } else {
        parent->right = subtree.root;
        subtree.root->parent = parent;
    }

    count += subtree.count;
    return true;
}

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::removeSubtree(const K& rootKey) {
    return remove(rootKey);
}

template<typename K, typename V, typename C>
bool BinarySearchTree<K,V,C>::insertAtPosition(const K& target, const K& newKey, const V& newVal, bool after) {
    return add(newKey, newVal);
}
