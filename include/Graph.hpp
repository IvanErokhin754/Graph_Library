#pragma once

#include "MutableArraySequence.hpp"
#include "HashTable.hpp"
#include "Queue.hpp"
#include <stdexcept>
#include <string>

template<typename K, typename W> // возможно добавить key для id 
class Graph {
private:

    // using ID = unsigned long; вместо size_t
    // struct Vertex {
    // 
    //};

    // добавить vertex, произвольный тип 
    struct Edge {
        size_t to;
        W weight;
    };
    
    size_t count_edge = 0;

    MutableArraySequence<MutableArraySequence<Edge>> adjacency;
    MutableArraySequence<T> names;
    HashTable<T, size_t> ids; // IDictionary

public:
    Graph(size_t bucket_count_, size_t (*hash_func)(const T& key)) : adjacency(), names(), ids(bucket_count_, hash_func) {} // IDictionary()

    void AddVertex(const T& name) {
        if (ids.ContainsKey(name))
            throw std::invalid_argument("AddVertex() : Ids already contains that vertex");
        
        ids.Add(name, names.GetLength());
        names.Append(name);
        adjacency.Append(MutableArraySequence<Edge>{});
    }

    void AddEdge(const T& from, const T& to, const W& weight) {
        auto id_from = ids.Get(from);
        auto id_to = ids.Get(to);

        if (id_from == id_to)
            throw std::logic_error("AddEdge(): Identical vertixes");
    
        if (HasEdge(from, to)) 
            throw std::logic_error("AddEdge() : Edge already created");

        if (weight < W{})
            throw std::invalid_argument("AddAge() : Negative weigth");

        adjacency[id_from].Append(Edge{id_to, weight});
        adjacency[id_to].Append(Edge{id_from, weight});

        count_edge++;
    }
    
    bool HasEdge(const T& from, const T& to) const {
        size_t id_from = ids.Get(from);
        size_t id_to = ids.Get(to);

        const auto& list_from = adjacency[id_from];
        const auto& list_to = adjacency[id_to];

        bool use_from = list_from.GetLength() <= list_to.GetLength();

        const auto& neighbours = use_from ? list_from : list_to;
        size_t target_id = use_from ? id_to : id_from;

        for (size_t i = 0; i < neighbours.GetLength(); i++) {
            if (neighbours[i].to == target_id)
                return true;
        }

        return false;
    }

    bool HasVertex(const T& name) const {
        return ids.ContainsKey(name);
    }

    size_t GetVertexId(const T& name) const { // 
        return ids.Get(name);
    }

    const T& GetVertexName(size_t id) const { //
        return names[id];
    }

    size_t VertexCount() const {
        return names.GetLength();
    }

    const MutableArraySequence<Edge>& GetNeighbours(size_t id) const {
        return adjacency[id];
    }

    size_t EdgeCount() const {
        return count_edge;
    }
};



