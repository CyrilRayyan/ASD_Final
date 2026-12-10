#include "graph.hpp"

int DirectedGraph::findAdjIndex(int node_id) const {
    for (std::size_t i = 0; i < adj_.size(); ++i) {
        if (adj_[i].node_id == node_id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void DirectedGraph::addVertex(int node_id) {
    if (findAdjIndex(node_id) != -1) return;
    AdjList list;
    list.node_id = node_id;
    adj_.push_back(list);
}

void DirectedGraph::removeVertex(int node_id) {
    removeEdgesByNode(node_id);
    int idx = findAdjIndex(node_id);
    if (idx != -1) {
        adj_.erase(adj_.begin() + idx);
    }
}

bool DirectedGraph::hasVertex(int node_id) const {
    return findAdjIndex(node_id) != -1;
}

void DirectedGraph::addEdge(int from_id, int to_id, EdgeKind kind, const std::string& target_path) {
    addVertex(from_id);
    if (to_id != -1) {
        addVertex(to_id);
    }

    int idx = findAdjIndex(from_id);
    if (idx == -1) return;

    for (GraphEdge& e : adj_[static_cast<std::size_t>(idx)].edges) {
        if (e.to_id == to_id && e.kind == kind && e.target_path == target_path) {
            return;
        }
    }

    adj_[static_cast<std::size_t>(idx)].edges.emplace_back(from_id, to_id, kind, target_path);
}

void DirectedGraph::removeEdge(int from_id, int to_id, EdgeKind kind) {
    int idx = findAdjIndex(from_id);
    if (idx == -1) return;

    auto& edges = adj_[static_cast<std::size_t>(idx)].edges;
    for (std::size_t i = 0; i < edges.size(); ) {
        if (edges[i].to_id == to_id && edges[i].kind == kind) {
            edges.erase(edges.begin() + static_cast<long>(i));
        } else {
            ++i;
        }
    }
}

void DirectedGraph::removeEdgesByNode(int node_id) {
    int idx = findAdjIndex(node_id);
    if (idx != -1) {
        adj_[static_cast<std::size_t>(idx)].edges.clear();
    }

    for (AdjList& list : adj_) {
        for (std::size_t i = 0; i < list.edges.size(); ) {
            if (list.edges[i].to_id == node_id) {
                list.edges.erase(list.edges.begin() + static_cast<long>(i));
            } else {
                ++i;
            }
        }
    }
}

std::vector<GraphEdge> DirectedGraph::outgoingEdges(int from_id) const {
    int idx = findAdjIndex(from_id);
    if (idx == -1) return {};
    return adj_[static_cast<std::size_t>(idx)].edges;
}

std::vector<GraphEdge> DirectedGraph::incomingEdges(int to_id) const {
    std::vector<GraphEdge> result;
    for (const AdjList& list : adj_) {
        for (const GraphEdge& e : list.edges) {
            if (e.to_id == to_id) {
                result.push_back(e);
            }
        }
    }
    return result;
}

bool DirectedGraph::hasPath(int start_id, int target_id) const {
    if (start_id == target_id) return true;
    if (!hasVertex(start_id) || !hasVertex(target_id)) return false;

    std::vector<int> visited;
    std::vector<int> stack;
    stack.push_back(start_id);

    while (!stack.empty()) {
        int curr = stack.back();
        stack.pop_back();

        bool seen = false;
        for (int v : visited) {
            if (v == curr) {
                seen = true;
                break;
            }
        }
        if (seen) continue;
        visited.push_back(curr);

        if (curr == target_id) return true;

        int idx = findAdjIndex(curr);
        if (idx != -1) {
            for (const GraphEdge& e : adj_[static_cast<std::size_t>(idx)].edges) {
                if (e.to_id != -1) {
                    stack.push_back(e.to_id);
                }
            }
        }
    }

    return false;
}

void DirectedGraph::clear() {
    adj_.clear();
}