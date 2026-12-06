#include <SFML/Graphics.hpp>
#include "TransportNetwork.hpp"
#include "GraphAlgorithms.hpp"
#include "MutableArraySequence.hpp"
#include <iostream>
#include <string>
#include <cmath>
#include <cstddef>
#include <sstream>
#include <iomanip>
#include <stdexcept>

struct Relaxation {
    std::string from;
    std::string to;
    double distance;
    size_t iteration;
};

std::string FormatNumber(double value) {
    std::ostringstream stream;
    stream << std::setprecision(6) << value;
    return stream.str();
}

std::string CriterionName(Criterion criterion) {
    if (criterion == Criterion::Distance)
        return "Distance";
    if (criterion == Criterion::Time)
        return "Time";
    return "Cost";
}

std::string Unit(Criterion criterion) {
    if (criterion == Criterion::Distance)
        return "km";
    if (criterion == Criterion::Time)
        return "h";
    return "RUB";
}

void DrawNode(sf::RenderWindow &window, float x, float y, float radius, bool highlighted) {
    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});
    circle.setPosition({x, y});
    circle.setFillColor(highlighted ? sf::Color(150, 225, 150) : sf::Color::White);
    circle.setOutlineColor(highlighted ? sf::Color(0, 130, 0) : sf::Color::Black);
    circle.setOutlineThickness(2.f);
    window.draw(circle);
}

void DrawEdge(sf::RenderWindow &window, sf::Vector2f from, sf::Vector2f to, sf::Color color, float thickness = 2.f) {
    float dx = to.x - from.x;
    float dy = to.y - from.y;
    sf::RectangleShape line({std::sqrt(dx * dx + dy * dy), thickness});
    line.setOrigin({0.f, thickness / 2.f});
    line.setPosition(from);
    line.setRotation(sf::radians(std::atan2(dy, dx)));
    line.setFillColor(color);
    window.draw(line);
}

void DrawText(sf::RenderWindow &window, const sf::Font &font, float x, float y, const std::string &value, unsigned int size = 20, sf::Color color = sf::Color::Black, bool background = false) {
    sf::Text text(font, sf::String::fromUtf8(value.begin(), value.end()), size);
    const auto bounds = text.getLocalBounds();
    text.setFillColor(color);
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({x, y});

    if (background) {
        sf::RectangleShape box({bounds.size.x + 8.f, bounds.size.y + 6.f});
        box.setOrigin({(bounds.size.x + 8.f) / 2.f, (bounds.size.y + 6.f) / 2.f});
        box.setPosition({x, y});
        box.setFillColor(sf::Color::White);
        window.draw(box);
    }
    window.draw(text);
}

void AddCity(TransportNetwork &network, MutableArraySequence<std::string> &cities, const std::string &city) {
    network.AddCity(city);
    cities.Append(city);
}

void AddRoad(TransportNetwork &network, MutableArraySequence<Road> &closed_roads, const Road &road) {
    if (!std::isfinite(road.distance) || !std::isfinite(road.speed) || !std::isfinite(road.cost))
        throw std::invalid_argument("Invalid road parameters");
    if (road.speed > 0 && !std::isfinite(road.distance / road.speed))
        throw std::invalid_argument("Invalid travel time");

    network.AddRoad(road);

    if (!road.is_open)
        closed_roads.Append(road);
}

