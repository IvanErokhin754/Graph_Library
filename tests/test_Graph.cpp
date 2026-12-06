#include <gtest/gtest.h>
#include "Graph.hpp"
#include "GraphAlgorithms.hpp"
#include "HashTable.hpp"
#include "IDictionary.hpp"
#include <functional>
#include <memory>
#include <string>
#include <stdexcept>
#include <utility>

size_t HashString(const std::string& key) {
    return std::hash<std::string>{}(key);
}

size_t HashInt(const int& key) {
    return std::hash<int>{}(key);
}

TEST(GraphTest, TestEmptyGraph) {

    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    EXPECT_EQ(graph.VertexCount(), 0u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_FALSE(graph.HasVertex("A"));
}

TEST(GraphTest, TestAddVertex) {

    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");

    EXPECT_THROW(graph.AddVertex("A"), std::invalid_argument);
    EXPECT_THROW(graph.AddVertex("B"), std::invalid_argument);
    EXPECT_THROW(graph.AddVertex("C"), std::invalid_argument);

    EXPECT_TRUE(graph.HasVertex("A"));
    EXPECT_TRUE(graph.HasVertex("B"));
    EXPECT_TRUE(graph.HasVertex("C"));
    EXPECT_FALSE(graph.HasVertex("D"));


    EXPECT_EQ(graph.VertexCount(), 3u);
    EXPECT_EQ(graph.EdgeCount(), 0u);
}

TEST(GraphTest, TestAddEdge) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 5);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 1u);
    
    const auto& neighbours = graph.GetNeighbours("A");

    ASSERT_EQ(neighbours.GetLength(), 1u);

    EXPECT_EQ(neighbours[0].to, "B");
    EXPECT_EQ(neighbours[0].weight, 5);
}

TEST(GraphTest, TestEdgeSymmetry) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");
    
    graph.AddEdge("A", "B", 10);

    const auto& neighbours0 = graph.GetNeighbours("A");
    ASSERT_EQ(neighbours0.GetLength(), 1u);

    const auto& neighbours1 = graph.GetNeighbours("B");
    ASSERT_EQ(neighbours1.GetLength(), 1u);

    EXPECT_EQ(neighbours0[0].to, "B");
    EXPECT_EQ(neighbours0[0].weight, 10);

    EXPECT_EQ(neighbours1[0].to, "A");
    EXPECT_EQ(neighbours1[0].weight, 10);
}

TEST(GraphTest, TestHasEdge) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");

    graph.AddEdge("A", "B", 5);
    graph.AddEdge("A", "C", 5);

    EXPECT_TRUE(graph.HasEdge("A", "B"));
    EXPECT_TRUE(graph.HasEdge("B", "A"));

    EXPECT_TRUE(graph.HasEdge("A", "C"));
    EXPECT_TRUE(graph.HasEdge("C", "A"));

    EXPECT_FALSE(graph.HasEdge("B", "C"));
    EXPECT_FALSE(graph.HasEdge("C", "B"));

    EXPECT_FALSE(graph.HasEdge("A", "A"));
}

TEST(GraphTest, TestIsolatedVertex) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");

    graph.AddEdge("A", "B", 5);

    EXPECT_FALSE(graph.HasEdge("B", "C"));
    EXPECT_FALSE(graph.HasEdge("C", "B"));
    EXPECT_FALSE(graph.HasEdge("A", "C"));
    EXPECT_FALSE(graph.HasEdge("C", "A"));

    const auto& neighbours = graph.GetNeighbours("C");

    EXPECT_EQ(neighbours.GetLength(), 0u);
}

TEST(GraphTest, TestZeroWeight) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 0);

    EXPECT_TRUE(graph.HasEdge("A", "B"));

    const auto& neighbours = graph.GetNeighbours("A");

    ASSERT_EQ(neighbours.GetLength(), 1u);
    EXPECT_EQ(neighbours[0].to, "B");
    EXPECT_EQ(neighbours[0].weight, 0);
}

