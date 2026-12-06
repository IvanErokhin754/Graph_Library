#include <gtest/gtest.h>
#include "Graph.hpp"
#include "GraphAlgorithms.hpp"
#include "HashTable.hpp"

#include <memory>
#include <functional>

static size_t CCHash(const int& key) {
    return std::hash<int>{}(key);
}

TEST(ConnectedComponentsTest, ConnectedGraph) {
    auto dictionary =
        std::make_unique<HashTable<int, Vertex<int, int>>>(4, CCHash);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    graph.AddEdge(0, 1, 1);
    graph.AddEdge(1, 2, 1);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 1u);
    EXPECT_EQ(result[0].GetLength(), 3u);
}

TEST(ConnectedComponentsTest, DisconnectedGraph) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, CCHash);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

    graph.AddEdge(0, 1, 1);
    graph.AddEdge(2, 3, 1);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 2u);
    EXPECT_EQ(result[0].GetLength(), 2u);
    EXPECT_EQ(result[1].GetLength(), 2u);
}