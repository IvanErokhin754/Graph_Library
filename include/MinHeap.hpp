#pragma once

#include <stdexcept>
#include "MutableArraySequence.hpp"

template<typename T>
class MinHeap{
private:
    MutableArraySequence<T> data;

    void SiftUp(size_t index) {
        while (index) {
            if (data[index] < data[(index - 1) / 2]) {
                std::swap(data[index], data[(index - 1) / 2]);
                index = (index - 1) / 2;
            }
            else
                break;
        }
    }

    void SiftDown(size_t index) {
        size_t left, right, smallest;
        while (index < data.GetLength()) {
            smallest = index;
            left = 2 * index + 1;
            right = 2 * index + 2;

            if (left < data.GetLength() && data[left] < data[smallest])
                smallest = left;
            if (right < data.GetLength() && data[right] < data[smallest])
                smallest = right;
            if (smallest == index) 
                break;
            
            std::swap(data[index], data[smallest]);
            index = smallest;
        }
    }

public:
    bool IsEmpty() const {
        return data.GetLength() == 0;
    }

    void Push(const T& value) {
        data.Append(value);
        SiftUp(data.GetLength() - 1);
    }

    void Pop() {
        if (IsEmpty())
            throw std::out_of_range("Heap is empty");

        data[0] = data[data.GetLength() - 1];

        data.Remove(data.GetLength() - 1);
        if (!IsEmpty())
            SiftDown(0);
    }

    const T& Top() const {
        if (IsEmpty())
            throw std::out_of_range("Heap is empty");
        
        return data[0];
    }

    size_t GetSize() const {
        return data.GetLength();
    }


};