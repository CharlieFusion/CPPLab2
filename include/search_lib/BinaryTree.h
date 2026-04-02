#ifndef LAB2_2_BINARYTREE_H
#define LAB2_2_BINARYTREE_H

#include "IDictionary.h"
#include <functional>
#include <algorithm>

template<typename TKey, typename TElement>
class BinaryTree : public IDictionary<TKey, TElement> {
private:
    struct Node {
        TKey key;
        TElement value;
        Node* left;
        Node* right;
        int height;

        Node(const TKey& k, const TElement& v)
                : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;
    int count;
    std::function<int(const TKey&, const TKey&)> compare;

    int GetHeight(Node* node) const {
        return node ? node->height : 0;
    }

    int GetBalance(Node* node) const {
        return node ? GetHeight(node->left) - GetHeight(node->right) : 0;
    }

    void UpdateHeight(Node* node) {
        if (node) {
            node->height = 1 + std::max(GetHeight(node->left), GetHeight(node->right));
        }
    }

    Node* RotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        UpdateHeight(y);
        UpdateHeight(x);

        return x;
    }

    Node* RotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        UpdateHeight(x);
        UpdateHeight(y);

        return y;
    }

    Node* Balance(Node* node) {
        if (!node) return node;

        UpdateHeight(node);
        int balance = GetBalance(node);

        // Левый перекос
        if (balance > 1) {
            if (GetBalance(node->left) < 0) {
                node->left = RotateLeft(node->left);
            }
            return RotateRight(node);
        }

        // Правый перекос
        if (balance < -1) {
            if (GetBalance(node->right) > 0) {
                node->right = RotateRight(node->right);
            }
            return RotateLeft(node);
        }

        return node;
    }

    Node* Insert(Node* node, const TKey& key, const TElement& value) {
        if (!node) {
            count++;
            return new Node(key, value);
        }

        int cmp = compare(key, node->key);
        if (cmp < 0) {
            node->left = Insert(node->left, key, value);
        } else if (cmp > 0) {
            node->right = Insert(node->right, key, value);
        } else {
            node->value = value;
            return node;
        }

        return Balance(node);
    }

    Node* FindMin(Node* node) const {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    Node* Remove(Node* node, const TKey& key) {
        if (!node) return nullptr;

        int cmp = compare(key, node->key);
        if (cmp < 0) {
            node->left = Remove(node->left, key);
        } else if (cmp > 0) {
            node->right = Remove(node->right, key);
        } else {
            Node* left = node->left;
            Node* right = node->right;
            delete node;
            count--;

            if (!right) return left;
            if (!left) return right;

            Node* minNode = FindMin(right);
            minNode->right = RemoveMin(right);
            minNode->left = left;

            return Balance(minNode);
        }

        return Balance(node);
    }

    Node* RemoveMin(Node* node) {
        if (!node->left) {
            Node* right = node->right;
            delete node;
            return right;
        }
        node->left = RemoveMin(node->left);
        return Balance(node);
    }

    Node* Find(Node* node, const TKey& key) const {
        if (!node) return nullptr;

        int cmp = compare(key, node->key);
        if (cmp < 0) return Find(node->left, key);
        if (cmp > 0) return Find(node->right, key);
        return node;
    }

    void Destroy(Node* node) {
        if (node) {
            Destroy(node->left);
            Destroy(node->right);
            delete node;
        }
    }

public:
    BinaryTree() : root(nullptr), count(0) {
        compare = [](const TKey& a, const TKey& b) {
            if (a < b) return -1;
            if (a > b) return 1;
            return 0;
        };
    }

    explicit BinaryTree(std::function<int(const TKey&, const TKey&)> cmp)
            : root(nullptr), count(0), compare(cmp) {}

    ~BinaryTree() {
        Destroy(root);
    }

    int GetCount() const override {
        return count;
    }

    int GetCapacity() const override {
        return -1;
    }

    TElement Get(const TKey& key) const override {
        Node* node = Find(root, key);
        if (!node) {
            throw std::out_of_range("Key not found");
        }
        return node->value;
    }

    bool ContainsKey(const TKey& key) const override {
        return Find(root, key) != nullptr;
    }

    void Add(const TKey& key, const TElement& element) override {
        root = Insert(root, key, element);
    }

    void Remove(const TKey& key) override {
        if (!ContainsKey(key)) {
            throw std::out_of_range("Key not found");
        }
        root = Remove(root, key);
    }

    // Дополнительные методы для отладки
    int GetHeight() const {
        return GetHeight(root);
    }

    bool IsBalanced() const {
        return std::abs(GetBalance(root)) <= 1;
    }
};

#endif //LAB2_2_BINARYTREE_H
