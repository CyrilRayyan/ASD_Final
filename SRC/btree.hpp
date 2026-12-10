#ifndef BTREE_HPP
#define BTREE_HPP

#include "node.hpp"
#include <cstddef>
#include <vector>

class BTree {
    public:
    explicit BTree(int order = 4);
    ~BTree();
    
    BTree(const BTree&) = delete;

    void insert (long long size_key, Node* node);
    bool eraseLazy(const Node* target);
    std::vector<Node*> findBySize(long long min_size, bool has_min,
                                long long max_size, bool has_max) const;
void clear ();

int order () const {return order_;}
std::size_t activeCount() const;

private:
struct Entry{
    long long size_key;
    Node* node;
    bool deleted;

    Entry(long long k = 0, Node* n = nullptr, bool del = false)
        :size_key(k), node(n), deleted(del) {}       
};

struct BTreeNode {
        bool is_leaf;
        std::vector<Entry> entries;
        std::vector<BTreeNode*> children;

        explicit BTreeNode(bool leaf) : is_leaf(leaf) {}
    };

    int order_;
    int max_entries_;
    BTreeNode* root_;

    void insertNonFull(BTreeNode* curr, long long size_key, Node* node);
    void splitChild(BTreeNode* parent, std::size_t child_index);
    bool eraseLazyHelper(BTreeNode* curr, const Node* target);
    void collectRangeHelper(const BTreeNode* curr, long long min_size, bool has_min,
                             long long max_size, bool has_max,
                             std::vector<Node*>& out) const;
    void countActiveHelper(const BTreeNode* curr, std::size_t& count) const;
    void clearHelper(BTreeNode* curr);
    bool matchesSize(long long sz, long long min_size, bool has_min,
                     long long max_size, bool has_max) const;
};

#endif