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

void dfs_visit(const Graph& graph, int vertex_index, std::vector<bool>& visited) {
    visited[vertex_index] = true;
    std::cout << vertex_index + 1 << " ";

    for (int i = 0; i < graph.num_vertices; ++i) {
        if (graph.adj_matrix[vertex_index][i] == 1 && !visited[i]) {
            dfs_visit(graph, i, visited);
        }
    }
}

void perform_dfs(const Graph& graph) {
    if (graph.num_vertices == 0) {
        std::cout << "Graph is empty." << std::endl;
        return;
    }

    std::vector<bool> visited(graph.num_vertices, false);

    std::cout << "DFS traversal starting from vertex 1:" << std::endl;
    dfs_visit(graph, 0, visited);
    std::cout << std::endl;
}

int main() {
    std::string filename = "input.txt"; 
    Graph graph = read_graph_from_file(filename);

    if (graph.num_vertices > 0) {
        perform_dfs(graph);
    }

    return 0;
}