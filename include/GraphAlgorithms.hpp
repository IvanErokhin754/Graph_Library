#pragma once

#include "Graph.hpp"
#include "MinHeap.hpp"
#include <limits>
#include <stdexcept>

template<typename W>
struct QueueEntry {
    size_t vertex;
    W distance;

    bool operator<(const QueueEntry& other) const {
        return distance < other.distance;
    }
};

template<typename W>
struct ShortestPathResult {
    MutableArraySequence<W> distances;
    MutableArraySequence<size_t> previous;
};
template<typename T, typename W>
void DFSVisit(const Graph<T, W>& graph, size_t vertex, MutableArraySequence<bool>& visited, MutableArraySequence<size_t>& result) {
    visited[vertex] = true;
    result.Append(vertex);

    const auto& neighbours = graph.GetNeighbours(vertex);

    for (size_t i = 0; i < neighbours.GetLength(); i++) {
        size_t temp_vertex = neighbours[i].to;
        if (!visited[temp_vertex]) {
            DFSVisit(graph, neighbours[i].to, visited, result);
        }
            
    }
}

template<typename T, typename W>
MutableArraySequence<size_t> BFS(const Graph<T, W>& graph, size_t start) {
    if (start >= graph.VertexCount())
        throw std::out_of_range("BFS(): Invalid start index");
    
    Queue<size_t> queue;

    MutableArraySequence<bool> visited;
    MutableArraySequence<size_t> result;

    visited.Resize(graph.VertexCount());

    for (size_t i = 0; i < visited.GetLength(); i++) {
        visited[i] = 0;
    }

    queue.Push(start);

    visited[start] = 1;

    while (!queue.IsEmpty()) {
        size_t vertex = queue.Front();
        queue.Pop();
        
        result.Append(vertex);

        const auto& neighbours = graph.GetNeighbours(vertex);

        for (size_t i = 0; i < neighbours.GetLength(); i++) {
            size_t neighbour = neighbours[i].to;
            if (!visited[neighbour]) {
                queue.Push(neighbour);
                visited[neighbour] = true;
            }    
        }
    }

    return result;
}

template<typename T, typename W>
MutableArraySequence<size_t> DFS(const Graph<T, W>& graph, size_t start) {
    if (start >= graph.VertexCount())
        throw std::out_of_range("DFS(): Invalid start index");
    
    MutableArraySequence<bool> visited;
    MutableArraySequence<size_t> result;

    visited.Resize(graph.VertexCount());

    for (size_t i = 0; i < visited.GetLength(); i++) {
        visited[i] = false;
    }

    DFSVisit(graph, start, visited, result);

    return result;
}

template<typename T, typename W>
MutableArraySequence<MutableArraySequence<size_t>> ConnectedComponents(const Graph<T, W>& graph) {
    MutableArraySequence<bool> visited;

    visited.Resize(graph.VertexCount());

    for (size_t i = 0; i < visited.GetLength(); i++) {
        visited[i] = false;
    }

    MutableArraySequence<MutableArraySequence<size_t>> result;

    for (size_t i = 0; i < graph.VertexCount(); i++) {
        if (!visited[i]) {
            MutableArraySequence<size_t> component;

            DFSVisit(graph, i, visited, component);

            result.Append(component);
        }
    }

    return result;
}

template<typename T, typename W>
ShortestPathResult<W> Dijkstra(const Graph<T, W>& graph, size_t start) {

    if (start >= graph.VertexCount())
        throw std::out_of_range("Dijkstra(): Invalid start index");

    const W INF = std::numeric_limits<W>::max();
    const size_t NO_VERTEX = std::numeric_limits<size_t>::max();

    ShortestPathResult<W> result;
    MinHeap<QueueEntry<W>> queue;

    result.distances.Resize(graph.VertexCount());
    result.previous.Resize(graph.VertexCount());

    for (size_t i = 0; i < graph.VertexCount(); i++) {
        result.distances[i] = INF;
        result.previous[i] = NO_VERTEX;
    }

    result.distances[start] = W{};
    queue.Push({start, W{}});

    while (!queue.IsEmpty()) {
        auto current = queue.Top();
        queue.Pop();

        size_t vertex = current.vertex;

        if (current.distance > result.distances[vertex])
            continue;

        const auto& neighbours = graph.GetNeighbours(vertex);

        for (size_t i = 0; i < neighbours.GetLength(); i++) {
            size_t neighbour = neighbours[i].to;
            W weight = neighbours[i].weight;

            if (weight > INF - current.distance)
                continue;

            W new_distance = current.distance + weight;

            if (new_distance < result.distances[neighbour]) {
                result.distances[neighbour] = new_distance;
                result.previous[neighbour] = vertex;

                queue.Push({neighbour, new_distance});
            }
        }
    }

    return result;
}

template<typename T, typename W>
ShortestPathResult<W> BellmanFord(const Graph<T, W>& graph, size_t start) {
    size_t n = graph.VertexCount();

    if (start >= n)
        throw std::out_of_range("BellmanFord(): Invalid start index");
    
    const W INF = std::numeric_limits<W>::max(); // std::numeric_limits заменить
    const size_t NO_VERTEX = std::numeric_limits<size_t>::max(); // size_t использовать 

    ShortestPathResult<W> result;

    result.distances.Resize(n);
    result.previous.Resize(n);

    for (size_t i = 0; i < n; i++) {
        result.distances[i] = INF;
        result.previous[i] = NO_VERTEX;
    }

    result.distances[start] = W{};

    for (size_t iteration = 0; iteration < n - 1; iteration++) {
        bool changed = false;
        
        for (size_t vertex = 0; vertex < n; vertex++) {
            if (result.distances[vertex] == INF)
                continue;
            
            const auto& neighbours = graph.GetNeighbours(vertex);

            for (size_t i = 0; i < neighbours.GetLength(); i++) {
                size_t neighbour = neighbours[i].to;
                W weight = neighbours[i].weight;

                if (weight > INF - result.distances[vertex])
                    continue;
                
                W new_distance = result.distances[vertex] + weight;

                if (new_distance < result.distances[neighbour]) {
                    result.distances[neighbour] = new_distance;
                    result.previous[neighbour] = vertex;

                    changed = true;
                }
            }
        }

        if (!changed)
            break;
    }

    return result;
} 

template<typename W>
MutableArraySequence<size_t> RestorePath(const ShortestPathResult<W>& result, size_t start, size_t finish) {
    size_t n = result.distances.GetLength();

    if (start >= n || finish >= n)
        throw std::out_of_range("RestorePath(): Invalid vertex index");

    const W INF = std::numeric_limits<W>::max();
    const size_t NO_VERTEX = std::numeric_limits<size_t>::max();

    MutableArraySequence<size_t> path;

    if (result.distances[finish] == INF)
        return path;
    
    size_t current = finish;

    while (current != start) {
        path.Append(current);
        current = result.previous[current];

        if (current == NO_VERTEX || current >= n)
            throw std::logic_error("RestorePath(): Invalid path");
        
        if (path.GetLength() >= n)
            throw std::logic_error("RestorePath(): Cycle in path");
    }

    path.Append(start);

    for (size_t i = 0; i < path.GetLength() / 2; i++) {
        std::swap(path[i], path[path.GetLength() - 1 - i]);
    }

    return path;
}