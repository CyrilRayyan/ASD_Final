#include "vfs.hpp"
#include <algorithm>
#include <iostream>

VirtualFS::VirtualFS() : next_id_(1), current_path_("/") {
    Node* root = new Node(next_id_++, "/", NodeType::DIR_NODE, 0, -1, "");
    nodes_.push_back(root);
}

VirtualFS::~VirtualFS() {
    for (Node* n : nodes_) {
        delete n;
    }
    nodes_.clear();
}

bool VirtualFS::isValidName(const std::string& name) const {
    if (name.empty() || name == "." || name == "..") {
        return false;
    }
    return name.find('/') == std::string::npos;
}

std::string VirtualFS::buildNodeFullPath(const Node* node) const {
    if (!node) return "";
    if (node->parent_id == -1) return "/";

    std::vector<std::string> parts;
    const Node* curr = node;
    while (curr != nullptr && curr->parent_id != -1) {
        parts.push_back(curr->name);
        Node* parent = nullptr;
        for (Node* candidate : nodes_) {
            if (!candidate->is_deleted && candidate->id == curr->parent_id) {
                parent = candidate;
                break;
            }
        }
        curr = parent;
    }

    std::string full;
    for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
        full += "/" + *it;
    }
    return full.empty() ? "/" : full;
}

Node* VirtualFS::findNodeByPath(const std::string& normalized_path) const {
    for (Node* n : nodes_) {
        if (!n->is_deleted && buildNodeFullPath(n) == normalized_path) {
            return n;
        }
    }
    return nullptr;
}

bool VirtualFS::hasDuplicateName(int parent_id, const std::string& name) const {
    for (const Node* n : nodes_) {
        if (!n->is_deleted && n->parent_id == parent_id && n->name == name) {
            return true;
        }
    }
    return false;
}

void VirtualFS::cmdMkdir(const std::string& name) {
    if (!isValidName(name)) {
        std::cout << "Error: nama folder tidak valid\n";
        return;
    }

    Node* cwd_node = findNodeByPath(current_path_);
    if (!cwd_node || cwd_node->type != NodeType::DIR_NODE) {
        std::cout << "Error: folder aktif tidak ditemukan\n";
        return;
    }

if (hasDuplicateName(cwd_node->id, name)) {
    std::cout << "Error: '" << name << "' sudah ada\n";
    return;
}

    Node* dir = new Node(next_id_++, name, NodeType::DIR_NODE, 0, cwd_node->id, "");
    nodes_.push_back(dir);
}

void VirtualFS::cmdTouch(const std::string& name, long long size) {
    if (!isValidName(name)) {
        std::cout << "Error: nama file tidak valid\n";
        return;
    }
    if (size < 0) {
        std::cout << "Error: ukuran file tidak boleh negatif\n";
        return;
    }

    Node* cwd_node = findNodeByPath(current_path_);
    if (!cwd_node || cwd_node->type != NodeType::DIR_NODE) {
        std::cout << "Error: folder aktif tidak ditemukan\n";
        return;
    }

    if (hasDuplicateName(cwd_node->id, name)) {
        std::cout << "Error: '" << name << "' sudah ada di folder ini\n";
        return;
    }

    Node* file = new Node(next_id_++, name, NodeType::FILE_NODE, size, cwd_node->id, "");
    nodes_.push_back(file);
}

void VirtualFS::cmdCd(const std::string& raw_path) {
    std::string target = raw_path.empty() ? "/" : raw_path;
    std::string norm = resolveAndNormalizePath(current_path_, target);

    Node* node = findNodeByPath(norm);
    if (!node) {
        std::cout << "Error: path '" << norm << "' tidak ditemukan\n";
        return;
    }
    if (node->type != NodeType::DIR_NODE) {
        std::cout << "Error: '" << norm << "' bukan folder\n";
        return;
    }

    current_path_ = norm;
}

void VirtualFS::cmdLs(const std::string& raw_path) {
    std::string norm = resolveAndNormalizePath(current_path_, raw_path);
    Node* node = findNodeByPath(norm);

    if (!node) {
        std::cout << "Error: path '" << norm << "' tidak ditemukan\n";
        return;
    }
    if (node->type != NodeType::DIR_NODE) {
        std::cout << node->name << "\n";
        return;
    }

    std::vector<std::string> entries;
    for (const Node* n : nodes_) {
        if (!n->is_deleted && n->parent_id == node->id) {
            std::string label = n->name;
            if (n->type == NodeType::DIR_NODE) label += "/";
            entries.push_back(label);
        }
    }

    std::sort(entries.begin(), entries.end());
    for (const std::string& item : entries) {
        std::cout << item << "\n";
    }
}

void VirtualFS::cmdStat(const std::string& raw_path) {
    std::string norm = resolveAndNormalizePath(current_path_, raw_path);
    Node* node = findNodeByPath(norm);

    if (!node) {
        std::cout << "Error: path '" << norm << "' tidak ditemukan\n";
        return;
    }

    std::string type_str = "FILE";
    if (node->type == NodeType::DIR_NODE) type_str = "DIR";
    else if (node->type == NodeType::SYMLINK_NODE) type_str = "SYMLINK";

    std::cout << "ID: " << node->id << "\n"
              << "Name: " << node->name << "\n"
              << "Path: " << norm << "\n"
              << "Type: " << type_str << "\n"
              << "Size: " << node->size << "\n";
}