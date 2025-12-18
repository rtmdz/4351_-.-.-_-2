#include <iostream>
#include <queue>
#include <algorithm>
#include <random>
#include <set>

/* ===================== BST ===================== */
class BST {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        Node(int k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->key)
            node->left = insert(node->left, key);
        else if (key > node->key)
            node->right = insert(node->right, key);
        return node;
    }

    int height(Node* node) const {
        if (!node) return 0;
        return 1 + std::max(height(node->left), height(node->right));
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    int height() const { return height(root); }
};

/* ===================== AVL TREE ===================== */
class AVLTree {
private:
    struct Node {
        int key;
        int height;
        Node* left;
        Node* right;
        Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    int nodeHeight(Node* n) { return n ? n->height : 0; }

    int balance(Node* n) {
        return n ? nodeHeight(n->left) - nodeHeight(n->right) : 0;
    }

    void updateHeight(Node* n) {
        n->height = 1 + std::max(nodeHeight(n->left), nodeHeight(n->right));
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* t = x->right;
        x->right = y;
        y->left = t;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* t = y->left;
        y->left = x;
        x->right = t;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->key)
            node->left = insert(node->left, key);
        else if (key > node->key)
            node->right = insert(node->right, key);
        else
            return node;

        updateHeight(node);
        int b = balance(node);

        if (b > 1 && key < node->left->key)
            return rotateRight(node);
        if (b < -1 && key > node->right->key)
            return rotateLeft(node);
        if (b > 1 && key > node->left->key) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (b < -1 && key < node->right->key) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

public:
    void insert(int key) { root = insert(root, key); }
    int height() const { return root ? root->height : 0; }
};

/* ===================== RED-BLACK TREE ===================== */
class RBTree {
private:
    enum Color { RED, BLACK };

    struct Node {
        int key;
        Color color;
        Node* left, * right, * parent;
        Node(int k = 0, Color c = BLACK)
            : key(k), color(c), left(nullptr), right(nullptr), parent(nullptr) {
        }
    };

    Node* root;
    Node* NIL;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != NIL) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == NIL) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != NIL) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == NIL) root = x;
        else if (y == y->parent->right) y->parent->right = x;
        else y->parent->left = x;
        x->right = y;
        y->parent = x;
    }

    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            }
            else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    int height(Node* node) const {
        if (node == NIL) return 0;
        return 1 + std::max(height(node->left), height(node->right));
    }

public:
    RBTree() {
        NIL = new Node();
        NIL->color = BLACK;
        NIL->left = NIL->right = NIL->parent = NIL;
        root = NIL;
    }

    void insert(int key) {
        Node* z = new Node(key, RED);
        z->left = z->right = z->parent = NIL;
        Node* y = NIL;
        Node* x = root;

        while (x != NIL) {
            y = x;
            if (key < x->key) x = x->left;
            else if (key > x->key) x = x->right;
            else { delete z; return; }
        }

        z->parent = y;
        if (y == NIL) root = z;
        else if (key < y->key) y->left = z;
        else y->right = z;

        insertFixup(z);
    }

    int height() const { return height(root); }
};

/* ===================== EXPERIMENTS ===================== */
void experimentRandom() {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(1, 1000000000);
    int sizes[] = { 100, 200, 500, 1000, 2000, 5000, 10000 };

    std::cout << "Random keys\n";
    std::cout << "n BST AVL RB\n";

    for (int n : sizes) {
        long long bstH = 0, avlH = 0, rbH = 0;

        for (int t = 0; t < 5; ++t) {
            BST bst;
            AVLTree avl;
            RBTree rb;
            std::set<int> used;

            while ((int)used.size() < n) {
                int k = dist(rng);
                if (used.insert(k).second) {
                    bst.insert(k);
                    avl.insert(k);
                    rb.insert(k);
                }
            }

            bstH += bst.height();
            avlH += avl.height();
            rbH += rb.height();
        }

        std::cout << n << " "
            << bstH / 5.0 << " "
            << avlH / 5.0 << " "
            << rbH / 5.0 << "\n";
    }
}

void experimentMonotone() {
    int sizes[] = { 100, 200, 500, 1000, 2000, 5000, 10000 };
    std::cout << "\nMonotone increasing keys\n";
    std::cout << "n BST AVL RB\n";

    for (int n : sizes) {
        BST bst;
        AVLTree avl;
        RBTree rb;

        for (int i = 1; i <= n; ++i) {
            bst.insert(i);
            avl.insert(i);
            rb.insert(i);
        }

        std::cout << n << " "
            << bst.height() << " "
            << avl.height() << " "
            << rb.height() << "\n";
    }
}

int main() {
    experimentRandom();
    experimentMonotone();
    return 0;
}
