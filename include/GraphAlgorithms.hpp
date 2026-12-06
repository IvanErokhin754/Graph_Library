#pragma once

#include "Graph.hpp"
#include "Queue.hpp"
#include "MinHeap.hpp"
#include "MutableArraySequence.hpp"
#include "HashTable.hpp"
#include "Hash.hpp"

template<typename K, typename W>
MutableArraySequence<K> BFS(const Graph<K, W> &graph, const K &start) {
    if (!graph.HasVertex(start))
        throw std::out_of_range("BFS() : Start vertex not found");

    MutableArraySequence<K> result;
    Queue<K> queue;
    HashTable<K, bool> visited(4, Hash);

    queue.Push(start);
    visited.Add(start, true);

    while (!queue.IsEmpty()) {
        auto vertex_key = queue.Front();
        queue.Pop();

        result.Append(vertex_key);
        
        const auto &neighbours = graph.GetNeighbours(vertex_key);
        for (UL i = 0; i < neighbours.GetLength(); i++) {
            auto neighbour_key = neighbours[i].to;
            if (!visited.ContainsKey(neighbour_key)) {
                queue.Push(neighbour_key);
                visited.Add(neighbour_key, true);
            }
        }
    }

    return result;
}

template<typename K, typename W>
void DFSVisit(const Graph<K, W> &graph, const K &vertex, MutableArraySequence<K> &result, HashTable<K, bool> &visited) {
    visited.Add(vertex, true);
    result.Append(vertex);

    const auto &neighbours = graph.GetNeighbours(vertex);

    for (size_t i = 0; i < neighbours.GetLength(); i++) {
        const auto &neighbour_key = neighbours[i].to;
        if (!visited.ContainsKey(neighbour_key))
            DFSVisit(graph, neighbour_key, result, visited);
    }
}

template<typename K, typename W>
MutableArraySequence<K> DFS(const Graph<K, W> &graph, const K &start) {
    if (!graph.HasVertex(start))
        throw std::out_of_range("DFS() : Start vertex not found");
    
    MutableArraySequence<K> result;
    HashTable<K, bool> visited(4, Hash);

    DFSVisit(graph, start, result, visited);

    return result;
}

template<typename K, typename W>
MutableArraySequence<MutableArraySequence<K>> ConnectedComponents(const Graph<K, W>& graph) {
    MutableArraySequence<MutableArraySequence<K>> result;
    HashTable<K, bool> visited(4, Hash);

    auto vertices = graph.GetVertices();

    
    for (size_t i = 0; i < vertices.GetLength(); i++) {
        if (!visited.ContainsKey(vertices[i])) {
            MutableArraySequence<K> component;

            DFSVisit(graph, vertices[i], component, visited);

            result.Append(component);
        }   
    }

    return result;
}

template<typename K, typename W>
struct ShortestPathResult {
    HashTable<K, W> distances;
    HashTable<K, K> previous;
};

template<typename K, typename W>
struct QueueEntry {
    K vertex_key;
    W distance;

    bool operator<(const QueueEntry &other) const {
        return distance < other.distance;
    }
};

template<typename K, typename W>
ShortestPathResult<K, W> Dijkstra(const Graph<K, W> &graph, const K &start) {
    if (!graph.HasVertex(start))
        throw std::invalid_argument("Dijkstra() : Start vertex is not created");

    HashTable<K, W> distances(4, Hash);
    HashTable<K, K> previous(4, Hash);

    MinHeap<QueueEntry<K, W>> queue;

    distances.Add(start, W{0});
    queue.Push({start, W{0}});

    while (!queue.IsEmpty()) {
        auto current = queue.Top();
        queue.Pop();
        if (current.distance > distances.Get(current.vertex_key))
            continue;
        
        const auto &neighbours = graph.GetNeighbours(current.vertex_key);

        for (size_t i = 0; i < neighbours.GetLength(); i++) {
            const auto &neighbour = neighbours[i];

            W new_distance = current.distance + neighbour.weight;

            if (!distances.ContainsKey(neighbour.to)) {
                distances.Add(neighbour.to, new_distance);
                previous.Add(neighbour.to, current.vertex_key);
                queue.Push({neighbour.to, new_distance});
            }

            else if (new_distance < distances.Get(neighbour.to)){
                distances.Set(neighbour.to, new_distance);
                previous.Set(neighbour.to, current.vertex_key);
                queue.Push({neighbour.to, new_distance});
            }
        }
    }

    return {distances, previous};
}

template<typename K, typename W>
ShortestPathResult<K, W> BellmanFord(const Graph<K, W> &graph, const K& start) {
    if (!graph.HasVertex(start))
        throw std::invalid_argument("Start vertex not found");

    HashTable<K, W> distances(4, Hash);
    HashTable<K, K> previous(4, Hash);

    distances.Add(start, W{0});

    auto vertices = graph.GetVertices();

    for (size_t i = 0; i < vertices.GetLength() - 1; i++) {
        bool changed = false;
        for (size_t j = 0; j < vertices.GetLength(); j++) {
            if (!distances.ContainsKey(vertices[j]))
                continue;

            const auto &neighbours = graph.GetNeighbours(vertices[j]);

            for (size_t k = 0; k < neighbours.GetLength(); k++) {
                W new_distance = distances.Get(vertices[j]) + neighbours[k].weight;

                if (!distances.ContainsKey(neighbours[k].to)) {
                    distances.Add(neighbours[k].to, new_distance);
                    previous.Add(neighbours[k].to, vertices[j]);
                    changed = true;
                }

                else if (new_distance < distances.Get(neighbours[k].to)) {
                    distances.Set(neighbours[k].to, new_distance);
                    previous.Set(neighbours[k].to, vertices[j]);
                    changed = true;
                }
            }
        }

        if (!changed)
            break;
    }

    return {distances, previous};
}

template<typename K, typename W>
MutableArraySequence<K> RestorePath(const ShortestPathResult<K, W> &result, const K& start, const K& end) {
    MutableArraySequence<K> path;

    if (!result.distances.ContainsKey(end))
        throw std::out_of_range("RestorePath() : End vertex is unreachable");
    
    if (!result.distances.ContainsKey(start))
        throw std::out_of_range("RestorePath() : Start vertex not found");

    K current = end;
    while (current != start) {
        path.Append(current);
        current = result.previous.Get(current);
    }

    path.Append(start);

    for (size_t i = 0; i < path.GetLength() / 2; i++) {
        std::swap(path[i], path[path.GetLength() - i - 1]);
    }

    return path;
}