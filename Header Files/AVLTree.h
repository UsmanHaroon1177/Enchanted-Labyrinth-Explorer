#ifndef AVL_TREE_H
#define AVL_TREE_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

template<typename T>
class AVLNode {
public:
    T value;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(T val) : value(val), left(nullptr), right(nullptr), height(1) {}
};

template<typename T>
class AVLTree {
private:
    AVLNode<T>* root;

    // Helper methods for AVL tree operations
    AVLNode<T>* rotateRight(AVLNode<T>* y) {
        AVLNode<T>* x = y->left;
        AVLNode<T>* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        y->height = std::max(height(y->left), height(y->right)) + 1;
        x->height = std::max(height(x->left), height(x->right)) + 1;

        return x;
    }

    AVLNode<T>* rotateLeft(AVLNode<T>* x) {
        AVLNode<T>* y = x->right;
        AVLNode<T>* T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update heights
        x->height = std::max(height(x->left), height(x->right)) + 1;
        y->height = std::max(height(y->left), height(y->right)) + 1;

        return y;
    }

    int height(AVLNode<T>* N) {
        if (N == nullptr)
            return 0;
        return N->height;
    }

    int getBalance(AVLNode<T>* N) {
        if (N == nullptr)
            return 0;
        return height(N->left) - height(N->right);
    }

    // Recursive insert helper
    AVLNode<T>* insert(AVLNode<T>* node, T key, bool allowDuplicates = true) {
        if (node == nullptr) return new AVLNode<T>(key);
        if (key < node->value) {
            node->left = insert(node->left, key, allowDuplicates);
        }
        else if (key > node->value) {
            node->right = insert(node->right, key, allowDuplicates);
        }
        else if (allowDuplicates) {
            // Handle duplicates: for simplicity, insert to the right
            node->right = insert(node->right, key, allowDuplicates);
        }
        else {
            return node; // If duplicates not allowed and keys are equal, do nothing
        }
        return balanceNode(node);
    }

    // Recursive deletion helper
    AVLNode<T>* deleteNode(AVLNode<T>* root, T key) {
        if (root == nullptr)
            return root;

        // Perform standard BST delete
        if (key < root->value)
            root->left = deleteNode(root->left, key);
        else if (key > root->value)
            root->right = deleteNode(root->right, key);
        else {
            // node with only one child or no child
            if ((root->left == nullptr) || (root->right == nullptr)) {
                AVLNode<T>* temp = root->left ? root->left : root->right;

                // No child case
                if (temp == nullptr) {
                    temp = root;
                    root = nullptr;
                }
                else // One child case
                    *root = *temp; // Copy the contents of the non-empty child
                delete temp;
            }
            else {
                // node with two children: Get the inorder successor (smallest in the right subtree)
                AVLNode<T>* temp = minValueNode(root->right);

                // Copy the inorder successor's data to this node
                root->value = temp->value;

                // Delete the inorder successor
                root->right = deleteNode(root->right, temp->value);
            }
        }

        // If the tree had only one node then return
        if (root == nullptr)
            return root;

        return balanceNode(root, key);
    }

    AVLNode<T>* balanceNode(AVLNode<T>* node) {
        if (node == nullptr)
            return node;

        node->height = 1 + std::max(height(node->left), height(node->right));
        int balance = getBalance(node);

        // Right Rotate
        if (balance > 1 && getBalance(node->left) >= 0)
            return rotateRight(node);

        // Left Right Rotate
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Left Rotate
        if (balance < -1 && getBalance(node->right) <= 0)
            return rotateLeft(node);

        // Right Left Rotate
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // Utility function to get the height of the tree
    AVLNode<T>* minValueNode(AVLNode<T>* node) {
        AVLNode<T>* current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    // Recursive search helper
    AVLNode<T>* search(AVLNode<T>* root, T key) const {
        if (root == nullptr || root->value == key)
            return root;

        if (root->value < key)
            return search(root->right, key);

        return search(root->left, key);
    }

public:
    AVLTree() : root(nullptr) {}

    AVLNode<T>* getRoot() {
        return root;
    }

    void insert(T key) {
        root = insert(root, key);
    }

    void remove(T key) {
        root = deleteNode(root, key);
    }

    bool contains(T key) const {
        return search(root, key) != nullptr;
    }
};

#endif // AVL_TREE_H
