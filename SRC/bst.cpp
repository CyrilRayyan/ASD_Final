#include "bst.hpp"
FolderBST::FolderBST() : root_(nullptr) {}

FolderBST::~FolderBST() {
    clear();
}

void FolderBST::clearHelper(TreeNode* curr) {
    if (!curr) return;
    clearHelper(curr->left);
    clearHelper(curr->right);
    delete curr;
}

void FolderBST::clear() {
    clearHelper(root_);
    root_ = nullptr;
}

FolderBST::TreeNode* FolderBST::insertNode(TreeNode* curr, const std::string& key, Node* val, bool& inserted) {
    if (!curr) {
        inserted = true;
        return new TreeNode(key, val);
    }
    if (key < curr->key) {
        curr->left = insertNode(curr->left, key, val, inserted);
    } else if (key > curr->key) {
        curr->right = insertNode(curr->right, key, val, inserted);
    } else {
        inserted = false;
    }
    return curr;
}

bool FolderBST::insert(const std::string& name, Node* node) {
    if (name.empty() || !node) return false;
    bool inserted = false;
    root_ = insertNode(root_, name, node, inserted);
    return inserted;
}

Node* FolderBST::findNode(TreeNode* curr, const std::string& key) const {
    if (!curr) return nullptr;
    if (key == curr->key) return curr->value;
    if (key < curr->key) return findNode(curr->left, key);
    return findNode(curr->right, key);
}

Node* FolderBST::find(const std::string& name) const {
    return findNode(root_, name);
}

FolderBST::TreeNode* FolderBST::findMin(TreeNode* curr) const {
    while (curr && curr->left) {
        curr = curr->left;
    }
    return curr;
}

FolderBST::TreeNode* FolderBST::removeNode(TreeNode* curr, const std::string& key, bool& removed) {
    if (!curr) return nullptr;

    if (key < curr->key) {
        curr->left = removeNode(curr->left, key, removed);
    } else if (key > curr->key) {
        curr->right = removeNode(curr->right, key, removed);
    } else {
        removed = true;
        if (!curr->left) {
            TreeNode* right_child = curr->right;
            delete curr;
            return right_child;
        }
        if (!curr->right) {
            TreeNode* left_child = curr->left;
            delete curr;
            return left_child;
        }
        TreeNode* successor = findMin(curr->right);
        curr->key = successor->key;
        curr->value = successor->value;
        curr->right = removeNode(curr->right, successor->key, removed);
    }
    return curr;
}

bool FolderBST::remove(const std::string& name) {
    if (name.empty()) return false;
    bool removed = false;
    root_ = removeNode(root_, name, removed);
    return removed;
}

void FolderBST::collectInOrderHelper(TreeNode* curr, std::vector<Node*>& out) const {
    if (!curr) return;
    collectInOrderHelper(curr->left, out);
    if (curr->value && !curr->value->is_deleted) {
        out.push_back(curr->value);
    }
    collectInOrderHelper(curr->right, out);
}

std::vector<Node*> FolderBST::collectInOrder() const {
    std::vector<Node*> out;
    collectInOrderHelper(root_, out);
    return out;
}