TEST(GraphTest, TestDuplicateEdge) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 5);

    EXPECT_THROW(graph.AddEdge("A", "B", 10), std::invalid_argument);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 1u);

    const auto& neighbours = graph.GetNeighbours("A");

    ASSERT_EQ(neighbours.GetLength(), 1u);
    EXPECT_EQ(neighbours[0].weight, 5);
}

TEST(GraphTest, TestReverseDuplicateEdge) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 5);

    EXPECT_THROW(graph.AddEdge("B", "A", 10), std::invalid_argument);

    EXPECT_EQ(graph.EdgeCount(), 1u);

    const auto& neighbours0 = graph.GetNeighbours("A");
    const auto& neighbours1 = graph.GetNeighbours("B");

    ASSERT_EQ(neighbours0.GetLength(), 1u);
    ASSERT_EQ(neighbours1.GetLength(), 1u);

    EXPECT_EQ(neighbours0[0].weight, 5);
    EXPECT_EQ(neighbours1[0].weight, 5);
}

TEST(GraphTest, TestSelfLoop) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");

    EXPECT_THROW(graph.AddEdge("A", "A", 5), std::invalid_argument);

    EXPECT_EQ(graph.VertexCount(), 1u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_EQ(graph.GetNeighbours("A").GetLength(), 0u);
    EXPECT_FALSE(graph.HasEdge("A", "A"));
}

TEST(GraphTest, TestNegativeWeight) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");

    EXPECT_THROW(graph.AddEdge("A", "B", -5), std::invalid_argument);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_FALSE(graph.HasEdge("A", "B"));
    EXPECT_EQ(graph.GetNeighbours("A").GetLength(), 0u);
    EXPECT_EQ(graph.GetNeighbours("B").GetLength(), 0u);
}

TEST(GraphTest, TestInvalidVertex) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");

    EXPECT_THROW(graph.AddEdge("A", "B", 5), std::invalid_argument);

    EXPECT_THROW(graph.AddEdge("B", "A", 5), std::invalid_argument);

    EXPECT_EQ(graph.VertexCount(), 1u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_FALSE(graph.HasVertex("B"));
    EXPECT_EQ(graph.GetNeighbours("A").GetLength(), 0u);
}

TEST(GraphTest, TestHasEdgeDifferentDegrees) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");
    graph.AddVertex("D");
    graph.AddVertex("E");

    graph.AddEdge("A", "B", 1);
    graph.AddEdge("A", "C", 2);
    graph.AddEdge("A", "D", 3);
    graph.AddEdge("A", "E", 4);

    EXPECT_TRUE(graph.HasEdge("A", "B"));
    EXPECT_TRUE(graph.HasEdge("B", "A"));

    EXPECT_TRUE(graph.HasEdge("A", "E"));
    EXPECT_TRUE(graph.HasEdge("E", "A"));

    EXPECT_FALSE(graph.HasEdge("C", "D"));
    EXPECT_FALSE(graph.HasEdge("D", "C"));

    EXPECT_EQ(graph.VertexCount(), 5u);
    EXPECT_EQ(graph.EdgeCount(), 4u);

    EXPECT_EQ(graph.GetNeighbours("A").GetLength(), 4u);
}

