#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <string>
#include <vector>

enum class EdgeKind {
    CONTAINS,
    SYMLINK
};

struct GraphEdge {
    int from_id;
    int to_id;
    EdgeKind kind;
    std::string target_path;

    GraphEdge(int from, int to, EdgeKind edge_kind, const std::string& path = "")
        : from_id(from), to_id(to), kind(edge_kind), target_path(path) {}
};

class DirectedGraph {
public:
    DirectedGraph() = default;
    ~DirectedGraph() = default;

    void addVertex(int node_id);
    void removeVertex(int node_id);
    bool hasVertex(int node_id) const;

    void addEdge(int from_id, int to_id, EdgeKind kind, const std::string& target_path = "");
    void removeEdge(int from_id, int to_id, EdgeKind kind);
    void removeEdgesByNode(int node_id);

    std::vector<GraphEdge> outgoingEdges(int from_id) const;
    std::vector<GraphEdge> incomingEdges(int to_id) const;
    bool hasPath(int start_id, int target_id) const;
    void clear();

private:
    struct AdjList {
        int node_id;
        std::vector<GraphEdge> edges;
    };

    std::vector<AdjList> adj_;

    int findAdjIndex(int node_id) const;
};

#endif