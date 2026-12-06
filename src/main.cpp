#include <iostream>
#include <string>
#include <stdexcept>
#include "TransportNetwork.hpp"
#include "GraphAlgorithms.hpp"

std::string ReadCity() {
    std::string city;
    std::getline(std::cin >> std::ws, city);
    return city;
}

template<typename K>
void PrintSequence(const MutableArraySequence<K> &sequence) {
    for (size_t i = 0; i < sequence.GetLength(); i++) {
        std::cout << sequence[i];
        if (i + 1 < sequence.GetLength())
            std::cout << " -> ";
    }
    std::cout << std::endl;
}

void AddCity(TransportNetwork &network) {
    std::cout << "Название города: ";
    network.AddCity(ReadCity());
    std::cout << "Город добавлен\n";
}

void AddRoad(TransportNetwork &network) {
    Road road;
    int is_open;

    std::cout << "Начальный город: ";
    road.from = ReadCity();

    std::cout << "Конечный город: ";
    road.to = ReadCity();

    std::cout << "Расстояние (км): ";
    if (!(std::cin >> road.distance))
        throw std::invalid_argument("Некорректное расстояние");

    std::cout << "Скорость (км/ч): ";
    if (!(std::cin >> road.speed))
        throw std::invalid_argument("Некорректная скорость");

    std::cout << "Стоимость проезда (руб): ";
    if (!(std::cin >> road.cost))
        throw std::invalid_argument("Некорректная стоимость");

    std::cout << "Дорога открыта (1 - да, 0 - нет): ";
    if (!(std::cin >> is_open) || (is_open != 0 && is_open != 1))
        throw std::invalid_argument("Некорректное состояние дороги");

    road.is_open = is_open == 1;

    network.AddRoad(road);
    std::cout << "Дорога добавлена\n";
}

Criterion SelectCriterion() {
    int choice;

    std::cout << "1. Расстояние\n";
    std::cout << "2. Время\n";
    std::cout << "3. Стоимость\n";
    std::cout << "Выберите критерий: ";

    if (!(std::cin >> choice))
        throw std::invalid_argument("Некорректный ввод");

    switch (choice) {
        case 1:
            return Criterion::Distance;
        case 2:
            return Criterion::Time;
        case 3:
            return Criterion::Cost;
        default:
            throw std::invalid_argument("Неизвестный критерий");
    }
}

void FindPath(const TransportNetwork &network) {
    std::cout << "Начальный город: ";
    std::string start = ReadCity();

    std::cout << "Конечный город: ";
    std::string end = ReadCity();

    Criterion criterion = SelectCriterion();

    auto graph = network.BuildGraph(criterion);

    if (!graph.HasVertex(start) || !graph.HasVertex(end))
        throw std::invalid_argument("Город не найден");

    int algorithm;

    std::cout << "1. Алгоритм Дейкстры\n";
    std::cout << "2. Алгоритм Беллмана - Форда\n";
    std::cout << "Выберите алгоритм: ";

    if (!(std::cin >> algorithm) || (algorithm != 1 && algorithm != 2))
        throw std::invalid_argument("Неизвестный алгоритм");

    auto result = algorithm == 1 ? Dijkstra(graph, start) : BellmanFord(graph, start);

    if (!result.distances.ContainsKey(end)) {
        std::cout << "Маршрут не найден\n";
        return;
    }

    auto path = RestorePath(result, start, end);

    std::cout << "Маршрут: ";
    PrintSequence(path);

    if (criterion == Criterion::Distance)
        std::cout << "Расстояние: " << result.distances.Get(end) << " км\n";

    if (criterion == Criterion::Time)
        std::cout << "Время: " << result.distances.Get(end) << " ч\n";

    if (criterion == Criterion::Cost)
        std::cout << "Стоимость: " << result.distances.Get(end) << " руб\n";
}

void PrintComponents(const TransportNetwork &network) {
    auto graph = network.BuildGraph(Criterion::Distance);
    auto components = ConnectedComponents(graph);

    std::cout << "Количество компонент связности: " << components.GetLength() << std::endl;

    for (size_t i = 0; i < components.GetLength(); i++) {
        std::cout << "Компонента " << i + 1 << ": ";

        for (size_t j = 0; j < components[i].GetLength(); j++)
            std::cout << components[i][j] << ' ';

        std::cout << std::endl;
    }
}

void PrintBFS(const TransportNetwork &network) {
    std::cout << "Начальный город: ";
    std::string start = ReadCity();

    auto graph = network.BuildGraph(Criterion::Distance);
    auto result = BFS(graph, start);

    std::cout << "Порядок обхода BFS: ";
    PrintSequence(result);
}

void PrintDFS(const TransportNetwork &network) {
    std::cout << "Начальный город: ";
    std::string start = ReadCity();

    auto graph = network.BuildGraph(Criterion::Distance);
    auto result = DFS(graph, start);

    std::cout << "Порядок обхода DFS: ";
    PrintSequence(result);
}

void PrintGraph(const TransportNetwork &network) {
    auto graph = network.BuildGraph(Criterion::Distance);
    auto vertices = graph.GetVertices();

    std::cout << "Количество городов: " << graph.VertexCount() << std::endl;
    std::cout << "Количество открытых дорог: " << graph.EdgeCount() << std::endl;

    for (size_t i = 0; i < vertices.GetLength(); i++) {
        std::cout << vertices[i] << ": ";

        const auto &neighbours = graph.GetNeighbours(vertices[i]);

        for (size_t j = 0; j < neighbours.GetLength(); j++) {
            std::cout << neighbours[j].to << " (" << neighbours[j].weight << " км) ";
        }

        std::cout << std::endl;
    }
}

void PrintMenu() {
    std::cout << "\n1. Добавить город\n";
    std::cout << "2. Добавить дорогу\n";
    std::cout << "3. Найти оптимальный маршрут\n";
    std::cout << "4. Найти компоненты связности\n";
    std::cout << "5. Обход BFS\n";
    std::cout << "6. Обход DFS\n";
    std::cout << "7. Вывести граф\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите действие: ";
}

int main()
{
    TransportNetwork network;
    int choice;

    while (true) {
        PrintMenu();

        try {
            if (!(std::cin >> choice))
                throw std::invalid_argument("Некорректный ввод");

            switch (choice) {
                case 1:
                    AddCity(network);
                    break;
                case 2:
                    AddRoad(network);
                    break;
                case 3:
                    FindPath(network);
                    break;
                case 4:
                    PrintComponents(network);
                    break;
                case 5:
                    PrintBFS(network);
                    break;
                case 6:
                    PrintDFS(network);
                    break;
                case 7:
                    PrintGraph(network);
                    break;
                case 0:
                    return 0;
                default:
                    std::cout << "Неизвестная команда\n";
            }
        }

        catch (const std::exception &error) {
            if (std::cin.eof())
                return 0;

            if (std::cin.fail()) {
                std::cin.clear();
                std::string line;
                std::getline(std::cin, line);
            }

            std::cout << "Ошибка: " << error.what() << std::endl;
        }
    }

    return 0;
}