void FillDefaultNetwork(TransportNetwork &network, MutableArraySequence<std::string> &cities, MutableArraySequence<Road> &closed_roads) {
    AddCity(network, cities, "Moscow");
    AddCity(network, cities, "Tula");
    AddCity(network, cities, "Tver");
    AddCity(network, cities, "Yaroslavl");
    AddCity(network, cities, "Vladimir");
    AddCity(network, cities, "Ryazan");
    AddCity(network, cities, "Kolomna");
    AddCity(network, cities, "Kashira");
    AddCity(network, cities, "Kaluga");
    AddCity(network, cities, "Obninsk");
    AddCity(network, cities, "Serpukhov");
    AddCity(network, cities, "Orel");

    AddRoad(network, closed_roads, {"Moscow", "Tver", 100, 120, 300, true});
    AddRoad(network, closed_roads, {"Moscow", "Ryazan", 65, 65, 90, true});
    AddRoad(network, closed_roads, {"Moscow", "Kaluga", 45, 45, 20, true});

    AddRoad(network, closed_roads, {"Tver", "Yaroslavl", 75, 110, 150, true});
    AddRoad(network, closed_roads, {"Yaroslavl", "Vladimir", 90, 120, 200, true});
    AddRoad(network, closed_roads, {"Vladimir", "Tula", 95, 80, 250, true});

    AddRoad(network, closed_roads, {"Ryazan", "Kolomna", 90, 75, 180, true});
    AddRoad(network, closed_roads, {"Kolomna", "Kashira", 45, 90, 100, true});
    AddRoad(network, closed_roads, {"Kashira", "Tula", 65, 75, 120, true});

    AddRoad(network, closed_roads, {"Kaluga", "Obninsk", 135, 90, 5, true});
    AddRoad(network, closed_roads, {"Obninsk", "Serpukhov", 65, 65, 10, true});
    AddRoad(network, closed_roads, {"Serpukhov", "Tula", 110, 90, 170, true});

    AddRoad(network, closed_roads, {"Tver", "Ryazan", 55, 55, 80, true});
    AddRoad(network, closed_roads, {"Yaroslavl", "Kolomna", 40, 100, 50, true});
    AddRoad(network, closed_roads, {"Vladimir", "Kashira", 80, 70, 60, true});
    AddRoad(network, closed_roads, {"Ryazan", "Kaluga", 30, 40, 10, true});
    AddRoad(network, closed_roads, {"Kolomna", "Obninsk", 20, 50, 5, true});
    AddRoad(network, closed_roads, {"Kashira", "Serpukhov", 35, 50, 10, true});

    AddRoad(network, closed_roads, {"Serpukhov", "Orel", 70, 100, 0, false});
}

void InputNetwork(TransportNetwork &network, MutableArraySequence<std::string> &cities, MutableArraySequence<Road> &closed_roads) {
    int n, m;

    std::cout << "Number of cities (1-12): ";
    if (!(std::cin >> n) || n < 1 || n > 12)
        throw std::invalid_argument("Invalid number of cities");

    for (int i = 0; i < n; i++) {
        std::string city;
        std::cout << "City " << i + 1 << ": ";
        if (!std::getline(std::cin >> std::ws, city))
            throw std::invalid_argument("Invalid city");
        AddCity(network, cities, city);
    }

    std::cout << "Number of roads: ";
    if (!(std::cin >> m) || m < 0 || m > n * (n - 1) / 2)
        throw std::invalid_argument("Invalid number of roads");

    for (int i = 0; i < m; i++) {
        Road road;
        int is_open;
        std::cout << "Road " << i + 1 << '\n';
        std::cout << "From: ";
        if (!std::getline(std::cin >> std::ws, road.from))
            throw std::invalid_argument("Invalid city");
        std::cout << "To: ";
        if (!std::getline(std::cin >> std::ws, road.to))
            throw std::invalid_argument("Invalid city");

        std::cout << "Distance, speed, cost, open (1/0): ";
        if (!(std::cin >> road.distance >> road.speed >> road.cost >> is_open) || (is_open != 0 && is_open != 1))
            throw std::invalid_argument("Invalid road parameters");

        road.is_open = is_open == 1;
        AddRoad(network, closed_roads, road);
    }
}

bool RelaxEdge(HashTable<std::string, double> &distances, const std::string &from, const Edge<std::string, double> &edge, size_t iteration, MutableArraySequence<Relaxation> &steps) {
    double new_distance = distances.Get(from) + edge.weight;

    if (!std::isfinite(new_distance))
        throw std::overflow_error("Distance overflow");

    if (!distances.ContainsKey(edge.to))
        distances.Add(edge.to, new_distance);
    else if (new_distance < distances.Get(edge.to))
        distances.Set(edge.to, new_distance);
    else
        return false;

    steps.Append({from, edge.to, new_distance, iteration});
    return true;
}

MutableArraySequence<Relaxation> BuildTrace(const Graph<std::string, double> &graph, const std::string &start, bool dijkstra) {
    MutableArraySequence<Relaxation> steps;
    HashTable<std::string, double> distances(4, Hash<std::string>);
    distances.Add(start, 0);

    if (dijkstra) {
        MinHeap<QueueEntry<std::string, double>> queue;
        queue.Push({start, 0});
        size_t iteration = 0;

        while (!queue.IsEmpty()) {
            auto current = queue.Top();
            queue.Pop();

            if (current.distance > distances.Get(current.vertex_key))
                continue;

            iteration++;
            const auto &neighbours = graph.GetNeighbours(current.vertex_key);

            for (size_t i = 0; i < neighbours.GetLength(); i++) {
                if (RelaxEdge(distances, current.vertex_key, neighbours[i], iteration, steps))
                    queue.Push({neighbours[i].to, distances.Get(neighbours[i].to)});
            }
        }
    }
    else {
        auto vertices = graph.GetVertices();

        for (size_t iteration = 1; iteration < vertices.GetLength(); iteration++) {
            bool changed = false;

            for (size_t i = 0; i < vertices.GetLength(); i++) {
                if (!distances.ContainsKey(vertices[i]))
                    continue;

                const auto &neighbours = graph.GetNeighbours(vertices[i]);

                for (size_t j = 0; j < neighbours.GetLength(); j++) {
                    if (RelaxEdge(distances, vertices[i], neighbours[j], iteration, steps))
                        changed = true;
                }
            }

            if (!changed)
                break;
        }
    }

    return steps;
}

