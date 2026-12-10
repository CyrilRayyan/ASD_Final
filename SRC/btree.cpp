#include "btree.hpp"

BTree::BTree(int order)
    : order_(order < 3 ? 3 : order),
      max_entries_((order < 3 ? 3 : order) - 1),
      root_(nullptr) {}

BTree::~BTree() {
    clear();
}

void BTree::clearHelper(BTreeNode* curr) {
    if (!curr) return;
    for (BTreeNode* child : curr->children) {
        clearHelper(child);
    }
    delete curr;
}

void BTree::clear() {
    clearHelper(root_);
    root_ = nullptr;
}

void BTree::splitChild(BTreeNode* parent, std::size_t child_index) {
    BTreeNode* full_child = parent->children[child_index];
    BTreeNode* new_sibling = new BTreeNode(full_child->is_leaf);

    std::size_t mid = full_child->entries.size() / 2;
    Entry promoted = full_child->entries[mid];

    for (std::size_t i = mid + 1; i < full_child->entries.size(); ++i) {
        new_sibling->entries.push_back(full_child->entries[i]);
    }

    if (!full_child->is_leaf) {
        for (std::size_t i = mid + 1; i < full_child->children.size(); ++i) {
            new_sibling->children.push_back(full_child->children[i]);
        }
        full_child->children.resize(mid + 1);
    }

    full_child->entries.resize(mid);

    parent->entries.insert(parent->entries.begin() + static_cast<long>(child_index), promoted);
    parent->children.insert(parent->children.begin() + static_cast<long>(child_index) + 1, new_sibling);
}

void BTree::insertNonFull(BTreeNode* curr, long long size_key, Node* node) {
    if (curr->is_leaf) {
        std::size_t pos = 0;
        while (pos < curr->entries.size() && curr->entries[pos].size_key < size_key) {
            ++pos;
        }
        curr->entries.insert(curr->entries.begin() + static_cast<long>(pos),
                             Entry(size_key, node, false));
        return;
    }

    std::size_t child_idx = 0;
    while (child_idx < curr->entries.size() && size_key > curr->entries[child_idx].size_key) {
        ++child_idx;
    }

    if (static_cast<int>(curr->children[child_idx]->entries.size()) >= max_entries_) {
        splitChild(curr, child_idx);
        if (size_key > curr->entries[child_idx].size_key) {
            ++child_idx;
        }
    }

    insertNonFull(curr->children[child_idx], size_key, node);
}

void BTree::insert(long long size_key, Node* node) {
    if (!node) return;

    if (!root_) {
        root_ = new BTreeNode(true);
        root_->entries.push_back(Entry(size_key, node, false));
        return;
    }

    if (static_cast<int>(root_->entries.size()) >= max_entries_) {
        BTreeNode* new_root = new BTreeNode(false);
        new_root->children.push_back(root_);
        splitChild(new_root, 0);
        root_ = new_root;
    }

    insertNonFull(root_, size_key, node);
}

bool BTree::eraseLazyHelper(BTreeNode* curr, const Node* target) {
    if (!curr || !target) return false;

    bool erased = false;
    for (Entry& e : curr->entries) {
        if (!e.deleted && e.node == target) {
            e.deleted = true;
            erased = true;
        }
    }

    for (BTreeNode* child : curr->children) {
        if (eraseLazyHelper(child, target)) {
            erased = true;
        }
    }
    return erased;
}

bool BTree::eraseLazy(const Node* target) {
    return eraseLazyHelper(root_, target);
}

bool BTree::matchesSize(long long sz, long long min_size, bool has_min,
                        long long max_size, bool has_max) const {
    if (has_min && sz < min_size) return false;
    if (has_max && sz > max_size) return false;
    return true;
}

void BTree::collectRangeHelper(const BTreeNode* curr, long long min_size, bool has_min,
                               long long max_size, bool has_max,
                               std::vector<Node*>& out) const {
    if (!curr) return;

    std::size_t i = 0;
    while (i < curr->entries.size()) {
        if (!curr->is_leaf && i < curr->children.size()) {
            if (!has_min || curr->entries[i].size_key >= min_size) {
                collectRangeHelper(curr->children[i], min_size, has_min, max_size, has_max, out);
            }
        }

        const Entry& e = curr->entries[i];
        if (!e.deleted && e.node && !e.node->is_deleted &&
            matchesSize(e.size_key, min_size, has_min, max_size, has_max)) {
            out.push_back(e.node);
        }

        if (has_max && e.size_key > max_size && curr->is_leaf) {
            break;
        }
        ++i;
    }

    if (!curr->is_leaf && i < curr->children.size()) {
        collectRangeHelper(curr->children[i], min_size, has_min, max_size, has_max, out);
    }
}

std::vector<Node*> BTree::findBySize(long long min_size, bool has_min,
                                   long long max_size, bool has_max) const {
    std::vector<Node*> out;
    collectRangeHelper(root_, min_size, has_min, max_size, has_max, out);
    return out;
}

void BTree::countActiveHelper(const BTreeNode* curr, std::size_t& count) const {
    if (!curr) return;
    for (const Entry& e : curr->entries) {
        if (!e.deleted && e.node && !e.node->is_deleted) {
            ++count;
        }
    }
    for (const BTreeNode* child : curr->children) {
        countActiveHelper(child, count);
    }
}

std::size_t BTree::activeCount() const {
    std::size_t count = 0;
    countActiveHelper(root_, count);
    return count;
}