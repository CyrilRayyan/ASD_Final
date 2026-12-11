#ifndef VFS_HPP
#define VFS_HPP

#include "bst.hpp"
#include "btree.hpp"
#include "graph.hpp"
#include "hash_table.hpp"
#include "node.hpp"
#include <string>
#include <vector>

class VirtualFS {
public:
    VirtualFS();
    ~VirtualFS();

    VirtualFS(const VirtualFS&) = delete;
    VirtualFS& operator=(const VirtualFS&) = delete;

    std::string getCurrentPath() const { return current_path_; }

    void cmdMkdir(const std::string& name);
    void cmdTouch(const std::string& name, long long size);
    void cmdCd(const std::string& raw_path);
    void cmdLs(const std::string& raw_path = "");
    void cmdStat(const std::string& raw_path);
    void cmdRm(const std::string& raw_path, bool recursive = false);
    void cmdLn(const std::string& target, const std::string& link_path);

private:
    struct FolderEntry {
        int folder_id;
        FolderBST* bst;

        FolderEntry(int id, FolderBST* tree) : folder_id(id), bst(tree) {}
    };

    int next_id_;
    std::string current_path_;
    std::vector<Node*> nodes_;
    HashTable path_index_;
    std::vector<FolderEntry> folder_bsts_;
    BTree size_index_;
    DirectedGraph hierarchy_graph_;

    FolderBST* getOrCreateFolderBST(int folder_id);
    FolderBST* findFolderBST(int folder_id) const;
    Node* findNodeByPath(const std::string& normalized_path) const;
    std::string buildNodeFullPath(const Node* node) const;
    bool hasDuplicateName(int parent_id, const std::string& name) const;
    bool isValidName(const std::string& name) const;
    bool removeNodeRecursive(Node* target);
    bool isAncestorOrSame(int ancestor_id, int descendant_id)const;
};

#endif