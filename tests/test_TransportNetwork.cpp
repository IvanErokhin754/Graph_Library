#include <gtest/gtest.h>
#include "TransportNetwork.hpp"
#include "GraphAlgorithms.hpp"

TEST(TransportNetworkTest, AddCity) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");

    auto graph = network.BuildGraph(Criterion::Distance);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_TRUE(graph.HasVertex("A"));
    EXPECT_TRUE(graph.HasVertex("B"));
}

TEST(TransportNetworkTest, InvalidCity) {
    TransportNetwork network;

    network.AddCity("A");

    EXPECT_THROW(network.AddCity("A"), std::invalid_argument);
    EXPECT_THROW(network.AddCity(""), std::invalid_argument);
}

TEST(TransportNetworkTest, AddRoad) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");

    network.AddRoad({"A", "B", 100, 50, 200, true});

    auto graph = network.BuildGraph(Criterion::Distance);

    EXPECT_EQ(graph.EdgeCount(), 1u);
    EXPECT_TRUE(graph.HasEdge("A", "B"));
    EXPECT_TRUE(graph.HasEdge("B", "A"));
}

TEST(TransportNetworkTest, DuplicateRoad) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");

    network.AddRoad({"A", "B", 100, 50, 200, true});

    EXPECT_THROW(network.AddRoad({"A", "B", 150, 70, 300, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"B", "A", 100, 50, 200, true}), std::invalid_argument);
}

TEST(TransportNetworkTest, InvalidRoad) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");

    EXPECT_THROW(network.AddRoad({"C", "B", 100, 50, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "C", 100, 50, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "A", 100, 50, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "B", -100, 50, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "B", 0, 50, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "B", 100, 0, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "B", 100, -50, 200, true}), std::invalid_argument);
    EXPECT_THROW(network.AddRoad({"A", "B", 100, 50, -200, true}), std::invalid_argument);

    auto graph = network.BuildGraph(Criterion::Distance);

    EXPECT_EQ(graph.EdgeCount(), 0u);
}

TEST(TransportNetworkTest, ClosedRoad) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");

    network.AddRoad({"A", "B", 100, 50, 200, false});

    auto graph = network.BuildGraph(Criterion::Distance);

    EXPECT_EQ(graph.VertexCount(), 2u);
    EXPECT_EQ(graph.EdgeCount(), 0u);
    EXPECT_FALSE(graph.HasEdge("A", "B"));

    auto components = ConnectedComponents(graph);

    EXPECT_EQ(components.GetLength(), 2u);
}

TEST(TransportNetworkTest, BuildGraphCriteria) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");

    network.AddRoad({"A", "B", 100, 50, 300, true});

    auto distance_graph = network.BuildGraph(Criterion::Distance);
    auto time_graph = network.BuildGraph(Criterion::Time);
    auto cost_graph = network.BuildGraph(Criterion::Cost);

    ASSERT_EQ(distance_graph.GetNeighbours("A").GetLength(), 1u);
    ASSERT_EQ(time_graph.GetNeighbours("A").GetLength(), 1u);
    ASSERT_EQ(cost_graph.GetNeighbours("A").GetLength(), 1u);

    EXPECT_DOUBLE_EQ(distance_graph.GetNeighbours("A")[0].weight, 100);
    EXPECT_DOUBLE_EQ(time_graph.GetNeighbours("A")[0].weight, 2);
    EXPECT_DOUBLE_EQ(cost_graph.GetNeighbours("A")[0].weight, 300);
}

TEST(TransportNetworkTest, OptimalRoutes) {
    TransportNetwork network;

    network.AddCity("A");
    network.AddCity("B");
    network.AddCity("C");

    network.AddRoad({"A", "B", 100, 50, 0, true});
    network.AddRoad({"A", "C", 80, 100, 300, true});
    network.AddRoad({"C", "B", 40, 100, 200, true});

    auto distance_graph = network.BuildGraph(Criterion::Distance);
    auto time_graph = network.BuildGraph(Criterion::Time);
    auto cost_graph = network.BuildGraph(Criterion::Cost);

    std::string start = "A";
    std::string end = "B";

    auto distance_result = Dijkstra(distance_graph, start);
    auto time_result = Dijkstra(time_graph, start);
    auto cost_result = Dijkstra(cost_graph, start);

    EXPECT_DOUBLE_EQ(distance_result.distances.Get(end), 100);
    EXPECT_NEAR(time_result.distances.Get(end), 1.2, 0.000001);
    EXPECT_DOUBLE_EQ(cost_result.distances.Get(end), 0);

    auto path = RestorePath(time_result, start, end);

    ASSERT_EQ(path.GetLength(), 3u);
    EXPECT_EQ(path[0], "A");
    EXPECT_EQ(path[1], "C");
    EXPECT_EQ(path[2], "B");
}