#ifndef TASK2_H
#define TASK2_H

#include <QString>
#include <cstddef>
#include <functional>
#include <vector>
#include <algorithm>

template<typename Key, typename Value>
class SearchTreeBase
{
protected:
    struct Node
    {
        Key key;
        Value value;
        Node* left;
        Node* right;
        int height;
        Node(const Key& k, const Value& v) : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
    };

    Node* m_root;
    size_t m_size;

    virtual Node* insert(Node* node, const Key& key, const Value& value);
    virtual Node* remove(Node* node, const Key& key);
    virtual Node* findMin(Node* node);
    virtual Node* findMax(Node* node);
    virtual int getHeight(Node* node);
    virtual int getBalanceFactor(Node* node);
    virtual Node* rotateRight(Node* y);
    virtual Node* rotateLeft(Node* x);
    virtual Node* balanceNode(Node* node);
    virtual void destroy(Node* node);
    virtual Node* copyTree(Node* node);
    virtual void inorderHelper(Node* node, std::function<void(const Key&, const Value&)>& func) const;
    virtual void preorderHelper(Node* node, std::function<void(const Key&, const Value&)>& func) const;
    virtual void postorderHelper(Node* node, std::function<void(const Key&, const Value&)>& func) const;
    virtual void inorderHelper(Node* node, std::vector<std::pair<Key, Value>>& result) const;
    virtual Node* buildBalancedTree(std::vector<std::pair<Key, Value>>& nodes, int start, int end);
    virtual Node* deleteMaxFromLeftBranchHelper(Node* node);

public:
    SearchTreeBase();
    virtual ~SearchTreeBase();
    SearchTreeBase(const SearchTreeBase& other);
    SearchTreeBase& operator=(const SearchTreeBase& other);

    void insert(const Key& key, const Value& value);
    bool remove(const Key& key);
    Value* find(const Key& key);
    const Value* find(const Key& key) const;
    bool empty() const;
    size_t size() const;
    void clear();
    void balance();

    template<typename Func>
    void inorder(Func func) const;
    template<typename Func>
    void preorder(Func func) const;
    template<typename Func>
    void postorder(Func func) const;

    std::vector<std::pair<Key, Value>> toVector() const;
    void deleteMaxFromLeftBranch();
};

template<typename Key, typename Value>
class Task2 : public SearchTreeBase<Key, Value>
{
public:
    using SearchTreeBase<Key, Value>::insert;
    using SearchTreeBase<Key, Value>::remove;
    using SearchTreeBase<Key, Value>::find;
    using SearchTreeBase<Key, Value>::empty;
    using SearchTreeBase<Key, Value>::size;
    using SearchTreeBase<Key, Value>::clear;
    using SearchTreeBase<Key, Value>::balance;
    using SearchTreeBase<Key, Value>::inorder;
    using SearchTreeBase<Key, Value>::preorder;
    using SearchTreeBase<Key, Value>::postorder;
    using SearchTreeBase<Key, Value>::toVector;
    using SearchTreeBase<Key, Value>::deleteMaxFromLeftBranch;
};

// ==================== РЕАЛИЗАЦИЯ ====================

template<typename Key, typename Value>
SearchTreeBase<Key, Value>::SearchTreeBase() : m_root(nullptr), m_size(0) {}

