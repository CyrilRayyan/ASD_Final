#ifndef NODE_HPP
#define NODE_HPP

#include <string>
enum class NodeType {
    FILE_NODE,
    DIR_NODE,
    SYMLINK_NODE
};

struct Node {
    int id;
    std::string name;
    NodeType type;
    long long size;
    int parent_id;
    std::string target_path;
    bool is_broken;
    bool is_deleted;

    Node(int node_id, const std::string& node_name, NodeType node_type,
    long long node_size = 0, int parent = -1,
    const std::string& target = "")
    : id(node_id),
    name (node_name),
    type (node_type),
    size (node_size),
    parent_id(parent),
    target_path(target),
    is_broken(false),
    is_deleted(false) {}
};

// cureent_path dengan input path
std::string resolveAndNormalizePath(const std::string& current_path,
                                   const std::string& raw_path);
// full path parent dan nama entry
void splitParentAndName(const std::string& normalized_path,
                        std::string& out_parent_path,
                        std::string& out_name);
#endif