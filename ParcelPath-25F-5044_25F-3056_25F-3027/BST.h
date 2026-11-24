
#ifndef BST_H
#define BST_H

#include "Parcel.h"

// ============================================================
//  BST  (Binary Search Tree)
//  Ordered parcel index. Key = tracking ID.
//  Smaller keys go to the left, larger keys go to the right.
//  The tree does NOT own the parcels (only its own nodes).
//
//  Height convention: empty tree = 0, one node = 1.
// ============================================================
class BST {
private:
    struct Node {
        Parcel* parcel;
        Node* left;
        Node* right;
    };

    Node* root;
    int count;

    // ---------- Recursive helpers ----------
    Node* insertNode(Node* node, Parcel* parcel, bool& inserted);
    void inorderPrint(const Node* node) const;
    void preorderPrint(const Node* node) const;
    void postorderPrint(const Node* node) const;
    int heightOf(const Node* node) const;
    void destroy(Node* node);

    // Copying is disabled so two trees never free the same nodes.
    BST(const BST&);
    BST& operator=(const BST&);

public:
    BST();
    ~BST();

    bool insert(Parcel* parcel);          // false if the tracking ID already exists
    Parcel* search(int trackingID) const; // nullptr if not found

    void inorder() const;     // Left, Node, Right  (sorted order)
    void preorder() const;    // Node, Left, Right
    void postorder() const;   // Left, Right, Node

    int getHeight() const;
    int size() const;
    bool isEmpty() const;
};

#endif