template<typename Key, typename Value>
SearchTreeBase<Key, Value>::~SearchTreeBase()
{
    destroy(m_root);
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::destroy(Node* node)
{
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::insert(Node* node, const Key& key, const Value& value)
{
    if (!node) return new Node(key, value);
    if (key < node->key)
        node->left = insert(node->left, key, value);
    else if (key > node->key)
        node->right = insert(node->right, key, value);
    else
        node->value = value;
    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    return balanceNode(node);
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::remove(Node* node, const Key& key)
{
    if (!node) return nullptr;
    if (key < node->key)
        node->left = remove(node->left, key);
    else if (key > node->key)
        node->right = remove(node->right, key);
    else
    {
        if (!node->left || !node->right)
        {
            Node* temp = node->left ? node->left : node->right;
            if (!temp)
            {
                delete node;
                return nullptr;
            }
            *node = *temp;
            delete temp;
        }
        else
        {
            Node* temp = findMin(node->right);
            node->key = temp->key;
            node->value = temp->value;
            node->right = remove(node->right, temp->key);
        }
    }
    if (!node) return nullptr;
    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    return balanceNode(node);
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::findMin(Node* node)
{
    while (node->left) node = node->left;
    return node;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::findMax(Node* node)
{
    while (node->right) node = node->right;
    return node;
}

template<typename Key, typename Value>
int SearchTreeBase<Key, Value>::getHeight(Node* node)
{
    return node ? node->height : 0;
}

template<typename Key, typename Value>
int SearchTreeBase<Key, Value>::getBalanceFactor(Node* node)
{
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::rotateRight(Node* y)
{
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
    return x;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
    return y;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::balanceNode(Node* node)
{
    int bal = getBalanceFactor(node);
    if (bal > 1 && getBalanceFactor(node->left) >= 0)
        return rotateRight(node);
    if (bal > 1 && getBalanceFactor(node->left) < 0)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bal < -1 && getBalanceFactor(node->right) <= 0)
        return rotateLeft(node);
    if (bal < -1 && getBalanceFactor(node->right) > 0)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::insert(const Key& key, const Value& value)
{
    m_root = insert(m_root, key, value);
    ++m_size;
}

template<typename Key, typename Value>
bool SearchTreeBase<Key, Value>::remove(const Key& key)
{
    if (!find(key)) return false;
    m_root = remove(m_root, key);
    --m_size;
    return true;
}

template<typename Key, typename Value>
Value* SearchTreeBase<Key, Value>::find(const Key& key)
{
    Node* cur = m_root;
    while (cur)
    {
        if (key < cur->key) cur = cur->left;
        else if (key > cur->key) cur = cur->right;
        else return &cur->value;
    }
    return nullptr;
}

template<typename Key, typename Value>
const Value* SearchTreeBase<Key, Value>::find(const Key& key) const
{
    Node* cur = m_root;
    while (cur)
    {
        if (key < cur->key) cur = cur->left;
        else if (key > cur->key) cur = cur->right;
        else return &cur->value;
    }
    return nullptr;
}

template<typename Key, typename Value>
bool SearchTreeBase<Key, Value>::empty() const { return m_size == 0; }

template<typename Key, typename Value>
size_t SearchTreeBase<Key, Value>::size() const { return m_size; }

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::clear()
{
    destroy(m_root);
    m_root = nullptr;
    m_size = 0;
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::balance()
{
    if (!m_root) return;

    // Собираем все элементы в отсортированный вектор
    std::vector<std::pair<Key, Value>> nodes;
    inorderHelper(m_root, nodes);

    // Запоминаем размер
    size_t oldSize = m_size;

    // Уничтожаем старое дерево
    destroy(m_root);
    m_root = nullptr;
    m_size = 0;

    // Строим новое сбалансированное дерево
    if (!nodes.empty())
    {
        m_root = buildBalancedTree(nodes, 0, static_cast<int>(nodes.size()) - 1);
        m_size = oldSize;
    }
}

template<typename Key, typename Value>
template<typename Func>
void SearchTreeBase<Key, Value>::inorder(Func func) const
{
    std::function<void(const Key&, const Value&)> f = func;
    inorderHelper(m_root, f);
}

template<typename Key, typename Value>
template<typename Func>
void SearchTreeBase<Key, Value>::preorder(Func func) const
{
    std::function<void(const Key&, const Value&)> f = func;
    preorderHelper(m_root, f);
}

template<typename Key, typename Value>
template<typename Func>
void SearchTreeBase<Key, Value>::postorder(Func func) const
{
    std::function<void(const Key&, const Value&)> f = func;
    postorderHelper(m_root, f);
}

template<typename Key, typename Value>
std::vector<std::pair<Key, Value>> SearchTreeBase<Key, Value>::toVector() const
{
    std::vector<std::pair<Key, Value>> res;
    inorderHelper(m_root, res);
    return res;
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::deleteMaxFromLeftBranch()
{
    if (!m_root || !m_root->left) return;
    m_root->left = deleteMaxFromLeftBranchHelper(m_root->left);
    --m_size;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::deleteMaxFromLeftBranchHelper(Node* node)
{
    if (!node->right)
    {
        Node* leftSub = node->left;
        delete node;
        return leftSub;
    }
    node->right = deleteMaxFromLeftBranchHelper(node->right);
    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    return balanceNode(node);
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::inorderHelper(Node* node, std::function<void(const Key&, const Value&)>& func) const
{
    if (!node) return;
    inorderHelper(node->left, func);
    func(node->key, node->value);
    inorderHelper(node->right, func);
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::preorderHelper(Node* node, std::function<void(const Key&, const Value&)>& func) const
{
    if (!node) return;
    func(node->key, node->value);
    preorderHelper(node->left, func);
    preorderHelper(node->right, func);
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::postorderHelper(Node* node, std::function<void(const Key&, const Value&)>& func) const
{
    if (!node) return;
    postorderHelper(node->left, func);
    postorderHelper(node->right, func);
    func(node->key, node->value);
}

template<typename Key, typename Value>
void SearchTreeBase<Key, Value>::inorderHelper(Node* node, std::vector<std::pair<Key, Value>>& result) const
{
    if (!node) return;
    inorderHelper(node->left, result);
    result.push_back({node->key, node->value});
    inorderHelper(node->right, result);
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::buildBalancedTree(
    std::vector<std::pair<Key, Value>>& nodes, int start, int end)
{
    if (start > end)
        return nullptr;

    int mid = start + (end - start) / 2;
    Node* node = new Node(nodes[mid].first, nodes[mid].second);
    node->left = buildBalancedTree(nodes, start, mid - 1);
    node->right = buildBalancedTree(nodes, mid + 1, end);
    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    return node;
}

template<typename Key, typename Value>
SearchTreeBase<Key, Value>::SearchTreeBase(const SearchTreeBase& other) : m_root(nullptr), m_size(0)
{
    m_root = copyTree(other.m_root);
    m_size = other.m_size;
}

template<typename Key, typename Value>
typename SearchTreeBase<Key, Value>::Node* SearchTreeBase<Key, Value>::copyTree(Node* node)
{
    if (!node) return nullptr;
    Node* newNode = new Node(node->key, node->value);
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);
    newNode->height = node->height;
    return newNode;
}

template<typename Key, typename Value>
SearchTreeBase<Key, Value>& SearchTreeBase<Key, Value>::operator=(const SearchTreeBase& other)
{
    if (this != &other)
    {
        destroy(m_root);
        m_root = copyTree(other.m_root);
        m_size = other.m_size;
    }
    return *this;
}

#endif // TASK2_H
