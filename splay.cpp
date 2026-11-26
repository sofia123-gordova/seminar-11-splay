#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;

    static long long rotations;
    static long long splaySteps;

    Node(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
    }
};

long long Node::rotations = 0;
long long Node::splaySteps = 0;

Node* rotateRight(Node* root) {
    Node* x = root->left;
    root->left = x->right;
    x->right = root;
    Node::rotations++;
    return x;
}

Node* rotateLeft(Node* root) {
    Node* x = root->right;
    root->right = x->left;
    x->left = root;
    Node::rotations++;
    return x;
}

Node* splay(Node* root, int key) {
    if (root == nullptr || root->key == key)
        return root;

    if (key < root->key) {
        if (root->left == nullptr)
            return root;

        Node::splaySteps++;

        if (key < root->left->key) {
            root->left->left = splay(root->left->left, key);
            root = rotateRight(root);
        }
        else if (key > root->left->key) {
            root->left->right = splay(root->left->right, key);

            if (root->left->right != nullptr)
                root->left = rotateLeft(root->left);
        }

        if (root->left != nullptr)
            return rotateRight(root);

        return root;
    }
    else {
        if (root->right == nullptr)
            return root;

        Node::splaySteps++;

        if (key > root->right->key) {
            root->right->right = splay(root->right->right, key);
            root = rotateLeft(root);
        }
        else if (key < root->right->key) {
            root->right->left = splay(root->right->left, key);

            if (root->right->left != nullptr)
                root->right = rotateRight(root->right);
        }

        if (root->right != nullptr)
            return rotateLeft(root);

        return root;
    }
}

Node* insert(Node* root, int key) {
    if (root == nullptr)
        return new Node(key);

    root = splay(root, key);

    if (root->key == key)
        return root;

    Node* node = new Node(key);

    if (key < root->key) {
        node->right = root;
        node->left = root->left;
        root->left = nullptr;
    }
    else {
        node->left = root;
        node->right = root->right;
        root->right = nullptr;
    }

    return node;
}

Node* find(Node* root, int key) {
    return splay(root, key);
}

Node* remove(Node* root, int key) {
    if (root == nullptr)
        return nullptr;

    root = splay(root, key);

    if (root->key != key)
        return root;

    Node* temp = root;

    if (root->left == nullptr) {
        root = root->right;
    }
    else {
        Node* right = root->right;
        root = splay(root->left, key);
        root->right = right;
    }

    delete temp;
    return root;
}

int depth(Node* root) {
    if (root == nullptr)
        return 0;

    return 1 + max(depth(root->left), depth(root->right));
}

void printStats(Node* root) {
    cout << "Depth: " << depth(root) << endl;
    cout << "Rotations: " << Node::rotations << endl;
    cout << "Splay steps: " << Node::splaySteps << endl;
}

void clearTree(Node* root) {
    if (root == nullptr)
        return;

    clearTree(root->left);
    clearTree(root->right);
    delete root;
}