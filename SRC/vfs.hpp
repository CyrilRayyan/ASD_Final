#ifndef VFS_HPP
#define VFS_HPP

#include "node.hpp"
#include <string>
#include <vector>

class VirtualFS {
public:
    VirtualFS();
    ~VirtualFS();

    std::string getCurrentPath() const { return current_path_; }
    void cmdMkdir(const std::string& name);
    void cmdTouch(const std::string& name, long long size);
    void cmdCd(const std::string& raw_path);
    void cmdLs(const std::string& raw_path = "");
    void cmdStat(const std::string& raw_path);

private:
    int next_id_;
    std::string current_path_;
    std::vector<Node*> nodes_;

    Node* findNodeByPath(const std::string& normalized_path) const;
    std::string buildNodeFullPath(const Node* node) const;
    bool hasDuplicateName(int parent_id, const std::string& name) const;
    bool isValidName(const std::string& name) const;
};

#endif