TEST(GraphTest, TestLargeGraph) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    const size_t N = 1000;

    for (size_t i = 0; i < N; i++) {
        graph.AddVertex(std::to_string(i));

        if (i > 0) {
            graph.AddEdge(std::to_string(i - 1), std::to_string(i), 5);
        }
    }

    ASSERT_EQ(graph.VertexCount(), N);
    ASSERT_EQ(graph.EdgeCount(), N - 1);

    for (size_t i = 0; i < N; i++) {
        EXPECT_TRUE(graph.HasVertex(std::to_string(i)));

        const auto& neighbours = graph.GetNeighbours(std::to_string(i));

        if (i == 0) {
            ASSERT_EQ(neighbours.GetLength(), 1u);

            EXPECT_EQ(neighbours[0].to, "1");
            EXPECT_EQ(neighbours[0].weight, 5);
        }
        else if (i == N - 1) {
            ASSERT_EQ(neighbours.GetLength(), 1u);

            EXPECT_EQ(neighbours[0].to, std::to_string(N - 2));
            EXPECT_EQ(neighbours[0].weight, 5);
        }
        else {
            ASSERT_EQ(neighbours.GetLength(), 2u);

            EXPECT_EQ(neighbours[0].to, std::to_string(i - 1));
            EXPECT_EQ(neighbours[1].to, std::to_string(i + 1));

            EXPECT_EQ(neighbours[0].weight, 5);
            EXPECT_EQ(neighbours[1].weight, 5);
        }
    }

    for (size_t i = 1; i < N; i++) {
        EXPECT_TRUE(graph.HasEdge(std::to_string(i - 1), std::to_string(i)));

        EXPECT_TRUE(graph.HasEdge(std::to_string(i), std::to_string(i - 1)));
    }
}

TEST(GraphTest, TestNullDictionary) {
    using StringGraph = Graph<std::string, int>;

    EXPECT_THROW(StringGraph{nullptr}, std::invalid_argument);
}

TEST(GraphTest, TestNonEmptyDictionary) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(100, HashString);
    dictionary->Add("A", Vertex<std::string, int>{});

    using StringGraph = Graph<std::string, int>;

    EXPECT_THROW(StringGraph{std::move(dictionary)}, std::invalid_argument);
}

TEST(GraphTest, TestGetVerticesEmpty) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(4, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    EXPECT_EQ(graph.GetVertices().GetLength(), 0u);
}

TEST(GraphTest, TestGetVertices) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(4, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("Moscow");
    graph.AddVertex("Tver");
    graph.AddVertex("Stavropol");
    graph.AddVertex("Kazan");
    graph.AddEdge("Moscow", "Tver", 180);

    auto keys = graph.GetVertices();

    ASSERT_EQ(keys.GetLength(), 4u);

    size_t moscow = 0, tver = 0, stavropol = 0, kazan = 0;

    for (size_t i = 0; i < keys.GetLength(); i++) {
        if (keys[i] == "Moscow")
            moscow++;
        else if (keys[i] == "Tver")
            tver++;
        else if (keys[i] == "Stavropol")
            stavropol++;
        else if (keys[i] == "Kazan")
            kazan++;
        else
            ADD_FAILURE() << "Unexpected vertex key: " << keys[i];
    }

    EXPECT_EQ(moscow, 1u);
    EXPECT_EQ(tver, 1u);
    EXPECT_EQ(stavropol, 1u);
    EXPECT_EQ(kazan, 1u);
}

TEST(GraphTest, TestMissingVertexQueries) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(4, HashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("A");

    EXPECT_FALSE(graph.HasEdge("A", "B"));
    EXPECT_FALSE(graph.HasEdge("B", "A"));
    EXPECT_FALSE(graph.HasEdge("B", "C"));

    EXPECT_THROW(graph.GetNeighbours("B"), std::out_of_range);
}

TEST(GraphTest, TestNonSequentialIntegerKeys) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, double>>>(4, HashInt);
    Graph<int, double> graph(std::move(dictionary));

    graph.AddVertex(-10);
    graph.AddVertex(42);
    graph.AddVertex(1000);

    graph.AddEdge(-10, 1000, 2.5);

    EXPECT_EQ(graph.VertexCount(), 3u);
    EXPECT_EQ(graph.EdgeCount(), 1u);
    EXPECT_TRUE(graph.HasEdge(-10, 1000));
    EXPECT_TRUE(graph.HasEdge(1000, -10));
    EXPECT_FALSE(graph.HasEdge(-10, 42));

    const auto& first = graph.GetNeighbours(-10);
    const auto& second = graph.GetNeighbours(1000);

    ASSERT_EQ(first.GetLength(), 1u);
    ASSERT_EQ(second.GetLength(), 1u);

    EXPECT_EQ(first[0].to, 1000);
    EXPECT_DOUBLE_EQ(first[0].weight, 2.5);
    EXPECT_EQ(second[0].to, -10);
    EXPECT_DOUBLE_EQ(second[0].weight, 2.5);
    EXPECT_EQ(graph.GetNeighbours(42).GetLength(), 0u);
}

