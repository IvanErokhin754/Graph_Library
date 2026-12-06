#include <iostream>
#include <fstream>
#include <chrono>
#include <random>
#include <memory>
#include <stdexcept>
#include <climits>
#include "Graph.hpp"
#include "GraphAlgorithms.hpp"

Graph<int, int> GenerateGraph(size_t vertex_count, size_t edge_count, bool star = false) {
    if (vertex_count == 0 || vertex_count > INT_MAX)
        throw std::invalid_argument("GenerateGraph() : Invalid vertex count");

    unsigned long long max_edges = 1ULL * vertex_count * (vertex_count - 1) / 2;

    if (edge_count < vertex_count - 1 || edge_count > max_edges)
        throw std::invalid_argument("GenerateGraph() : Invalid edge count");

    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, Hash<int>);
    Graph<int, int> graph(std::move(dictionary));

    std::mt19937 generator(52);
    std::uniform_int_distribution<int> vertex_dist(0, static_cast<int>(vertex_count - 1));
    std::uniform_int_distribution<int> weight_dist(1, 100);

    for (size_t i = 0; i < vertex_count; i++)
        graph.AddVertex(static_cast<int>(i));

    for (size_t i = 1; i < vertex_count; i++) {
        int from = star ? 0 : static_cast<int>(i - 1);
        graph.AddEdge(from, static_cast<int>(i), weight_dist(generator));
    }

    while (graph.EdgeCount() < edge_count) {
        int from = vertex_dist(generator);
        int to = vertex_dist(generator);

        if (from == to || graph.HasEdge(from, to))
            continue;

        graph.AddEdge(from, to, weight_dist(generator));
    }

    return graph;
}

bool CompareDistances(const ShortestPathResult<int, int> &first, const ShortestPathResult<int, int> &second) {
    if (first.distances.GetSize() != second.distances.GetSize())
        return false;

    auto keys = first.distances.GetKeys();

    for (size_t i = 0; i < keys.GetLength(); i++) {
        if (!second.distances.ContainsKey(keys[i]))
            return false;

        if (first.distances.Get(keys[i]) != second.distances.Get(keys[i]))
            return false;
    }

    return true;
}

void RunBenchmark(std::ofstream &file, const std::string &experiment, size_t vertex_count, size_t edge_count, int repeats, bool star = false) {
    if (repeats <= 0)
        throw std::invalid_argument("RunBenchmark() : Invalid repeat count");

    auto graph = GenerateGraph(vertex_count, edge_count, star);

    double dijkstra_time = 0;
    double bellman_time = 0;

    auto expected = Dijkstra(graph, 0);
    auto bellman_result = BellmanFord(graph, 0);

    if (expected.distances.GetSize() != graph.VertexCount())
        throw std::logic_error("Generated graph is not connected");

    if (!CompareDistances(expected, bellman_result))
        throw std::logic_error("Algorithms returned different results");

    for (int i = 0; i < repeats; i++) {
        for (int j = 0; j < 2; j++) {
            int algorithm = (i + j) % 2;

            auto start = std::chrono::steady_clock::now();

            auto result = algorithm == 0 ? Dijkstra(graph, 0) : BellmanFord(graph, 0);

            auto end = std::chrono::steady_clock::now();

            double duration = std::chrono::duration<double, std::micro>(end - start).count();

            if (algorithm == 0)
                dijkstra_time += duration;
            else
                bellman_time += duration;

            if (!CompareDistances(expected, result))
                throw std::logic_error("Algorithms returned different results");
        }
    }

    dijkstra_time /= repeats;
    bellman_time /= repeats;

    std::cout << "Experiment: " << experiment << std::endl;
    std::cout << "Vertices: " << vertex_count << std::endl;
    std::cout << "Edges: " << edge_count << std::endl;
    std::cout << "Topology: " << (star ? "Star" : "Chain") << std::endl;
    std::cout << "Dijkstra: " << dijkstra_time << " us\n";
    std::cout << "Bellman-Ford: " << bellman_time << " us\n";
    std::cout << std::endl;

    file << experiment << ',' << (star ? "star" : "chain") << ',' << vertex_count << ',' << edge_count << ',' << repeats << ',' << dijkstra_time << ',' << bellman_time << std::endl;
}

int main()
{
    std::ofstream file("benchmark.csv");

    if (!file.is_open()) {
        std::cerr << "Cannot open benchmark.csv\n";
        return 1;
    }

    file << "experiment,topology,vertices,edges,repeats,dijkstra_us,bellman_ford_us\n";

    const int repeats = 30;

    size_t vertices[] = {100, 500, 1000, 2500, 5000, 10000};
    size_t edges[] = {999, 3000, 10000, 30000};

    for (size_t vertex_count : vertices)
        RunBenchmark(file, "Vertices", vertex_count, vertex_count * 3, repeats);

    for (size_t edge_count : edges)
        RunBenchmark(file, "Edges", 1000, edge_count, repeats);

    RunBenchmark(file, "Topology", 1000, 999, repeats, false);
    RunBenchmark(file, "Topology", 1000, 999, repeats, true);

    file.close();

    return 0;
}