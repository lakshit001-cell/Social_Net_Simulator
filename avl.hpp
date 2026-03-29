#pragma once
#include <string>
#include <vector>
#include <algorithm> // For std::max
using namespace std;
#include <bits/stdc++.h>


// Post structure
struct Post {
    long long ts;
    string content;
    Post(long long t = 0, const string &c = "") : ts(t), content(c) {}
};

// AVL node structure
struct AVLNode {
    Post post;
    AVLNode *left;
    AVLNode *right;
    int height; 
    
    // Constructor initializes height to 0 for a new leaf node
    AVLNode(const Post &p) : post(p), left(nullptr), right(nullptr), height(0) {}
};

/**

 */
int height(AVLNode *node) {
    if (node == nullptr)
         return -1; // Base case for null nodes
    return node->height;
}

/**

 */
void update_height(AVLNode *node) {
    if (node)
         // Height is 1 + max height of its children
         node->height = 1 + max(height(node->left), height(node->right));
}

/**

 */
int getBalance(AVLNode *node) {
    if (node == nullptr) return 0;
    return height(node->left) - height(node->right);
}

// ---- Rotations ----

/**

 */
AVLNode* rightRotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    update_height(y);
    update_height(x);

    // Return new root
    return x;
}

/**

 */
AVLNode* leftRotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    update_height(x);
    update_height(y);

    // Return new root
    return y;
}



AVLNode* avl_insert(AVLNode *node, const Post &post) {
    // 1. Standard BST insertion
    if (!node) 
        return new AVLNode(post);
    // Use timestamp 'ts' as the key
    if (post.ts < node->post.ts)
        node->left = avl_insert(node->left, post);
    else
        // Allow duplicate timestamps (or greater) to go right
        node->right = avl_insert(node->right, post);

    // 2. Update height of this ancestor node
    update_height(node);

    // 3. Get the balance factor to check for imbalance
    int balance = getBalance(node);

    // 4. If unbalanced, perform rotations

    // Left Left Case
    if (balance > 1 && post.ts < node->left->post.ts)
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && post.ts > node->right->post.ts)
        return leftRotate(node);
    // Left Right Case
    if (balance > 1 && post.ts > node->left->post.ts) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    // Right Left Case
    if (balance < -1 && post.ts < node->right->post.ts) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    
    return node;
}



void collect_descending(AVLNode *node, vector<Post> &out, int limit) {
    if (!node) {
        return; // Base case: null node
    }

    // 1. Recurse right first (larger timestamps)
    collect_descending(node->right, out, limit);
    // 2. Stop if limit was met by the right subtree
    if (limit != -1 && (int)out.size() >= limit) {
        return;
    }
    // 3. Add current node
    out.push_back(node->post);
    // 4. Stop if limit was met by adding this node
    if (limit != -1 && (int)out.size() >= limit) {
        return;
    }
    
    collect_descending(node->left, out, limit);
}
