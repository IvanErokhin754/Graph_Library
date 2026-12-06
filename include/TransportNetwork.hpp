#pragma once

#include <string>
#include <memory>
#include "IDictionary.hpp"
#include "HashTable.hpp"
#include "Hash.hpp"
#include "MutableArraySequence.hpp"
#include "Graph.hpp"

struct Road {
    std::string from;
    std::string to;

    double distance;
    double speed;
    double cost;

    bool is_open;
};

enum class Criterion {
    Distance,
    Time,
    Cost
};

class TransportNetwork {
private:
    HashTable<std::string, bool> cities;
    MutableArraySequence<Road> roads;    

    void AddEdgeCriterion(Graph<std::string, double> &graph, const Road &road, Criterion criterion) const {
        if (criterion == Criterion::Cost) {
            graph.AddEdge(road.from, road.to, road.cost);
        }

        if (criterion == Criterion::Distance) {
            graph.AddEdge(road.from, road.to, road.distance);
        }

        if (criterion == Criterion::Time) {
            graph.AddEdge(road.from, road.to, road.distance / road.speed);
        }
    }
public:
    TransportNetwork() : cities(4, Hash<std::string>) {}

    Graph<std::string, double> BuildGraph(Criterion criterion) const {
        auto dictionary = std::make_unique<HashTable<std::string, Vertex<std::string, double>>>(4, Hash<std::string>);
        Graph<std::string, double> graph(std::move(dictionary));

        const auto &cities_keys = cities.GetKeys();

        for (size_t i = 0; i < cities_keys.GetLength(); i++) {
            graph.AddVertex(cities_keys[i]);
        }

        for (size_t i = 0; i < roads.GetLength(); i++) {
            if (roads[i].is_open) {
                AddEdgeCriterion(graph, roads[i], criterion);
            }
        }
        return graph;
    }

    void AddCity(const std::string &city) {
        if (city.empty())
            throw std::invalid_argument("AddCity() : Empty city name");

        if (cities.ContainsKey(city))
            throw std::invalid_argument("AddCity() : city is already exists");
        
        cities.Add(city, true);
    }

    void AddRoad(const Road &road) {
        if (!cities.ContainsKey(road.from))
            throw std::invalid_argument("AddRoad() : city \"From is not created");
        if (!cities.ContainsKey(road.to))
            throw std::invalid_argument("AddRoad() : city \"To is not created");
        
        if (road.from == road.to)
            throw std::invalid_argument("AddRoad() : from equals to");
        
        if (road.cost < 0 || road.distance <= 0 || road.speed <= 0)
            throw std::invalid_argument("AddRoad() : Invalid road parameters");
        
        for (size_t i = 0; i < roads.GetLength(); i++) {
            if ((roads[i].from == road.from && roads[i].to == road.to) || (roads[i].to == road.from && roads[i].from == road.to))
                throw std::invalid_argument("AddRoad() : Duplicate roads");
        }

        roads.Append(road);
    }

};