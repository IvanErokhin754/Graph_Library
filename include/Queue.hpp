#pragma once

#include "LinkedList.hpp"

template<typename T>
class Queue {
private:
    LinkedList<T> que;
public:
    Queue() : que() {}

    void Push(const T& element) {
        que.Append(element);
    }

    void Pop() {
        que.RemoveAt(0);
    }

    const T& Front() const {
        return que.GetFirst();
    }

    bool IsEmpty() const {
        return que.GetSize() == 0;
    }
};