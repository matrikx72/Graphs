#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <queue>
#include <limits>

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

void perform_bfs(const Graph& graph, int start_vertex_idx) {
    if (graph.num_vertices == 0) {
        std::cout << "Graph is empty." << std::endl;
        return;
    }

    if (start_vertex_idx < 0 || start_vertex_idx >= graph.num_vertices) {
        std::cerr << "Error: Invalid start vertex index. It should be between 1 and " << graph.num_vertices << "." << std::endl;
        return;
    }

    std::vector<bool> visited(graph.num_vertices, false);
    std::queue<int> q;

    visited[start_vertex_idx] = true;
    q.push(start_vertex_idx);
    std::cout << "BFS traversal starting from vertex " << start_vertex_idx + 1 << ":" << std::endl;
    std::cout << start_vertex_idx + 1 << " ";

    while (!q.empty()) {
        int current_vertex = q.front();
        q.pop();

        for (int i = 0; i < graph.num_vertices; ++i) {
            if (graph.adj_matrix[current_vertex][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
                std::cout << i + 1 << " ";
            }
        }
    }
    std::cout << std::endl;
}

int main() {
    std::string filename = "input.txt";

    Graph graph = read_graph_from_file(filename);

    if (graph.num_vertices == 0) {
        std::cerr << "Failed to read graph from file or graph is empty." << std::endl;
        return 1;
    }

    int start_vertex;
    while (true) {
        std::cout << "Enter the starting vertex index (from 1 to " << graph.num_vertices << "): ";
        std::cin >> start_vertex;

        if (std::cin.fail()) {
            std::cerr << "Invalid input. Please enter a number." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (start_vertex >= 1 && start_vertex <= graph.num_vertices) {
            perform_bfs(graph, start_vertex - 1);
            break;
        }
        else {
            std::cerr << "Invalid vertex index. Please enter a number between 1 and " << graph.num_vertices << "." << std::endl;
        }
    }

    return 0;
}