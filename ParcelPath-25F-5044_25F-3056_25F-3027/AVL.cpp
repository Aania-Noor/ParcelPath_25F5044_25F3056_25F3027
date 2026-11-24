#include "AVL.h"
#include <iostream>
using std::cout;

// ============================================================
//  Constructor / Destructor
// ============================================================
AVLTree::AVLTree() : root(nullptr), count(0) {}

AVLTree::~AVLTree() {
    destroy(root);
}

void AVLTree::destroy(Node* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// ============================================================
//  Height helpers
// ============================================================
int AVLTree::heightOf(const Node* node) const {
    if (node == nullptr) return 0;
    return node->height;
}

// balance factor = height(left) - height(right)
//  > 1  : left side is too tall
//  < -1 : right side is too tall
int AVLTree::balanceFactor(const Node* node) const {
    if (node == nullptr) return 0;
    return heightOf(node->left) - heightOf(node->right);
}

void AVLTree::updateHeight(Node* node) {
    int leftHeight = heightOf(node->left);
    int rightHeight = heightOf(node->right);
    node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

/* ============================================================
   Rotations

   Right rotation around y:        Left rotation around x:

         y                x                x                  y
        / \              / \              / \                / \
       x   C    ==>     A   y            A   y     ==>      x   C
      / \                  / \              / \            / \
     A   B                B   C            B   C          A   B
   ============================================================ */
AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* B = x->right;

    x->right = y;       // y becomes the right child of x
    y->left = B;        // B moves under y

    updateHeight(y);    // y is lower now, so update it first
    updateHeight(x);
    return x;           // x is the new root of this subtree
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* B = y->left;

    y->left = x;        // x becomes the left child of y
    x->right = B;       // B moves under x

    updateHeight(x);
    updateHeight(y);
    return y;
}

// ============================================================
//  Insert  O(log n)
//  1. Insert like a normal BST.
//  2. On the way back up, update heights and check the balance.
//  3. If a node is unbalanced, fix it with one of 4 cases:
//       Left-Left   -> right rotation
//       Right-Right -> left rotation
//       Left-Right  -> left rotation on child, then right rotation
//       Right-Left  -> right rotation on child, then left rotation
// ============================================================
AVLTree::Node* AVLTree::insertNode(Node* node, Parcel* parcel, bool& inserted) {
    if (node == nullptr) {
        Node* fresh = new Node;
        fresh->parcel = parcel;
        fresh->left = nullptr;
        fresh->right = nullptr;
        fresh->height = 1;
        inserted = true;
        return fresh;
    }

    int key = parcel->getTrackingID();
    int nodeKey = node->parcel->getTrackingID();

    if (key < nodeKey)      node->left = insertNode(node->left, parcel, inserted);
    else if (key > nodeKey) node->right = insertNode(node->right, parcel, inserted);
    else {
        inserted = false;     // duplicate key, nothing changes
        return node;
    }

    updateHeight(node);
    int balance = balanceFactor(node);

    // Left-Left
    if (balance > 1 && key < node->left->parcel->getTrackingID()) {
        return rotateRight(node);
    }
    // Right-Right
    if (balance < -1 && key > node->right->parcel->getTrackingID()) {
        return rotateLeft(node);
    }
    // Left-Right
    if (balance > 1 && key > node->left->parcel->getTrackingID()) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right-Left
    if (balance < -1 && key < node->right->parcel->getTrackingID()) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;   // already balanced
}

bool AVLTree::insert(Parcel* parcel) {
    if (parcel == nullptr) return false;
    bool inserted = false;
    root = insertNode(root, parcel, inserted);
    if (inserted) count++;
    return inserted;
}

// ============================================================
//  Search  O(log n)  (same as BST, but the tree is balanced)
// ============================================================
Parcel* AVLTree::search(int trackingID) const {
    const Node* cur = root;
    while (cur != nullptr) {
        int curKey = cur->parcel->getTrackingID();
        if (trackingID == curKey)     return cur->parcel;
        else if (trackingID < curKey) cur = cur->left;
        else                          cur = cur->right;
    }
    return nullptr;
}

// ============================================================
//  Traversals  O(n)
// ============================================================
void AVLTree::inorderPrint(const Node* node) const {
    if (node == nullptr) return;
    inorderPrint(node->left);
    cout << "  ";
    node->parcel->displayRow();
    inorderPrint(node->right);
}

void AVLTree::preorderPrint(const Node* node) const {
    if (node == nullptr) return;
    cout << "  ";
    node->parcel->displayRow();
    preorderPrint(node->left);
    preorderPrint(node->right);
}

void AVLTree::postorderPrint(const Node* node) const {
    if (node == nullptr) return;
    postorderPrint(node->left);
    postorderPrint(node->right);
    cout << "  ";
    node->parcel->displayRow();
}

void AVLTree::inorder() const {
    if (root == nullptr) { cout << "  (tree is empty)\n"; return; }
    inorderPrint(root);
}

void AVLTree::preorder() const {
    if (root == nullptr) { cout << "  (tree is empty)\n"; return; }
    preorderPrint(root);
}

void AVLTree::postorder() const {
    if (root == nullptr) { cout << "  (tree is empty)\n"; return; }
    postorderPrint(root);
}

// ============================================================
//  Small getters
// ============================================================
int AVLTree::getHeight() const { return heightOf(root); }
int AVLTree::size() const { return count; }
bool AVLTree::isEmpty() const { return count == 0; }
