#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

struct Graph {
    int num_vertices;
    std::vector<std::vector<int>> adj_matrix;
};

Graph read_graph_from_file(const std::string& filename) {
    Graph graph;
    std::ifstream infile(filename);

    if (!infile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return graph;
    }

    infile >> graph.num_vertices;

    graph.adj_matrix.resize(graph.num_vertices, std::vector<int>(graph.num_vertices));
    for (int i = 0; i < graph.num_vertices; ++i) {
        for (int j = 0; j < graph.num_vertices; ++j) {
            infile >> graph.adj_matrix[i][j];
        }
    }

    infile.close();
    return graph;
}

bool has_cycle_dfs_visit(const Graph& graph, int vertex_index, std::vector<int>& visited_status) {
    visited_status[vertex_index] = 1;

    for (int i = 0; i < graph.num_vertices; ++i) {
        if (graph.adj_matrix[vertex_index][i] == 1) {
            if (visited_status[i] == 1) {
                return true;
            }
            if (visited_status[i] == 0) {
                if (has_cycle_dfs_visit(graph, i, visited_status)) {
                    return true;
                }
            }
        }
    }

    visited_status[vertex_index] = 2;
    return false;
}

bool has_cycle(const Graph& graph) {
    if (graph.num_vertices == 0) {
        return false;
    }

    std::vector<int> visited_status(graph.num_vertices, 0);

    for (int i = 0; i < graph.num_vertices; ++i) {
        if (visited_status[i] == 0) {
            if (has_cycle_dfs_visit(graph, i, visited_status)) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    std::string filename = "input.txt";

    Graph graph = read_graph_from_file(filename);

    if (graph.num_vertices > 0) {
        if (has_cycle(graph)) {
            std::cout << "The graph contains a cycle." << std::endl;
        }
        else {
            std::cout << "The graph does not contain a cycle." << std::endl;
        }
    }
    else {
        std::cerr << "Failed to read graph from file or graph is empty." << std::endl;
        return 1;
    }

    return 0;
}