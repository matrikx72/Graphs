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

void find_component_dfs(const Graph& graph, int vertex_index, int component_id, std::vector<int>& connectivity_components) {
    connectivity_components[vertex_index] = component_id;

    for (int i = 0; i < graph.num_vertices; ++i) {
        if (graph.adj_matrix[vertex_index][i] == 1 && connectivity_components[i] == -1) {
            find_component_dfs(graph, i, component_id, connectivity_components);
        }
    }
}

void find_connectivity_components(const Graph& graph) {
    if (graph.num_vertices == 0) {
        std::cout << "Graph is empty. No components." << std::endl;
        return;
    }

    std::vector<int> connectivity_components(graph.num_vertices, -1);
    int component_count = 0;

    for (int i = 0; i < graph.num_vertices; ++i) {
        if (connectivity_components[i] == -1) {
            find_component_dfs(graph, i, component_count, connectivity_components);
            component_count++;
        }
    }

    std::cout << "Number of connected components: " << component_count << std::endl;
    std::cout << "Vertex component assignments (1-based indexing for components):" << std::endl;
    for (int i = 0; i < graph.num_vertices; ++i) {
        std::cout << "Vertex " << (i + 1) << ": Component " << (connectivity_components[i] + 1) << std::endl;
    }
}

int main() {
    std::string filename = "input.txt";

    Graph graph = read_graph_from_file(filename);

    if (graph.num_vertices > 0) {
        find_connectivity_components(graph);
    }
    else {
        std::cerr << "Failed to read graph from file or graph is empty." << std::endl;
        return 1;
    }

    return 0;
}