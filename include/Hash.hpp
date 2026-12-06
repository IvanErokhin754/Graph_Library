#pragma once

#include <cstddef>
#include <functional>

template<typename K>
size_t Hash(const K &key) {
    return std::hash<K>{}(key);
}
