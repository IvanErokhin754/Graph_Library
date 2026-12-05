#include "GraphAlgorithms.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <functional>
#include <cstddef>

size_t HashInt(const int& key) {
    return std::hash<int>{}(key);
}

void Benchmark(const Graph<int, int>& graph, size_t start) {
    using Clock = std::chrono::steady_clock;
    using Duration = std::chrono::duration<double, std::micro>;

    const int repeats = 10;

    double dijkstra_time = 0;
    double bellman_time = 0;
    bool equal = true;

    for (int i = 0; i < repeats; i++) {
        auto begin = Clock::now();
        auto dijkstra = Dijkstra(graph, start);
        auto end = Clock::now();

        dijkstra_time += Duration(end - begin).count();

        begin = Clock::now();
        auto bellman = BellmanFord(graph, start);
        end = Clock::now();

        bellman_time += Duration(end - begin).count();

        for (size_t j = 0; j < graph.VertexCount(); j++) {
            if (dijkstra.distances[j] != bellman.distances[j])
                equal = false;
        }
    }

    dijkstra_time /= repeats;
    bellman_time /= repeats;

    std::cout << "\nVertices: " << graph.VertexCount() << '\n';
    std::cout << "Edges: " << graph.EdgeCount() << '\n';
    std::cout << "Dijkstra: " << dijkstra_time << " us\n";
    std::cout << "Bellman-Ford: " << bellman_time << " us\n";

    std::cout << "Results: "
              << (equal ? "MATCH" : "MISMATCH") << '\n';

    if (!equal)
        return;

    std::ifstream check("benchmark.csv");

    bool need_header = !check.is_open() ||
        check.peek() == std::ifstream::traits_type::eof();

    check.close();

    std::ofstream file("benchmark.csv", std::ios::app);

    if (!file)
        throw std::runtime_error("Cannot open benchmark.csv");

    if (need_header)
        file << "vertices,edges,start,dijkstra_us,bellman_ford_us\n";

    file << std::setprecision(12)
         << graph.VertexCount() << ','
         << graph.EdgeCount() << ','
         << start << ','
         << dijkstra_time << ','
         << bellman_time << '\n';

    file.close();

    if (!file)
        throw std::runtime_error("Cannot write benchmark.csv");

    std::cout << "Results saved to benchmark.csv\n";
}

int main() {
    while (true) {
        int n, m;

        std::cout << "\nEnter number of vertices (0 - exit): ";

        if (!(std::cin >> n))
            return 1;

        if (n == 0)
            return 0;

        if (n < 0) {
            std::cout << "Invalid number of vertices\n";
            continue;
        }

        std::cout << "Enter number of edges: ";

        if (!(std::cin >> m))
            return 1;

        if (m < 0 || m > 1LL * n * (n - 1) / 2) {
            std::cout << "Invalid number of edges\n";
            continue;
        }

        Graph<int, int> graph(
            static_cast<size_t>(n) * 2 + 1,
            HashInt
        );

        for (int i = 0; i < n; i++)
            graph.AddVertex(i);

        std::cout << "Enter edges (from to weight):\n";

        for (int i = 0; i < m;) {
            int from, to, weight;

            if (!(std::cin >> from >> to >> weight))
                return 1;

            try {
                graph.AddEdge(from, to, weight);
                i++;
            }
            catch (const std::exception& e) {
                std::cout << e.what() << '\n';
                std::cout << "Enter edge again: ";
            }
        }

        size_t start;

        std::cout << "Enter start vertex: ";

        if (!(std::cin >> start))
            return 1;

        try {
            Benchmark(graph, start);
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}