static size_t BFSHashInt(const int& key) {
    return std::hash<int>{}(key);
}

static size_t BFSHashString(const std::string& key) {
    return std::hash<std::string>{}(key);
}

TEST(BFSTest, TestBFSClassic) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 6; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 3);
    graph.AddEdge(0, 2, 3);
    graph.AddEdge(1, 3, 3);
    graph.AddEdge(1, 4, 3);
    graph.AddEdge(2, 5, 3);

    auto result = BFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 6u);

    for (int i = 0; i < 6; i++)
        EXPECT_EQ(result[i], i);
}

TEST(BFSTest, TestBFSCycle) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 5; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(2, 3, 0);
    graph.AddEdge(3, 0, 0);

    auto result = BFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 4u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 3);
    EXPECT_EQ(result[3], 2);
}

TEST(BFSTest, TestBFSDisconnected) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 5; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(3, 4, 0);

    auto result = BFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 3u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
}

TEST(BFSTest, TestBFSIsolated) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 3; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);

    auto result = BFS(graph, 2);

    ASSERT_EQ(result.GetLength(), 1u);
    EXPECT_EQ(result[0], 2);
}

TEST(BFSTest, TestBFSSingleVertex) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    auto result = BFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 1u);
    EXPECT_EQ(result[0], 0);
}

TEST(BFSTest, TestBFSEmptyGraph) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    EXPECT_THROW(BFS(graph, 0), std::out_of_range);
}

TEST(BFSTest, TestBFSInvalidStart) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    EXPECT_THROW(BFS(graph, 3), std::out_of_range);
}

TEST(BFSTest, TestBFSAnotherStart) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, BFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 4; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(2, 3, 0);

    auto result = BFS(graph, 3);

    ASSERT_EQ(result.GetLength(), 4u);

    EXPECT_EQ(result[0], 3);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 1);
    EXPECT_EQ(result[3], 0);
}

TEST(BFSTest, TestBFSStringKeys) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(4, BFSHashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("Moscow");
    graph.AddVertex("Tver");
    graph.AddVertex("Kazan");
    graph.AddVertex("Stavropol");
    graph.AddVertex("Sochi");

    graph.AddEdge("Moscow", "Tver", 180);
    graph.AddEdge("Moscow", "Kazan", 800);
    graph.AddEdge("Tver", "Stavropol", 1500);
    graph.AddEdge("Kazan", "Stavropol", 1300);

    auto result = BFS(graph, std::string("Moscow"));

    ASSERT_EQ(result.GetLength(), 4u);

    EXPECT_EQ(result[0], "Moscow");
    EXPECT_EQ(result[1], "Tver");
    EXPECT_EQ(result[2], "Kazan");
    EXPECT_EQ(result[3], "Stavropol");
}

#include <gtest/gtest.h>
#include "Graph.hpp"
#include "HashTable.hpp"
#include "GraphAlgorithms.hpp"

#include <memory>
#include <functional>
#include <string>
#include <stdexcept>

static size_t DFSHashInt(const int& key) {
    return std::hash<int>{}(key);
}

static size_t DFSHashString(const std::string& key) {
    return std::hash<std::string>{}(key);
}

TEST(DFSTest, TestDFSClassic) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 6; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 3);
    graph.AddEdge(0, 2, 3);
    graph.AddEdge(1, 3, 3);
    graph.AddEdge(1, 4, 3);
    graph.AddEdge(2, 5, 3);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 6u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 3);
    EXPECT_EQ(result[3], 4);
    EXPECT_EQ(result[4], 2);
    EXPECT_EQ(result[5], 5);
}

