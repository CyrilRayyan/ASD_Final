#include "node.hpp"
#include <vector>

std::string resolveAndNormalizePath(const std::string& current_path,
                                   const std::string& raw_path) {
    std::string combined;
    if (raw_path.empty()) {
        combined = current_path;
    } else if (raw_path[0] == '/') {
        combined = raw_path;
    } else {
        if (current_path == "/") {
            combined = "/" + raw_path;
        } else {
            combined = current_path + "/" + raw_path;
        }
    }

    std::vector<std::string> segments;
    size_t i = 0;
    const size_t n = combined.size();

    while (i < n) {
        while (i < n && combined[i] == '/') {
            ++i;
        }
        if (i >= n) break;

        size_t start = i;
        while (i < n && combined[i] != '/') {
            ++i;
        }
        std::string token = combined.substr(start, i - start);

        if (token == "." || token.empty()) {
            // abaikan "."
        } else if (token == "..") {
            if (!segments.empty()) {
                segments.pop_back();
            }
        } else {
            segments.push_back(token);
        }
    }

    if (segments.empty()) {
        return "/";
    }

    std::string result;
    for (size_t idx = 0; idx < segments.size(); ++idx) {
        result += "/" + segments[idx];
    }
    return result;
}

void splitParentAndName(const std::string& normalized_path,
                        std::string& out_parent_path,
                        std::string& out_name) {
    if (normalized_path == "/") {
        out_parent_path = "/";
        out_name = "";
        return;
    }

    size_t last_slash = normalized_path.find_last_of('/');
    if (last_slash == std::string::npos || last_slash == 0) {
        out_parent_path = "/";
        out_name = normalized_path.substr(1);
    } else {
        out_parent_path = normalized_path.substr(0, last_slash);
        out_name = normalized_path.substr(last_slash + 1);
    }
}