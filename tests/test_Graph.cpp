#include <gtest/gtest.h>
#include "Graph.hpp"
#include "GraphAlgorithms.hpp"

size_t HashString(const std::string& key) {
    return std::hash<std::string>{}(key);
}

size_t HashInt(const int& key) {
    return static_cast<size_t>(key);
}

TEST(GraphTest, TestEmptyGraph) {
    Graph<std::string, int> graph(4, HashString);

    EXPECT_EQ(graph.VertexCount(), 0u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_FALSE(graph.HasVertex("A"));
}

TEST(GraphTest, TestAddVertex) {
    Graph<std::string, int> graph(16, HashString);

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

TEST(GraphTest, TestVertexIds) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");

    EXPECT_EQ(graph.GetVertexId("A"), 0u);
    EXPECT_EQ(graph.GetVertexId("B"), 1u);
    EXPECT_EQ(graph.GetVertexId("C"), 2u);

    EXPECT_EQ(graph.GetVertexName(0), "A");
    EXPECT_EQ(graph.GetVertexName(1), "B");
    EXPECT_EQ(graph.GetVertexName(2), "C");
}

TEST(GraphTest, TestAddEdge) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 5);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 1u);
    
    const auto& neighbours = graph.GetNeighbours(0);

    ASSERT_EQ(neighbours.GetLength(), 1u);

    EXPECT_EQ(neighbours[0].to, 1u);
    EXPECT_EQ(neighbours[0].weight, 5);
}

TEST(GraphTest, TestEdgeSymmetry) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");
    
    graph.AddEdge("A", "B", 10);

    const auto& neighbours0 = graph.GetNeighbours(0);
    ASSERT_EQ(neighbours0.GetLength(), 1u);

    const auto& neighbours1 = graph.GetNeighbours(1);
    ASSERT_EQ(neighbours1.GetLength(), 1u);

    EXPECT_EQ(neighbours0[0].to, 1u);
    EXPECT_EQ(neighbours0[0].weight, 10);

    EXPECT_EQ(neighbours1[0].to, 0u);
    EXPECT_EQ(neighbours1[0].weight, 10);
}

TEST(GraphTest, TestHasEdge) {
    Graph<std::string, int> graph(4, HashString);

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
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");

    graph.AddEdge("A", "B", 5);

    EXPECT_FALSE(graph.HasEdge("B", "C"));
    EXPECT_FALSE(graph.HasEdge("C", "B"));
    EXPECT_FALSE(graph.HasEdge("A", "C"));
    EXPECT_FALSE(graph.HasEdge("C", "A"));

    const auto& neighbours = graph.GetNeighbours(2);

    EXPECT_EQ(neighbours.GetLength(), 0u);
}

TEST(GraphTest, TestZeroWeight) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 0);

    EXPECT_TRUE(graph.HasEdge("A", "B"));

    const auto& neighbours = graph.GetNeighbours(0);

    EXPECT_EQ(neighbours[0].to, 1u);
    EXPECT_EQ(neighbours[0].weight, 0);
}

TEST(GraphTest, TestDuplicateEdge) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 5);

    EXPECT_THROW(graph.AddEdge("A", "B", 10), std::logic_error);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 1u);

    const auto& neighbours = graph.GetNeighbours(0);

    ASSERT_EQ(neighbours.GetLength(), 1u);
    EXPECT_EQ(neighbours[0].weight, 5);
}

TEST(GraphTest, TestReverseDuplicateEdge) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");

    graph.AddEdge("A", "B", 5);

    EXPECT_THROW(graph.AddEdge("B", "A", 10), std::logic_error);

    EXPECT_EQ(graph.EdgeCount(), 1u);

    const auto& neighbours0 = graph.GetNeighbours(0);
    const auto& neighbours1 = graph.GetNeighbours(1);

    ASSERT_EQ(neighbours0.GetLength(), 1u);
    ASSERT_EQ(neighbours1.GetLength(), 1u);

    EXPECT_EQ(neighbours0[0].weight, 5);
    EXPECT_EQ(neighbours1[0].weight, 5);
}

TEST(GraphTest, TestSelfLoop) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");

    EXPECT_THROW(graph.AddEdge("A", "A", 5), std::logic_error);

    EXPECT_EQ(graph.VertexCount(), 1u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_EQ(graph.GetNeighbours(0).GetLength(), 0u);
    EXPECT_FALSE(graph.HasEdge("A", "A"));
}

TEST(GraphTest, TestNegativeWeight) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");
    graph.AddVertex("B");

    EXPECT_THROW(graph.AddEdge("A", "B", -5), std::invalid_argument);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_FALSE(graph.HasEdge("A", "B"));
    EXPECT_EQ(graph.GetNeighbours(0).GetLength(), 0u);
    EXPECT_EQ(graph.GetNeighbours(1).GetLength(), 0u);
}