TEST(DFSTest, TestDFSCycle) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 4; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(2, 3, 0);
    graph.AddEdge(3, 0, 0);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 4u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
    EXPECT_EQ(result[3], 3);
}

TEST(DFSTest, TestDFSDisconnected) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 5; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(3, 4, 0);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 3u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
}

TEST(DFSTest, TestDFSIsolated) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 3; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);

    auto result = DFS(graph, 2);

    ASSERT_EQ(result.GetLength(), 1u);
    EXPECT_EQ(result[0], 2);
}

TEST(DFSTest, TestDFSSingleVertex) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 1u);
    EXPECT_EQ(result[0], 0);
}

TEST(DFSTest, TestDFSEmptyGraph) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    EXPECT_THROW(DFS(graph, 0), std::out_of_range);
}

TEST(DFSTest, TestDFSInvalidStart) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    EXPECT_THROW(DFS(graph, 3), std::out_of_range);
}

TEST(DFSTest, TestDFSAnotherStart) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, DFSHashInt);
    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 4; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(2, 3, 0);

    auto result = DFS(graph, 3);

    ASSERT_EQ(result.GetLength(), 4u);

    EXPECT_EQ(result[0], 3);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 1);
    EXPECT_EQ(result[3], 0);
}

TEST(DFSTest, TestDFSStringKeys) {
    auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, int>>>(4, DFSHashString);
    Graph<std::string, int> graph(std::move(dictionary));

    graph.AddVertex("Moscow");
    graph.AddVertex("Tver");
    graph.AddVertex("Kazan");
    graph.AddVertex("Stavropol");
    graph.AddVertex("Sochi");

    graph.AddEdge("Moscow", "Tver", 180);
    graph.AddEdge("Moscow", "Kazan", 800);
    graph.AddEdge("Tver", "Stavropol", 1500);
    graph.AddEdge("Kazan", "Stavropol", 1300);

    auto result = DFS(graph, std::string("Moscow"));

    ASSERT_EQ(result.GetLength(), 4u);

    EXPECT_EQ(result[0], "Moscow");
    EXPECT_EQ(result[1], "Tver");
    EXPECT_EQ(result[2], "Stavropol");
    EXPECT_EQ(result[3], "Kazan");
}

TEST(DijkstraTest, ShortestPath) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

    graph.AddEdge(0, 1, 10);
    graph.AddEdge(0, 2, 2);
    graph.AddEdge(2, 1, 3);
    graph.AddEdge(1, 3, 1);
    graph.AddEdge(2, 3, 8);

    auto result = Dijkstra(graph, 0);

    EXPECT_EQ(result.distances.Get(0), 0);
    EXPECT_EQ(result.distances.Get(1), 5);
    EXPECT_EQ(result.distances.Get(2), 2);
    EXPECT_EQ(result.distances.Get(3), 6);

    EXPECT_EQ(result.previous.Get(1), 2);
    EXPECT_EQ(result.previous.Get(2), 0);
    EXPECT_EQ(result.previous.Get(3), 1);
}

TEST(DijkstraTest, DisconnectedGraph) {
    auto dictionary =
        std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    graph.AddEdge(0, 1, 5);

    auto result = Dijkstra(graph, 0);

    EXPECT_EQ(result.distances.Get(1), 5);
    EXPECT_FALSE(result.distances.ContainsKey(2));
    EXPECT_FALSE(result.previous.ContainsKey(2));
}

TEST(DijkstraTest, SingleVertex) {
    auto dictionary =
        std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    auto result = Dijkstra(graph, 0);

    EXPECT_EQ(result.distances.Get(0), 0);
    EXPECT_EQ(result.distances.GetSize(), 1u);
    EXPECT_EQ(result.previous.GetSize(), 0u);
}

TEST(DijkstraTest, InvalidStart) {
    auto dictionary =
        std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    EXPECT_THROW(Dijkstra(graph, 5), std::invalid_argument);
}