void ClearDistances(HashTable<std::string, double> &distances) {
    auto keys = distances.GetKeys();

    for (size_t i = 0; i < keys.GetLength(); i++)
        distances.Remove(keys[i]);
}

sf::Vector2f GetPosition(const MutableArraySequence<std::string> &cities, const MutableArraySequence<sf::Vector2f> &positions, const std::string &city) {
    for (size_t i = 0; i < cities.GetLength(); i++) {
        if (cities[i] == city)
            return positions[i];
    }

    throw std::out_of_range("City position not found");
}

bool IsHighlightedVertex(const std::string &vertex, const MutableArraySequence<std::string> &path, size_t visible) {
    for (size_t i = 0; i < visible; i++) {
        if (path[i] == vertex)
            return true;
    }

    return false;
}

bool IsHighlightedEdge(const std::string &from, const std::string &to, const MutableArraySequence<std::string> &path, size_t visible) {
    for (size_t i = 1; i < visible; i++) {
        if ((path[i - 1] == from && path[i] == to) || (path[i - 1] == to && path[i] == from))
            return true;
    }

    return false;
}

void DrawClosedRoad(sf::RenderWindow &window, const sf::Font &font, sf::Vector2f from, sf::Vector2f to) {
    const sf::Color red(190, 60, 60);

    for (int i = 0; i < 12; i += 2) {
        float a = i / 12.f;
        float b = (i + 1) / 12.f;
        sf::Vector2f first = {from.x + (to.x - from.x) * a, from.y + (to.y - from.y) * a};
        sf::Vector2f second = {from.x + (to.x - from.x) * b, from.y + (to.y - from.y) * b};
        DrawEdge(window, first, second, red);
    }

    DrawText(window, font, (from.x + to.x) / 2.f, (from.y + to.y) / 2.f, "closed", 15, red, true);
}

void DrawGraph(sf::RenderWindow &window, const sf::Font &font, const Graph<std::string, double> &graph, const MutableArraySequence<std::string> &cities, const MutableArraySequence<sf::Vector2f> &positions, const MutableArraySequence<Road> &closed_roads, const MutableArraySequence<std::string> &path, size_t visible, const HashTable<std::string, double> &distances, bool running, const std::string &start, const std::string &finish, Criterion criterion, const Relaxation *active) {
    const sf::Color blue(40, 100, 220);
    const sf::Color orange(230, 120, 20);
    const sf::Color green(0, 145, 0);

    for (size_t i = 0; i < closed_roads.GetLength(); i++) {
        auto from = GetPosition(cities, positions, closed_roads[i].from);
        auto to = GetPosition(cities, positions, closed_roads[i].to);
        DrawClosedRoad(window, font, from, to);
    }

    for (size_t i = 0; i < cities.GetLength(); i++) {
        const auto &neighbours = graph.GetNeighbours(cities[i]);

        for (size_t j = 0; j < neighbours.GetLength(); j++) {
            const auto &edge = neighbours[j];
            if (cities[i] >= edge.to)
                continue;

            sf::Color color = sf::Color(110, 110, 110);
            float thickness = 2.f;

            if (IsHighlightedEdge(cities[i], edge.to, path, visible)) {
                color = green;
                thickness = 5.f;
            }
            else if (active && ((active->from == cities[i] && active->to == edge.to) || (active->from == edge.to && active->to == cities[i]))) {
                color = orange;
                thickness = 4.f;
            }

            DrawEdge(window, positions[i], GetPosition(cities, positions, edge.to), color, thickness);
        }
    }

    for (size_t i = 0; i < cities.GetLength(); i++) {
        const auto &neighbours = graph.GetNeighbours(cities[i]);

        for (size_t j = 0; j < neighbours.GetLength(); j++) {
            const auto &edge = neighbours[j];
            if (cities[i] >= edge.to)
                continue;

            auto to = GetPosition(cities, positions, edge.to);
            DrawText(window, font, (positions[i].x + to.x) / 2.f, (positions[i].y + to.y) / 2.f, FormatNumber(edge.weight) + " " + Unit(criterion), 17, sf::Color::Black, true);
        }
    }

    for (size_t i = 0; i < cities.GetLength(); i++) {
        const auto &city = cities[i];
        float x = positions[i].x;
        float y = positions[i].y;

        DrawNode(window, x, y, 22.f, IsHighlightedVertex(city, path, visible));
        DrawText(window, font, x, y + 36.f, city, 19, sf::Color::Black, true);

        if (city == start || city == finish) {
            std::string label = city == start && city == finish ? "S/F" : city == start ? "S" : "F";
            DrawText(window, font, x, y, label, 17, orange);
        }

        if (running) {
            std::string distance = distances.ContainsKey(city) ? FormatNumber(distances.Get(city)) : "INF";
            DrawText(window, font, x, y - 36.f, "d = " + distance, 16, blue, true);
        }
    }
}