TEST(GraphTest, TestInvalidVertex) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");

    EXPECT_THROW(graph.AddEdge("A", "B", 5), std::out_of_range);

    EXPECT_THROW(graph.AddEdge("B", "A", 5), std::out_of_range);

    EXPECT_EQ(graph.VertexCount(), 1u);
    EXPECT_EQ(graph.EdgeCount(), 0u);

    EXPECT_FALSE(graph.HasVertex("B"));
    EXPECT_EQ(graph.GetNeighbours(0).GetLength(), 0u);
}

TEST(GraphTest, TestInvalidVertexId) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");

    EXPECT_THROW(graph.GetVertexId("B"), std::out_of_range);

    EXPECT_THROW(graph.HasEdge("A", "B"), std::out_of_range);

    EXPECT_THROW(graph.HasEdge("B", "A"), std::out_of_range);
}

TEST(GraphTest, TestInvalidIndex) {
    Graph<std::string, int> graph(4, HashString);

    graph.AddVertex("A");

    EXPECT_ANY_THROW(graph.GetVertexName(1));
    EXPECT_ANY_THROW(graph.GetNeighbours(1));
}

TEST(GraphTest, TestHasEdgeDifferentDegrees) {
    Graph<std::string, int> graph(4, HashString);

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

    EXPECT_EQ(graph.GetNeighbours(0).GetLength(), 4u);
}

TEST(GraphTest, TestLargeGraph) {
    Graph<std::string, int> graph(16, HashString);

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
        EXPECT_EQ(graph.GetVertexId(std::to_string(i)), i);
        EXPECT_EQ(graph.GetVertexName(i), std::to_string(i));

        const auto& neighbours = graph.GetNeighbours(i);

        if (i == 0) {
            ASSERT_EQ(neighbours.GetLength(), 1u);

            EXPECT_EQ(neighbours[0].to, 1u);
            EXPECT_EQ(neighbours[0].weight, 5);
        }
        else if (i == N - 1) {
            ASSERT_EQ(neighbours.GetLength(), 1u);

            EXPECT_EQ(neighbours[0].to, N - 2);
            EXPECT_EQ(neighbours[0].weight, 5);
        }
        else {
            ASSERT_EQ(neighbours.GetLength(), 2u);

            EXPECT_EQ(neighbours[0].to, i - 1);
            EXPECT_EQ(neighbours[1].to, i + 1);

            EXPECT_EQ(neighbours[0].weight, 5);
            EXPECT_EQ(neighbours[1].weight, 5);
        }
    }

    for (size_t i = 1; i < N; i++) {
        EXPECT_TRUE(graph.HasEdge(std::to_string(i - 1), std::to_string(i)));

        EXPECT_TRUE(graph.HasEdge(std::to_string(i), std::to_string(i - 1)));
    }
}

TEST(GraphTest, TestBFSClassic) {
    Graph<int, int> graph(4, HashInt);

    for (size_t i = 0; i < 6; i++) {
        graph.AddVertex(i);
    }

    graph.AddEdge(0, 1, 3);
    graph.AddEdge(0, 2, 3);
    graph.AddEdge(1, 3, 3);
    graph.AddEdge(1, 4, 3);
    graph.AddEdge(2, 5, 3);

    auto result = BFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 6u);

    for (size_t i = 0; i < 6; i++) {
        EXPECT_EQ(result[i], i);
    }
}

TEST(GraphTest, TestBFSCycle) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 5; i++) {
        graph.AddVertex(i);
    }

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

TEST(GraphTest, TestBFSDisconnected) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 5; i++) {
        graph.AddVertex(i);
    }

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(3, 4, 0);

    auto result = BFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 3);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);    
}

TEST(GraphTest, TestBFSIsolated) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 3; i++) {
        graph.AddVertex(i);
    }

    graph.AddEdge(0, 1, 0);

    auto result = BFS(graph, 2);

    ASSERT_EQ(result.GetLength(), 1u);

    EXPECT_EQ(result[0], 2);
}

TEST(GraphTest, TestBFSSingleVertex) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);

    auto result = BFS(graph, 0);
    
    ASSERT_EQ(result.GetLength(), 1u);

    EXPECT_EQ(result[0], 0);
}

TEST(GraphTest, TestBFSEmptyGraph) {
    Graph<int, int> graph(4, HashInt);

    EXPECT_THROW(BFS(graph, 0), std::out_of_range);
}

TEST(GraphTest, TestBFSInvalidStart) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    EXPECT_THROW(BFS(graph, 3), std::out_of_range);
}

TEST(GraphTest, TestBFSAnotherStart) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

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

