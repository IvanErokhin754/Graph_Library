#pragma once

#include "MutableArraySequence.hpp"
#include "IDictionary.hpp"
#include <stdexcept>
#include <memory>

using UL = unsigned long;

template<typename K, typename W>
struct Edge {
    K to;
    W weight;
};

template<typename K, typename W>
struct Vertex {
    MutableArraySequence<Edge<K, W>> neighbours;
};

template<typename K, typename W> 
class Graph {
private:
    UL edge_count = 0;

    std::unique_ptr<IDictionary<K, Vertex<K,W>>> vertices;

public:
    Graph(std::unique_ptr<IDictionary<K, Vertex<K, W>>> other_vertices) {
        if (!other_vertices)
            throw std::invalid_argument("Graph() : Dictionary with other_vertices is NULL");

        if (other_vertices->GetSize() != 0)
            throw std::invalid_argument("Graph() : Other dictionary is not empty");

        vertices = std::move(other_vertices);
    } 

    bool HasEdge(const K& from, const K& to) const {
        if (!vertices->ContainsKey(from) || !vertices->ContainsKey(to))
            return false;
        
        const auto &first = vertices->Get(from).neighbours;

        for (UL i = 0; i < first.GetLength(); i++) {
            if (first[i].to == to)
                return true;
        }

        return false;
    }

    bool HasVertex(const K &key) const {
        return vertices->ContainsKey(key);
    }

    void AddVertex(const K& key) {
        if (vertices->ContainsKey(key))
            throw std::invalid_argument("AddVertex() : Vertex already exists");

        vertices->Add(key, Vertex<K, W>{});
    }

    void AddEdge(const K& from, const K& to, const W& weight) {
        if (!vertices->ContainsKey(from))
            throw std::invalid_argument("AddEdge() : First vertex is not created");
        if (!vertices->ContainsKey(to))
            throw std::invalid_argument("AddEdge() : Second vertex is not created");

        if (from == to)
            throw std::invalid_argument("AddEdge() : ");
        
        if (weight < 0)
            throw std::invalid_argument("AddEdge() : weight is negative");

        auto &first = vertices->Get(from).neighbours;
        auto &second = vertices->Get(to).neighbours;

        if (HasEdge(from, to))
            throw std::invalid_argument("AddEdge() : Edge already exists");

        first.Append({to, weight});
        second.Append({from, weight});

        edge_count++;
    }
    
    const MutableArraySequence<Edge<K, W>>& GetNeighbours(const K& key) const {
        return vertices->Get(key).neighbours;
    }


    UL VertexCount() const {
        return vertices->GetSize();
    }

    UL EdgeCount() const {
        return edge_count;
    }

    MutableArraySequence<K> GetVertices() const {
        return vertices->GetKeys();
    }
};


