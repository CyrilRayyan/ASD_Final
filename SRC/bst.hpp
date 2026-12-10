#ifndef BST_HPP
#define BST_HPP

#include "node.hpp"
#include <string>
#include <vector>

class FolderBST {
public:
    FolderBST();
    ~FolderBST();

    FolderBST(const FolderBST&) = delete;
    FolderBST& operator=(const FolderBST&) = delete;

    bool insert(const std::string& name, Node* node);
    Node* find(const std::string& name) const;
    bool remove(const std::string& name);
    void clear();

    std::vector<Node*> collectInOrder() const;
    bool empty() const { return root_ == nullptr; }

private:
    struct TreeNode {
        std::string key;
        Node* value;
        TreeNode* left;
        TreeNode* right;

        TreeNode(const std::string& k, Node* v)
            : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    TreeNode* root_;

    TreeNode* insertNode(TreeNode* curr, const std::string& key, Node* val, bool& inserted);
    Node* findNode(TreeNode* curr, const std::string& key) const;
    TreeNode* removeNode(TreeNode* curr, const std::string& key, bool& removed);
    TreeNode* findMin(TreeNode* curr) const;
    void collectInOrderHelper(TreeNode* curr, std::vector<Node*>& out) const;
    void clearHelper(TreeNode* curr);
};

#endif