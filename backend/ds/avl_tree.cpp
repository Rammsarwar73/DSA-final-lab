#include "avl_tree.hpp"
#include <algorithm>

using namespace std;

AVLTree::AVLTree() : root_(nullptr) {}
AVLTree::~AVLTree() { destroy(root_); }
AVLTree::AVLTree(const AVLTree& o) : root_(deep_copy(o.root_)) {}
AVLTree& AVLTree::operator=(const AVLTree& o) {
    if (this != &o) { destroy(root_); root_ = deep_copy(o.root_); }
    return *this;
}

int AVLTree::height(AVLNode* n) const { return n ? n->height : 0; }
int AVLTree::balance(AVLNode* n) const { return n ? height(n->left) - height(n->right) : 0; }

AVLNode* AVLTree::rotate_right(AVLNode* y) {
    AVLNode* x = y->left;
    y->left = x->right; x->right = y;
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));
    return x;
}

AVLNode* AVLTree::rotate_left(AVLNode* x) {
    AVLNode* y = x->right;
    x->right = y->left; y->left = x;
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));
    return y;
}

AVLNode* AVLTree::rebalance(AVLNode* n) {
    n->height = 1 + max(height(n->left), height(n->right));
    int bf = balance(n);
    if (bf >  1 && balance(n->left)  >= 0) return rotate_right(n);
    if (bf >  1 && balance(n->left)  <  0) { n->left  = rotate_left(n->left);  return rotate_right(n); }
    if (bf < -1 && balance(n->right) <= 0) return rotate_left(n);
    if (bf < -1 && balance(n->right) >  0) { n->right = rotate_right(n->right); return rotate_left(n); }
    return n;
}

AVLNode* AVLTree::insert(AVLNode* n, const string& key, int val) {
    if (!n) return new AVLNode(key, val);
    if      (key < n->key) n->left  = insert(n->left,  key, val);
    else if (key > n->key) n->right = insert(n->right, key, val);
    else                   { n->value = val; return n; } // update existing
    return rebalance(n);
}

AVLNode* AVLTree::min_node(AVLNode* n) const {
    while (n->left) n = n->left;
    return n;
}

AVLNode* AVLTree::remove(AVLNode* n, const string& key) {
    if (!n) return nullptr;
    if      (key < n->key) n->left  = remove(n->left,  key);
    else if (key > n->key) n->right = remove(n->right, key);
    else {
        if (!n->left || !n->right) {
            AVLNode* child = n->left ? n->left : n->right;
            delete n; return child;
        }
        AVLNode* s = min_node(n->right);
        n->key = s->key; n->value = s->value;
        n->right = remove(n->right, s->key);
    }
    return rebalance(n);
}

int AVLTree::search(AVLNode* n, const string& key) const {
    if (!n) return -1;
    if (key == n->key) return n->value;
    return key < n->key ? search(n->left, key) : search(n->right, key);
}

void AVLTree::inorder(AVLNode* n, vector<pair<string,int>>& out) const {
    if (!n) return;
    inorder(n->left, out);
    out.push_back({n->key, n->value});
    inorder(n->right, out);
}

void AVLTree::destroy(AVLNode* n) {
    if (!n) return;
    destroy(n->left); destroy(n->right); delete n;
}

AVLNode* AVLTree::deep_copy(AVLNode* n) {
    if (!n) return nullptr;
    auto* c    = new AVLNode(n->key, n->value);
    c->height  = n->height;
    c->left    = deep_copy(n->left);
    c->right   = deep_copy(n->right);
    return c;
}

// Public interface
void AVLTree::insert(const string& sku, int qty) { root_ = insert(root_, sku, qty); }
void AVLTree::remove(const string& sku)           { root_ = remove(root_, sku); }
int  AVLTree::search(const string& sku) const     { return search(root_, sku); }

vector<pair<string,int>> AVLTree::inorder() const {
    vector<pair<string,int>> result;
    inorder(root_, result);
    return result;
}