TEST(GraphTest, TestDFSClassic) {
    Graph<int, int> graph(4, HashInt);

    for (size_t i = 0; i < 6; i++) 
        graph.AddVertex(i);
    
    graph.AddEdge(0, 1, 0);
    graph.AddEdge(0, 2, 0);
    graph.AddEdge(1, 3, 0);
    graph.AddEdge(1, 4, 0);
    graph.AddEdge(2, 5, 0);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 6u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 3);
    EXPECT_EQ(result[3], 4);
    EXPECT_EQ(result[4], 2);
    EXPECT_EQ(result[5], 5);
}

TEST(GraphTest, TestDFSCycle) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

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

TEST(GraphTest, TestDFSDisconnected) {
    Graph<int, int> graph(4, HashInt);

    for (size_t i = 0; i < 5; i++) {
        graph.AddVertex(i);
    }

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(3, 4, 0);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 3u);

    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
}

TEST(GraphTest, TestDFSIsolated) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    graph.AddEdge(0, 1, 0);

    auto result = DFS(graph, 2);

    ASSERT_EQ(result.GetLength(), 1u);

    EXPECT_EQ(result[0], 2);
}

TEST(GraphTest, TestDFSSingleVertex) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);

    auto result = DFS(graph, 0);

    ASSERT_EQ(result.GetLength(), 1u);

    EXPECT_EQ(result[0], 0);
}

TEST(GraphTest, TestDFSEmptyGraph) {
    Graph<int, int> graph(4, HashInt);

    EXPECT_THROW(DFS(graph, 0), std::out_of_range);
}

TEST(GraphTest, TestDFSInvalidStart) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);

    EXPECT_THROW(DFS(graph, 3), std::out_of_range);
}

TEST(GraphTest, TestDFSAnotherStart) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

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

TEST(GraphTest, TestComponentBasic) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);
    graph.AddVertex(4);
    graph.AddVertex(5);
    graph.AddVertex(6);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(0, 2, 0);
    graph.AddEdge(1, 3, 0);

    graph.AddEdge(4, 5, 0);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 3u);

    ASSERT_EQ(result[0].GetLength(), 4u);

    EXPECT_EQ(result[0][0], 0u);
    EXPECT_EQ(result[0][1], 1u);
    EXPECT_EQ(result[0][2], 3u);
    EXPECT_EQ(result[0][3], 2u);

    ASSERT_EQ(result[1].GetLength(), 2u);

    EXPECT_EQ(result[1][0], 4u);
    EXPECT_EQ(result[1][1], 5u);

    ASSERT_EQ(result[2].GetLength(), 1u);

    EXPECT_EQ(result[2][0], 6u);
}

TEST(GraphTest, TestComponentsConnected) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(2, 3, 0);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 1u);

    ASSERT_EQ(result[0].GetLength(), 4u);

    EXPECT_EQ(result[0][0], 0u);
    EXPECT_EQ(result[0][1], 1u);
    EXPECT_EQ(result[0][2], 2u);
    EXPECT_EQ(result[0][3], 3u);
}

TEST(GraphTest, TestComponentsIsolated) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 4u);
    
    EXPECT_EQ(result[0][0], 0u);
    EXPECT_EQ(result[1][0], 1u);
    EXPECT_EQ(result[2][0], 2u);
    EXPECT_EQ(result[3][0], 3u);
}

TEST(GraphTest, TestComponentsEmpty) {
    Graph<int, int> graph(4, HashInt);

    auto result = ConnectedComponents(graph);

    EXPECT_EQ(result.GetLength(), 0u);
}

TEST(GraphTest, TestComponentsSingle) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 1u);

    EXPECT_EQ(result[0][0], 0u);
}

TEST(GraphTest, TestComponentsCycle) {
    Graph<int, int> graph(4, HashInt);

    for (size_t i = 0; i < 5; i++) {
        graph.AddVertex(i);
    }

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);
    graph.AddEdge(2, 0, 0);
    graph.AddEdge(3, 4, 0);

    auto result = ConnectedComponents(graph);

    ASSERT_EQ(result.GetLength(), 2u);

    EXPECT_EQ(result[0][0], 0u);
    EXPECT_EQ(result[0][1], 1u);
    EXPECT_EQ(result[0][2], 2u);

    EXPECT_EQ(result[1][0], 3u);
    EXPECT_EQ(result[1][1], 4u);
}

