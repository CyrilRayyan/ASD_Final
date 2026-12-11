#include "vfs.hpp"
#include <iostream>

VirtualFS::VirtualFS()
    : next_id_(1),
      current_path_("/"),
      size_index_(4) {
    Node* root = new Node(next_id_++, "/", NodeType::DIR_NODE, 0, -1, "");
    nodes_.push_back(root);
    path_index_.insert("/", root);
    getOrCreateFolderBST(root->id);
    hierarchy_graph_.addVertex(root->id);
}

VirtualFS::~VirtualFS() {
    for (FolderEntry& entry : folder_bsts_) {
        delete entry.bst;
        entry.bst = nullptr;
    }
    folder_bsts_.clear();

    size_index_.clear();
    hierarchy_graph_.clear();
    path_index_.clear();

    for (Node* n : nodes_) {
        delete n;
    }
    nodes_.clear();
}

FolderBST* VirtualFS::getOrCreateFolderBST(int folder_id) {
    for (FolderEntry& entry : folder_bsts_) {
        if (entry.folder_id == folder_id) {
            return entry.bst;
        }
    }
    FolderBST* created = new FolderBST();
    folder_bsts_.push_back(FolderEntry(folder_id, created));
    return created;
}

FolderBST* VirtualFS::findFolderBST(int folder_id) const {
    for (const FolderEntry& entry : folder_bsts_) {
        if (entry.folder_id == folder_id) {
            return entry.bst;
        }
    }
    return nullptr;
}

bool VirtualFS::isValidName(const std::string& name) const {
    if (name.empty() || name == "." || name == "..") {
        return false;
    }
    return name.find('/') == std::string::npos;
}
   bool VirtualFS::isAncestorOrSame(int ancestor_id, int descendant_id) const {
    if (ancestor_id == descendant_id) return true;

    int curr_id = descendant_id;
    while (curr_id != -1) {
        if (curr_id == ancestor_id) return true;

        Node* curr_node = nullptr;
        for (Node* n : nodes_) {
            if (!n->is_deleted && n->id == curr_id) {
                curr_node = n;
                break;
            }
        }
        if (!curr_node) break;
        curr_id = curr_node->parent_id;
    }
    return false;
}

bool VirtualFS::removeNodeRecursive(Node* target) {
    if (!target || target->is_deleted || target->parent_id == -1) {
        return false;
    }

    if (target->type == NodeType::DIR_NODE) {
        FolderBST* dir_bst = findFolderBST(target->id);
        if (dir_bst) {
            std::vector<Node*> children = dir_bst->collectInOrder();
            for (Node* child : children) {
                removeNodeRecursive(child);
            }
            dir_bst->clear();
        }
    }

    std::string full_path = buildNodeFullPath(target);
    path_index_.erase(full_path);

    FolderBST* parent_bst = findFolderBST(target->parent_id);
    if (parent_bst) {
        parent_bst->remove(target->name);
    }

    if (target->type == NodeType::FILE_NODE) {
        size_index_.eraseLazy(target);
    }

    hierarchy_graph_.removeVertex(target->id);
    target->is_deleted = true;
    return true;
}

void VirtualFS::cmdRm(const std::string& raw_path, bool recursive) {
    if (raw_path.empty()) {
        std::cout << "Error: path target wajib diisi\n";
        return;
    }

    std::string norm = resolveAndNormalizePath(current_path_, raw_path);
    if (norm == "/") {
        std::cout << "Error: tidak bisa menghapus root '/'\n";
        return;
    }

    Node* target = findNodeByPath(norm);
    if (!target) {
        std::cout << "Error: path '" << norm << "' tidak ditemukan\n";
        return;
    }

    Node* cwd_node = findNodeByPath(current_path_);
    if (cwd_node && isAncestorOrSame(target->id, cwd_node->id)) {
        std::cout << "Error: tidak bisa menghapus direktori aktif atau leluhurnya\n";
        return;
    }

    if (target->type == NodeType::DIR_NODE && !recursive) {
        FolderBST* dir_bst = findFolderBST(target->id);
        if (dir_bst && !dir_bst->collectInOrder().empty()) {
            std::cout << "Error: '" << norm << "' tidak kosong (gunakan -r untuk hapus rekursif)\n";
            return;
        }
    }

    if (!removeNodeRecursive(target)) {
        std::cout << "Error: gagal menghapus '" << norm << "'\n";
    }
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
    Node* found = path_index_.find(normalized_path);
    if (found && !found->is_deleted) {
        return found;
    }
    return nullptr;
}

