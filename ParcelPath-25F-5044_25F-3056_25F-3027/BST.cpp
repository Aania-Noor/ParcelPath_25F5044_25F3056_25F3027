#include "BST.h"
#include <iostream>
using std:: cout;

// ============================================================
//  Constructor / Destructor
// ============================================================
BST::BST() : root(nullptr), count(0) {}

BST::~BST() {
    destroy(root);
}

// Deletes children first, then the node itself (postorder).
void BST::destroy(Node* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// ============================================================
//  Insert  (average O(log n), worst case O(n))
//  Returns the (possibly new) root of the subtree.
// ============================================================
BST::Node* BST::insertNode(Node* node, Parcel* parcel, bool& inserted) {
    if (node == nullptr) {                       // found the empty place
        Node* fresh = new Node;
        fresh->parcel = parcel;
        fresh->left = nullptr;
        fresh->right = nullptr;
        inserted = true;
        return fresh;
    }

    int key = parcel->getTrackingID();
    int nodeKey = node->parcel->getTrackingID();

    if (key < nodeKey)      node->left = insertNode(node->left, parcel, inserted);
    else if (key > nodeKey) node->right = insertNode(node->right, parcel, inserted);
    else                    inserted = false;    // duplicate key

    return node;
}

bool BST::insert(Parcel* parcel) {
    if (parcel == nullptr) return false;
    bool inserted = false;
    root = insertNode(root, parcel, inserted);
    if (inserted) count++;
    return inserted;
}

// ============================================================
//  Search  (average O(log n), worst case O(n))
//  Uses a loop: go left or right until the key is found.
// ============================================================
Parcel* BST::search(int trackingID) const {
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
void BST::inorderPrint(const Node* node) const {
    if (node == nullptr) return;
    inorderPrint(node->left);
    cout << "  ";
    node->parcel->displayRow();
    inorderPrint(node->right);
}

void BST::preorderPrint(const Node* node) const {
    if (node == nullptr) return;
    cout << "  ";
    node->parcel->displayRow();
    preorderPrint(node->left);
    preorderPrint(node->right);
}

void BST::postorderPrint(const Node* node) const {
    if (node == nullptr) return;
    postorderPrint(node->left);
    postorderPrint(node->right);
    cout << "  ";
    node->parcel->displayRow();
}

void BST::inorder() const {
    if (root == nullptr) { cout << "  (tree is empty)\n"; return; }
    inorderPrint(root);
}

void BST::preorder() const {
    if (root == nullptr) { cout << "  (tree is empty)\n"; return; }
    preorderPrint(root);
}

void BST::postorder() const {
    if (root == nullptr) { cout << "  (tree is empty)\n"; return; }
    postorderPrint(root);
}

// ============================================================
//  Height  O(n)
// ============================================================
int BST::heightOf(const Node* node) const {
    if (node == nullptr) return 0;
    int leftHeight = heightOf(node->left);
    int rightHeight = heightOf(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int BST::getHeight() const { return heightOf(root); }
int BST::size() const { return count; }
bool BST::isEmpty() const { return count == 0; }
