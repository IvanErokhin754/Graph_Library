#include <SFML/Graphics.hpp>

#include "Graph.hpp"
#include "GraphAlgorithms.hpp"
#include "MutableArraySequence.hpp"

#include <cmath>
#include <cstddef>
#include <functional>
#include <iostream>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <string>

void DrawNode(sf::RenderWindow& window, float x, float y, float radius, bool highlighted = false) {
    sf::CircleShape circle(radius);

    circle.setOrigin({radius, radius});
    circle.setPosition({x, y});
    circle.setFillColor(highlighted ? sf::Color::Green : sf::Color::White);
    circle.setOutlineColor(sf::Color::Black);
    circle.setOutlineThickness(3.f);

    window.draw(circle);
}

void DrawEdge(sf::RenderWindow& window, float x1, float y1, float x2, float y2, sf::Color color = sf::Color::Black) {
    sf::VertexArray line(sf::PrimitiveType::Lines, 2);

    line[0].position = {x1, y1};
    line[1].position = {x2, y2};
    line[0].color = color;
    line[1].color = color;

    window.draw(line);
}

void DrawText(sf::RenderWindow& window, const sf::Font& font, float x, float y, const std::string& value, unsigned int characterSize = 24, sf::Color color = sf::Color::Black, bool background = false) {
    sf::Text text(font, value, characterSize);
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

const int INF = std::numeric_limits<int>::max();

struct Relaxation {
    size_t from;
    size_t to;
    int distance;
    size_t iteration;
};

size_t HashInt(const int& key) {
    return std::hash<int>{}(key);
}

void FillDefaultGraph(Graph<int, int>& graph) {
    for (int i = 0; i < 7; i++)
        graph.AddVertex(i);

    graph.AddEdge(0, 1, 4);
    graph.AddEdge(0, 2, 2);
    graph.AddEdge(1, 2, 1);
    graph.AddEdge(1, 3, 5);
    graph.AddEdge(2, 4, 10);
    graph.AddEdge(3, 4, 2);
    graph.AddEdge(3, 5, 6);
    graph.AddEdge(4, 5, 3);
}

void InputGraph(Graph<int, int>& graph) {
    int n, m;

    std::cout << "Enter number of vertices (1-20): ";
    if (!(std::cin >> n) || n < 1 || n > 20)
        throw std::invalid_argument("Invalid number of vertices");

    std::cout << "Enter number of edges: ";
    if (!(std::cin >> m) || m < 0 || m > n * (n - 1) / 2)
        throw std::invalid_argument("Invalid number of edges");

    for (int i = 0; i < n; i++)
        graph.AddVertex(i);

    std::cout << "Enter edges (from to weight):\n";
    for (int i = 0; i < m;) {
        int from, to, weight;

        if (!(std::cin >> from >> to >> weight))
            throw std::invalid_argument("Invalid input");

        try {
            graph.AddEdge(from, to, weight);
            i++;
        }
        catch (const std::exception& e) {
            std::cout << e.what() << "\nEnter edge again: ";
        }
    }
}

MutableArraySequence<Relaxation> BuildTrace(const Graph<int, int>& graph, size_t start, bool dijkstra) {
    MutableArraySequence<Relaxation> steps;
    MutableArraySequence<int> distances;
    size_t n = graph.VertexCount();

    distances.Resize(n);
    for (size_t i = 0; i < n; i++)
        distances[i] = INF;
    distances[start] = 0;

    if (dijkstra) {
        MinHeap<QueueEntry<int>> queue;
        queue.Push({start, 0});
        size_t iteration = 0;

        while (!queue.IsEmpty()) {
            auto current = queue.Top();
            queue.Pop();

            if (current.distance > distances[current.vertex])
                continue;

            iteration++;
            const auto& neighbours = graph.GetNeighbours(current.vertex);

            for (size_t i = 0; i < neighbours.GetLength(); i++) {
                size_t to = neighbours[i].to;
                int weight = neighbours[i].weight;

                if (weight > INF - current.distance)
                    continue;

                int candidate = current.distance + weight;
                if (candidate < distances[to]) {
                    distances[to] = candidate;
                    steps.Append({current.vertex, to, candidate, iteration});
                    queue.Push({to, candidate});
                }
            }
        }
    }
    else {
        for (size_t iteration = 1; iteration < n; iteration++) {
            bool changed = false;

            for (size_t vertex = 0; vertex < n; vertex++) {
                if (distances[vertex] == INF)
                    continue;

                const auto& neighbours = graph.GetNeighbours(vertex);
                for (size_t i = 0; i < neighbours.GetLength(); i++) {
                    size_t to = neighbours[i].to;
                    int weight = neighbours[i].weight;

                    if (weight > INF - distances[vertex])
                        continue;

                    int candidate = distances[vertex] + weight;
                    if (candidate < distances[to]) {
                        distances[to] = candidate;
                        steps.Append({vertex, to, candidate, iteration});
                        changed = true;
                    }
                }
            }

            if (!changed)
                break;
        }
    }

    return steps;
}

bool IsHighlightedVertex(size_t vertex, const MutableArraySequence<size_t>& path, size_t visible) {
    for (size_t i = 0; i < visible; i++) {
        if (path[i] == vertex)
            return true;
    }

    return false;
}

bool IsHighlightedEdge(size_t from, size_t to, const MutableArraySequence<size_t>& path, size_t visible) {
    for (size_t i = 1; i < visible; i++) {
        if ((path[i - 1] == from && path[i] == to) || (path[i - 1] == to && path[i] == from))
            return true;
    }

    return false;
}

void DrawGraph(sf::RenderWindow& window, const sf::Font& font, const Graph<int, int>& graph, const MutableArraySequence<sf::Vector2f>& positions, const MutableArraySequence<size_t>& path, size_t visible, const MutableArraySequence<int>& distances, bool running, size_t start, size_t finish, const Relaxation* active) {
    size_t n = graph.VertexCount();
    const sf::Color blue(40, 100, 220);
    const sf::Color orange(230, 120, 20);
    const sf::Color green(0, 155, 0);

    for (size_t i = 0; i < n; i++) {
        const auto& neighbours = graph.GetNeighbours(i);
        for (size_t j = 0; j < neighbours.GetLength(); j++) {
            size_t to = neighbours[j].to;
            if (i >= to)
                continue;

            sf::Color color = sf::Color::Black;
            if (IsHighlightedEdge(i, to, path, visible))
                color = green;
            else if (active && ((active->from == i && active->to == to) || (active->from == to && active->to == i)))
                color = orange;

            DrawEdge(window, positions[i].x, positions[i].y, positions[to].x, positions[to].y, color);
        }
    }

    for (size_t i = 0; i < n; i++) {
        const auto& neighbours = graph.GetNeighbours(i);
        for (size_t j = 0; j < neighbours.GetLength(); j++) {
            size_t to = neighbours[j].to;
            if (i >= to)
                continue;

            float x = (positions[i].x + positions[to].x) / 2.f;
            float y = (positions[i].y + positions[to].y) / 2.f;
            DrawText(window, font, x, y, std::to_string(neighbours[j].weight), 17, sf::Color::Black, true);
        }
    }

    float nodeRadius = n > 12 ? 17.f : 25.f;
    for (size_t i = 0; i < n; i++) {
        DrawNode(window, positions[i].x, positions[i].y, nodeRadius, IsHighlightedVertex(i, path, visible));
        DrawText(window, font, positions[i].x, positions[i].y, std::to_string(graph.GetVertexName(i)), 20);

        if (running) {
            std::string distance = distances[i] == INF ? "INF" : std::to_string(distances[i]);
            DrawText(window, font, positions[i].x, positions[i].y - nodeRadius - 12.f, "d=" + distance, 15, blue, true);
        }

        if (i == start || i == finish) {
            std::string label = i == start && i == finish ? "S/F" : i == start ? "S" : "F";
            DrawText(window, font, positions[i].x, positions[i].y + nodeRadius + 10.f, label, 15, orange, true);
        }
    }
}

void ShowGraph(const Graph<int, int>& graph, bool demo) {
    size_t n = graph.VertexCount();
    size_t start = 0;
    size_t finish = demo ? 5 : n - 1;

    MutableArraySequence<sf::Vector2f> positions;
    positions.Resize(n);

    if (demo) {
        positions[0] = {135.f, 270.f};
        positions[1] = {300.f, 130.f};
        positions[2] = {300.f, 410.f};
        positions[3] = {500.f, 130.f};
        positions[4] = {500.f, 410.f};
        positions[5] = {665.f, 270.f};
        positions[6] = {720.f, 100.f};
    }
    else {
        const float PI = 3.14159265358979323846f;
        for (size_t i = 0; i < n; i++) {
            float angle = 2.f * PI * static_cast<float>(i) / static_cast<float>(n) - PI / 2.f;
            positions[i] = {400.f + 215.f * std::cos(angle), 285.f + 175.f * std::sin(angle)};
        }
        if (n == 1)
            positions[0] = {400.f, 285.f};
    }

    sf::Font font;
    if (!font.openFromFile("font.ttf") && !font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf"))
        throw std::runtime_error("Cannot load font. Put font.ttf in working directory.");

    sf::RenderWindow window(sf::VideoMode({800, 650}), "Graph Visualizer", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    MutableArraySequence<Relaxation> steps;
    MutableArraySequence<size_t> path;
    MutableArraySequence<int> distances;
    distances.Resize(n);

    size_t step = 0;
    size_t visible = 0;
    int finalDistance = INF;
    bool running = false;
    bool autoplay = false;
    std::string algorithm;
    std::string message = "Choose Dijkstra (D) or Bellman-Ford (B)";
    sf::Clock timer;

    auto reset = [&]() {
        running = false;
        autoplay = false;
        step = 0;
        visible = 0;
        algorithm.clear();
        message = "Choose Dijkstra (D) or Bellman-Ford (B)";
    };

    auto begin = [&](bool dijkstra) {
        reset();
        auto result = dijkstra ? Dijkstra(graph, start) : BellmanFord(graph, start);
        path = RestorePath(result, start, finish);
        steps = BuildTrace(graph, start, dijkstra);
        finalDistance = result.distances[finish];

        for (size_t i = 0; i < n; i++)
            distances[i] = INF;
        distances[start] = 0;

        algorithm = dijkstra ? "Dijkstra" : "Bellman-Ford";
        running = true;
        message = "Initialized: d[start] = 0. Press Space.";
    };

    auto next = [&]() {
        if (!running)
            return;

        if (step < steps.GetLength()) {
            const auto& current = steps[step];
            std::string oldDistance = distances[current.to] == INF ? "INF" : std::to_string(distances[current.to]);
            distances[current.to] = current.distance;
            step++;
            message = "Relax " + std::to_string(current.from) + " -> " + std::to_string(current.to) + ": " + oldDistance + " -> " + std::to_string(current.distance);
            message += " | pass/pop " + std::to_string(current.iteration);
        }
        else if (visible < path.GetLength()) {
            visible++;
            message = "Restoring path: " + std::to_string(visible) + "/" + std::to_string(path.GetLength());
            if (visible == path.GetLength()) {
                message = "Finished. Shortest distance: " + std::to_string(finalDistance);
                autoplay = false;
            }
        }
        else {
            message = finalDistance == INF ? "No path to finish" : "Finished. Shortest distance: " + std::to_string(finalDistance);
            autoplay = false;
        }
    };

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                break;
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                using Key = sf::Keyboard::Key;
                if (key->code == Key::Escape) {
                    window.close();
                    break;
                }
                else if (key->code == Key::D)
                    begin(true);
                else if (key->code == Key::B)
                    begin(false);
                else if (key->code == Key::Space)
                    next();
                else if (key->code == Key::A && running) {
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

        const Relaxation* active = nullptr;
        if (running && step != 0 && visible == 0)
            active = &steps[step - 1];

        window.clear(sf::Color::White);
        DrawText(window, font, 400.f, 23.f, "Undirected Weighted Graph", 26);
        DrawText(window, font, 400.f, 56.f, "Start: " + std::to_string(start) + " | Finish: " + std::to_string(finish) + " | Vertices: " + std::to_string(n) + " | Edges: " + std::to_string(graph.EdgeCount()), 17);
        DrawGraph(window, font, graph, positions, path, visible, distances, running, start, finish, active);

        if (running) {
            DrawText(window, font, 400.f, 500.f, algorithm + " | Relaxations: " + std::to_string(step) + "/" + std::to_string(steps.GetLength()), 18);
        }
        DrawText(window, font, 400.f, 530.f, message, 17);

        if (visible != 0) {
            std::string text = "Path: ";
            for (size_t i = 0; i < visible; i++) {
                if (i != 0)
                    text += " -> ";
                text += std::to_string(path[i]);
            }
            DrawText(window, font, 400.f, 557.f, text, 17, sf::Color(0, 130, 0));
        }

        DrawText(window, font, 400.f, 594.f, "D: Dijkstra | B: Bellman-Ford | Space: Next | A: Auto/Pause", 16);
        DrawText(window, font, 400.f, 621.f, "S: Change start | F: Change finish | R: Reset | Esc: Exit", 16);
        window.display();
    }
}

int main(int argc, char** argv) {
    try {
        bool demo = argc < 2 || std::string(argv[1]) != "--custom";
        Graph<int, int> graph(43, HashInt);

        if (demo)
            FillDefaultGraph(graph);
        else
            InputGraph(graph);

        ShowGraph(graph, demo);
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