TEST(GraphTest, TestDijkstraBasic) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 5; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 2);
    graph.AddEdge(1, 2, 3);
    graph.AddEdge(0, 2, 10);
    graph.AddEdge(0, 3, 6);
    graph.AddEdge(2, 3, 4);

    auto result = Dijkstra(graph, 0);

    ASSERT_EQ(result.distances.GetLength(), 5u);
    ASSERT_EQ(result.previous.GetLength(), 5u);

    EXPECT_EQ(result.distances[0], 0);
    EXPECT_EQ(result.distances[1], 2);
    EXPECT_EQ(result.distances[2], 5);
    EXPECT_EQ(result.distances[3], 6);
    EXPECT_EQ(result.distances[4], std::numeric_limits<int>::max());

    EXPECT_EQ(result.previous[0], std::numeric_limits<size_t>::max());
    EXPECT_EQ(result.previous[1], 0u);
    EXPECT_EQ(result.previous[2], 1u);
    EXPECT_EQ(result.previous[3], 0u);
    EXPECT_EQ(result.previous[4], std::numeric_limits<size_t>::max());
}

TEST(GraphTest, TestBellmanFordBasic) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 5; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 2);
    graph.AddEdge(1, 2, 3);
    graph.AddEdge(0, 2, 10);
    graph.AddEdge(0, 3, 6);
    graph.AddEdge(2, 3, 4);

    auto result = BellmanFord(graph, 0);

    ASSERT_EQ(result.distances.GetLength(), 5u);
    ASSERT_EQ(result.previous.GetLength(), 5u);

    EXPECT_EQ(result.distances[0], 0);
    EXPECT_EQ(result.distances[1], 2);
    EXPECT_EQ(result.distances[2], 5);
    EXPECT_EQ(result.distances[3], 6);
    EXPECT_EQ(result.distances[4],
              std::numeric_limits<int>::max());

    EXPECT_EQ(result.previous[1], 0u);
    EXPECT_EQ(result.previous[2], 1u);
    EXPECT_EQ(result.previous[3], 0u);
}

TEST(GraphTest, TestBellmanFordSingle) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);

    auto result = BellmanFord(graph, 0);

    ASSERT_EQ(result.distances.GetLength(), 1u);
    EXPECT_EQ(result.distances[0], 0);
    EXPECT_EQ(result.previous[0],
              std::numeric_limits<size_t>::max());
}

TEST(GraphTest, TestBellmanFordEmpty) {
    Graph<int, int> graph(4, HashInt);

    EXPECT_THROW(BellmanFord(graph, 0), std::out_of_range);
}

TEST(GraphTest, TestBellmanFordInvalidStart) {
    Graph<int, int> graph(4, HashInt);

    graph.AddVertex(0);

    EXPECT_THROW(BellmanFord(graph, 1), std::out_of_range);
}

TEST(GraphTest, TestBellmanFordZeroWeights) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 3; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 0);
    graph.AddEdge(1, 2, 0);

    auto result = BellmanFord(graph, 0);

    ASSERT_EQ(result.distances.GetLength(), 3u);

    EXPECT_EQ(result.distances[0], 0);
    EXPECT_EQ(result.distances[1], 0);
    EXPECT_EQ(result.distances[2], 0);
}

TEST(GraphTest, TestShortestPathsComparison) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 6; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 4);
    graph.AddEdge(0, 2, 2);
    graph.AddEdge(1, 2, 1);
    graph.AddEdge(1, 3, 5);
    graph.AddEdge(2, 3, 8);
    graph.AddEdge(2, 4, 10);
    graph.AddEdge(3, 4, 2);
    graph.AddEdge(3, 5, 6);
    graph.AddEdge(4, 5, 3);

    for (size_t start = 0; start < graph.VertexCount(); start++) {
        auto dijkstra = Dijkstra(graph, start);
        auto bellman = BellmanFord(graph, start);

        ASSERT_EQ(dijkstra.distances.GetLength(),
                  graph.VertexCount());

        ASSERT_EQ(bellman.distances.GetLength(),
                  graph.VertexCount());

        for (size_t i = 0; i < graph.VertexCount(); i++)
            EXPECT_EQ(dijkstra.distances[i], bellman.distances[i]);
    }
}

TEST(GraphTest, TestRestorePath) {
    Graph<int, int> graph(4, HashInt);

    for (int i = 0; i < 4; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 2);
    graph.AddEdge(1, 2, 3);
    graph.AddEdge(0, 2, 10);

    auto result = Dijkstra(graph, 0);
    auto path = RestorePath(result, 0, 2);

    ASSERT_EQ(path.GetLength(), 3u);

    EXPECT_EQ(path[0], 0u);
    EXPECT_EQ(path[1], 1u);
    EXPECT_EQ(path[2], 2u);

    auto unreachable = RestorePath(result, 0, 3);
    EXPECT_EQ(unreachable.GetLength(), 0u);

    auto single = RestorePath(result, 0, 0);
    ASSERT_EQ(single.GetLength(), 1u);
    EXPECT_EQ(single[0], 0u);
}