#include "header.hpp"
#include <algorithm>
using namespace std;
// ==================== HELPERS ====================

Posts::Posts() : root(nullptr), counter(0) {}

Posts::~Posts() {
    destroyTree(root);
}

void Posts::destroyTree(Node* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

int Posts::getHeight(Node* node) {
    return node ? node->height : 0;
}

int Posts::getBalance(Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

Node* Posts::rotateRight(Node* y) {
    Node* x = y->left;
    Node* z = x->right;
    
    x->right = y;
    y->left = z;
    
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    
    return x;
}

Node* Posts::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* z = y->left;
    
    y->left = x;
    x->right = z;
    
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    
    return y;
}

Node* Posts::insert(Node* node, long long timestamp, const string& content) {
    if (!node)
        return new Node(timestamp, content);
    
    if (timestamp < node->timestamp)
        node->left = insert(node->left, timestamp, content);
    else
        node->right = insert(node->right, timestamp, content);
    
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    
    int balance = getBalance(node);
    
    // Left Left Case
    if (balance > 1 && timestamp < node->left->timestamp)
        return rotateRight(node);
    
    // Right Right Case
    if (balance < -1 && timestamp > node->right->timestamp)
        return rotateLeft(node);
    
    // Left Right Case
    if (balance > 1 && timestamp > node->left->timestamp) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    // Right Left Case
    if (balance < -1 && timestamp < node->right->timestamp) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    return node;
}

// ==================== MAIN STUFF ====================

void Posts::addPost(const string& content) {
    root = insert(root, counter++, content);
}

void Posts::traversal(Node* node, vector<string>& posts, int& count, int limit) {
    if (!node || (limit != -1 && count >= limit))
        return;
    
    traversal(node->right, posts, count, limit);
    
    if (limit == -1 || count < limit) {
        posts.push_back(node->content);
        count++;
    }
    
    traversal(node->left, posts, count, limit);
}

// ==================== FINAL FUNCTION ====================

vector<string> Posts::lastposts(int n) {
    vector<string> posts;
    int count = 0;
    traversal(root, posts, count, n);
    return posts;
}