TEST(BellmanFordTest, ShortestPath) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 5; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 9);
    graph.AddEdge(0, 2, 2);
    graph.AddEdge(1, 2, 3);
    graph.AddEdge(1, 3, 4);
    graph.AddEdge(2, 4, 12);
    graph.AddEdge(3, 4, 2);

    auto result = BellmanFord(graph, 0);

    EXPECT_EQ(result.distances.Get(0), 0);
    EXPECT_EQ(result.distances.Get(1), 5);
    EXPECT_EQ(result.distances.Get(2), 2);
    EXPECT_EQ(result.distances.Get(3), 9);
    EXPECT_EQ(result.distances.Get(4), 11);

    EXPECT_EQ(result.previous.Get(1), 2);
    EXPECT_EQ(result.previous.Get(2), 0);
    EXPECT_EQ(result.previous.Get(3), 1);
    EXPECT_EQ(result.previous.Get(4), 3);

    EXPECT_FALSE(result.previous.ContainsKey(0));
}

TEST(BellmanFordTest, DisconnectedGraph) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    graph.AddEdge(0, 1, 5);

    auto result = BellmanFord(graph, 0);

    EXPECT_EQ(result.distances.Get(0), 0);
    EXPECT_EQ(result.distances.Get(1), 5);

    EXPECT_FALSE(result.distances.ContainsKey(2));
    EXPECT_FALSE(result.previous.ContainsKey(2));
}

TEST(BellmanFordTest, SingleVertex) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    auto result = BellmanFord(graph, 0);

    EXPECT_EQ(result.distances.Get(0), 0);
    EXPECT_EQ(result.distances.GetSize(), 1u);
    EXPECT_EQ(result.previous.GetSize(), 0u);
}

TEST(BellmanFordTest, InvalidStart) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    EXPECT_THROW(BellmanFord(graph, 5), std::invalid_argument);
}

TEST(RestorePathTest, DijkstraPath) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 4; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 10);
    graph.AddEdge(0, 2, 2);
    graph.AddEdge(2, 1, 3);
    graph.AddEdge(1, 3, 1);

    auto result = Dijkstra(graph, 0);
    auto path = RestorePath(result, 0, 3);

    ASSERT_EQ(path.GetLength(), 4u);

    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 2);
    EXPECT_EQ(path[2], 1);
    EXPECT_EQ(path[3], 3);
}

TEST(RestorePathTest, BellmanFordPath) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    for (int i = 0; i < 4; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 10);
    graph.AddEdge(0, 2, 2);
    graph.AddEdge(2, 1, 3);
    graph.AddEdge(1, 3, 1);

    auto result = BellmanFord(graph, 0);
    auto path = RestorePath(result, 0, 3);

    ASSERT_EQ(path.GetLength(), 4u);

    EXPECT_EQ(path[0], 0);
    EXPECT_EQ(path[1], 2);
    EXPECT_EQ(path[2], 1);
    EXPECT_EQ(path[3], 3);
}

TEST(RestorePathTest, SameStartAndEnd) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);

    auto result = Dijkstra(graph, 0);
    auto path = RestorePath(result, 0, 0);

    ASSERT_EQ(path.GetLength(), 1u);
    EXPECT_EQ(path[0], 0);
}

TEST(RestorePathTest, UnreachableVertex) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    graph.AddEdge(0, 1, 5);

    auto result = Dijkstra(graph, 0);

    EXPECT_THROW(
        RestorePath(result, 0, 2),
        std::out_of_range
    );
}

TEST(RestorePathTest, InvalidStart) {
    auto dictionary = std::make_unique<HashTable<int, Vertex<int, int>>>(4, HashInt);

    Graph<int, int> graph(std::move(dictionary));

    graph.AddVertex(0);
    graph.AddVertex(1);

    graph.AddEdge(0, 1, 5);

    auto result = Dijkstra(graph, 0);

    EXPECT_THROW(
        RestorePath(result, 5, 1),
        std::out_of_range
    );
}