bool VirtualFS::hasDuplicateName(int parent_id, const std::string& name) const {
    FolderBST* bst = findFolderBST(parent_id);
    if (!bst) return false;
    Node* existing = bst->find(name);
    return existing != nullptr && !existing->is_deleted;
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

    std::string full_path = buildNodeFullPath(dir);
    path_index_.insert(full_path, dir);

    FolderBST* parent_bst = getOrCreateFolderBST(cwd_node->id);
    parent_bst->insert(name, dir);
    getOrCreateFolderBST(dir->id);

    hierarchy_graph_.addVertex(dir->id);
    hierarchy_graph_.addEdge(cwd_node->id, dir->id, EdgeKind::CONTAINS, full_path);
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
        std::cout << "Error: '" << name << "' sudah ada\n";
        return;
    }

    Node* file = new Node(next_id_++, name, NodeType::FILE_NODE, size, cwd_node->id, "");
    nodes_.push_back(file);

    std::string full_path = buildNodeFullPath(file);
    path_index_.insert(full_path, file);

    FolderBST* parent_bst = getOrCreateFolderBST(cwd_node->id);
    parent_bst->insert(name, file);

    size_index_.insert(size, file);
    hierarchy_graph_.addVertex(file->id);
    hierarchy_graph_.addEdge(cwd_node->id, file->id, EdgeKind::CONTAINS, full_path);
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

    FolderBST* bst = findFolderBST(node->id);
    if (!bst) return;

    std::vector<Node*> sorted_children = bst->collectInOrder();
    for (const Node* n : sorted_children) {
        std::string label = n->name;
        if (n->type == NodeType::DIR_NODE) label += "/";
        std::cout << label << "\n";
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

    if (node->type == NodeType::SYMLINK_NODE) {
        std::string parent_dir;
        std::string dummy_name;
        splitParentAndName(norm, parent_dir, dummy_name);

        std::string norm_target = resolveAndNormalizePath(parent_dir, node->target_path);
        Node* target_node = findNodeByPath(norm_target);
        bool is_broken = (target_node == nullptr || target_node->is_deleted);
        node->is_broken = is_broken;

        std::cout << "Target: " << node->target_path << "\n"
                  << "Broken: " << (is_broken ? "yes" : "no") << "\n";
    }
}

void VirtualFS::cmdLn(const std::string& target, const std::string& link_path) {
    if (target.empty() || link_path.empty()) {
        std::cout << "Usage: ln [-s] <target> <link_path>\n";
        return;
    }

    std::string norm_link = resolveAndNormalizePath(current_path_, link_path);
    if (norm_link == "/") {
        std::cout << "Error: tidak bisa membuat symlink di root '/'\n";
        return;
    }

    std::string parent_path;
    std::string link_name;
    splitParentAndName(norm_link, parent_path, link_name);

    if (!isValidName(link_name)) {
        std::cout << "Error: nama symlink tidak valid\n";
        return;
    }

    Node* parent_node = findNodeByPath(parent_path);
    if (!parent_node || parent_node->is_deleted) {
        std::cout << "Error: folder induk '" << parent_path << "' tidak ditemukan\n";
        return;
    }
    if (parent_node->type != NodeType::DIR_NODE) {
        std::cout << "Error: '" << parent_path << "' bukan folder\n";
        return;
    }
    if (hasDuplicateName(parent_node->id, link_name)) {
        std::cout << "Error: '" << link_name << "' sudah ada\n";
        return;
    }

    std::string norm_target = resolveAndNormalizePath(current_path_, target);
    Node* target_node = findNodeByPath(norm_target);
    bool broken = (target_node == nullptr);

    Node* link_node = new Node(next_id_++, link_name, NodeType::SYMLINK_NODE,
                               0, parent_node->id, target);
    link_node->is_broken = broken;

    nodes_.push_back(link_node);
    path_index_.insert(norm_link, link_node);

    FolderBST* parent_bst = getOrCreateFolderBST(parent_node->id);
    if (parent_bst) {
        parent_bst->insert(link_name, link_node);
    }

    hierarchy_graph_.addVertex(link_node->id);
    hierarchy_graph_.addEdge(parent_node->id, link_node->id,
                             EdgeKind::CONTAINS, norm_link);
    if (!broken && target_node) {
        hierarchy_graph_.addEdge(link_node->id, target_node->id,
                                 EdgeKind::SYMLINK, target);
    }
}