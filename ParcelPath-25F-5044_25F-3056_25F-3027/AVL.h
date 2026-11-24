#ifndef AVL_H
#define AVL_H

#include "Parcel.h"

// ============================================================
//  AVLTree  (self-balancing Binary Search Tree)
//  Same idea as the BST, but after every insertion the tree
//  checks the balance of each node on the path and rotates
//  when the heights of the two children differ by more than 1.
//  This keeps the height close to log2(n).
//  The tree does NOT own the parcels (only its own nodes).
//
//  Height convention: empty tree = 0, one node = 1.
// ============================================================
class AVLTree {
private:
    struct Node {
        Parcel* parcel;
        Node* left;
        Node* right;
        int height;       // height of the subtree rooted at this node
    };

    Node* root;
    int count;

    // ---------- Helpers ----------
    int heightOf(const Node* node) const;
    int balanceFactor(const Node* node) const;   // left height - right height
    void updateHeight(Node* node);
    Node* rotateRight(Node* y);
    Node* rotateLeft(Node* x);
    Node* insertNode(Node* node, Parcel* parcel, bool& inserted);

    void inorderPrint(const Node* node) const;
    void preorderPrint(const Node* node) const;
    void postorderPrint(const Node* node) const;
    void destroy(Node* node);

    // Copying is disabled so two trees never free the same nodes.
    AVLTree(const AVLTree&);
    AVLTree& operator=(const AVLTree&);

public:
    AVLTree();
    ~AVLTree();

    bool insert(Parcel* parcel);          // false if the tracking ID already exists
    Parcel* search(int trackingID) const; // nullptr if not found

    void inorder() const;
    void preorder() const;
    void postorder() const;

    int getHeight() const;
    int size() const;
    bool isEmpty() const;
};

#endif