void ShowGraph(const TransportNetwork &network, const MutableArraySequence<std::string> &cities, const MutableArraySequence<Road> &closed_roads, bool demo) {
    auto distance_graph = network.BuildGraph(Criterion::Distance);
    auto time_graph = network.BuildGraph(Criterion::Time);
    auto cost_graph = network.BuildGraph(Criterion::Cost);
    const Graph<std::string, double> *graph = &distance_graph;
    Criterion criterion = Criterion::Distance;

    size_t n = cities.GetLength();
    size_t start = 0;
    size_t finish = demo ? 1 : n - 1;

    MutableArraySequence<sf::Vector2f> positions;
    positions.Resize(n);

    if (demo) {
        positions[0] = {100.f, 310.f};
        positions[1] = {1000.f, 310.f};
        positions[2] = {320.f, 145.f};
        positions[3] = {550.f, 145.f};
        positions[4] = {780.f, 145.f};
        positions[5] = {320.f, 310.f};
        positions[6] = {550.f, 310.f};
        positions[7] = {780.f, 310.f};
        positions[8] = {320.f, 475.f};
        positions[9] = {550.f, 475.f};
        positions[10] = {780.f, 475.f};
        positions[11] = {1000.f, 475.f};
    }
    else {
        const float PI = 3.14159265358979323846f;
        for (size_t i = 0; i < n; i++) {
            float angle = 2.f * PI * static_cast<float>(i) / static_cast<float>(n) - PI / 2.f;
            positions[i] = {550.f + 410.f * std::cos(angle), 310.f + 175.f * std::sin(angle)};
        }

        if (n == 1)
            positions[0] = {550.f, 310.f};
    }

    sf::Font font;
    if (!font.openFromFile("font.ttf") && !font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf") && !font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        throw std::runtime_error("Cannot load font. Put font.ttf in working directory.");

    sf::RenderWindow window(sf::VideoMode({1100, 720}), "Transport Network", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    MutableArraySequence<Relaxation> steps;
    MutableArraySequence<std::string> path;
    HashTable<std::string, double> distances(4, Hash<std::string>);

    size_t step = 0;
    size_t visible = 0;
    double final_distance = 0;
    bool reachable = false;
    bool running = false;
    bool autoplay = false;
    bool finished = false;
    std::string algorithm;
    std::string message = "Choose Dijkstra (D) or Bellman-Ford (B)";
    sf::Clock timer;

    auto reset = [&]() {
        running = false;
        autoplay = false;
        finished = false;
        reachable = false;
        step = 0;
        visible = 0;
        ClearDistances(distances);
        algorithm.clear();
        message = "Choose Dijkstra (D) or Bellman-Ford (B)";
    };

    auto begin = [&](bool dijkstra) {
        reset();
        const auto &start_city = cities[start];
        const auto &finish_city = cities[finish];

        steps = BuildTrace(*graph, start_city, dijkstra);
        auto result = dijkstra ? Dijkstra(*graph, start_city) : BellmanFord(*graph, start_city);

        reachable = result.distances.ContainsKey(finish_city);

        if (reachable) {
            path = RestorePath(result, start_city, finish_city);
            final_distance = result.distances.Get(finish_city);
        }
        else
            path = MutableArraySequence<std::string>();

        distances.Add(start_city, 0);

        algorithm = dijkstra ? "Dijkstra" : "Bellman-Ford";
        running = true;
        message = "Initialized: d[start] = 0. Press Space.";
    };

    auto next = [&]() {
        if (!running || finished)
            return;

        if (step < steps.GetLength()) {
            const auto &current = steps[step];
            std::string old_distance = distances.ContainsKey(current.to) ? FormatNumber(distances.Get(current.to)) : "INF";

            if (distances.ContainsKey(current.to))
                distances.Set(current.to, current.distance);
            else
                distances.Add(current.to, current.distance);

            step++;
            message = "Relax " + current.from + " -> " + current.to + ": " + old_distance + " -> " + FormatNumber(current.distance);
            message += (algorithm == "Dijkstra" ? " | Vertex " : " | Pass ") + std::to_string(current.iteration);
        }
        else if (!reachable) {
            message = "No route to " + cities[finish];
            finished = true;
            autoplay = false;
        }
        else if (visible < path.GetLength()) {
            visible++;
            message = "Restoring path: " + std::to_string(visible) + "/" + std::to_string(path.GetLength());

            if (visible == path.GetLength()) {
                message = "Finished. " + CriterionName(criterion) + ": " + FormatNumber(final_distance) + " " + Unit(criterion);
                finished = true;
                autoplay = false;
            }
        }
    };

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }

            if (const auto *key = event->getIf<sf::Event::KeyPressed>()) {
                using Key = sf::Keyboard::Key;

                if (key->code == Key::Escape) {
                    window.close();
                    break;
                }
                else if (key->code == Key::Num1) {
                    criterion = Criterion::Distance;
                    graph = &distance_graph;
                    reset();
                }
                else if (key->code == Key::Num2) {
                    criterion = Criterion::Time;
                    graph = &time_graph;
                    reset();
                }
                else if (key->code == Key::Num3) {
                    criterion = Criterion::Cost;
                    graph = &cost_graph;
                    reset();
                }
                else if (key->code == Key::D)
                    begin(true);
                else if (key->code == Key::B)
                    begin(false);
                else if (key->code == Key::Space)
                    next();
                else if (key->code == Key::A && running && !finished) {
                    autoplay = !autoplay;
                    timer.restart();
                }
                else if (key->code == Key::R)
                    reset();
                else if (key->code == Key::S) {
                    start = (start + 1) % n;
                    reset();
                }
                else if (key->code == Key::F) {
                    finish = (finish + 1) % n;
                    reset();
                }
            }
        }

        if (!window.isOpen())
            break;

        if (autoplay && timer.getElapsedTime().asSeconds() >= 0.7f) {
            next();
            timer.restart();
        }

        const Relaxation *active = nullptr;
        if (running && step != 0 && visible == 0 && !finished)
            active = &steps[step - 1];

        window.clear(sf::Color::White);

        DrawText(window, font, 550.f, 25.f, "Transport Network", 28);
        DrawText(window, font, 550.f, 60.f, CriterionName(criterion) + " (" + Unit(criterion) + ") | Start: " + cities[start] + " | Finish: " + cities[finish], 20);
        DrawText(window, font, 550.f, 88.f, "Cities: " + std::to_string(n) + " | Open roads: " + std::to_string(graph->EdgeCount()) + (demo ? " | Fictional road data" : ""), 16);

        DrawGraph(window, font, *graph, cities, positions, closed_roads, path, visible, distances, running, cities[start], cities[finish], criterion, active);

        if (running)
            DrawText(window, font, 550.f, 545.f, algorithm + " | Relaxations: " + std::to_string(step) + "/" + std::to_string(steps.GetLength()), 19);

        DrawText(window, font, 550.f, 575.f, message, 18);

        if (visible != 0) {
            std::string text = "Path: ";
            for (size_t i = 0; i < visible; i++) {
                if (i != 0)
                    text += " -> ";
                text += path[i];
            }

            DrawText(window, font, 550.f, 605.f, text, 17, sf::Color(0, 130, 0));
        }

        DrawText(window, font, 550.f, 642.f, "1: Distance | 2: Time | 3: Cost | D: Dijkstra | B: Bellman-Ford", 18);
        DrawText(window, font, 550.f, 669.f, "Space: Next | A: Auto/Pause | S: Start | F: Finish | R: Reset | Esc: Exit", 17);
        DrawText(window, font, 550.f, 696.f, "Orange: relaxation | Green: shortest path | Red dashed: closed road", 16);

        window.display();
    }
}

int main(int argc, char **argv)
{
    try {
        bool demo = argc < 2 || std::string(argv[1]) != "--custom";
        TransportNetwork network;
        MutableArraySequence<std::string> cities;
        MutableArraySequence<Road> closed_roads;

        if (demo)
            FillDefaultNetwork(network, cities, closed_roads);
        else
            InputNetwork(network, cities, closed_roads);

        ShowGraph(network, cities, closed_roads, demo);
    }
    catch (const std::exception &error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
