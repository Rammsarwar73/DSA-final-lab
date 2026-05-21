#pragma once
#include <string>
#include <vector>

struct AVLNode {
    std::string key;
    int         value;
    int         height;
    AVLNode*    left;
    AVLNode*    right;

    AVLNode(const std::string& k, int v)
        : key(k), value(v), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
public:
    AVLTree();
    ~AVLTree();
    AVLTree(const AVLTree& other);
    AVLTree& operator=(const AVLTree& other);

    void insert(const std::string& sku, int quantity);
    void remove(const std::string& sku);
    int  search(const std::string& sku) const; // returns -1 if not found
    std::vector<std::pair<std::string, int>> inorder() const;

private:
    AVLNode* root_;

    int      height(AVLNode* n) const;
    int      balance(AVLNode* n) const;
    AVLNode* rotate_right(AVLNode* y);
    AVLNode* rotate_left(AVLNode* x);
    AVLNode* rebalance(AVLNode* n);
    AVLNode* insert(AVLNode* n, const std::string& key, int val);
    AVLNode* min_node(AVLNode* n) const;
    AVLNode* remove(AVLNode* n, const std::string& key);
    int      search(AVLNode* n, const std::string& key) const;
    void     inorder(AVLNode* n, std::vector<std::pair<std::string,int>>& out) const;
    void     destroy(AVLNode* n);
    AVLNode* deep_copy(AVLNode* n);
};
