#ifndef AC051431_6C05_4647_9B12_412BED760284
#define AC051431_6C05_4647_9B12_412BED760284
#ifndef BFBDBBFB_47D5_4AA1_BE85_BAA7A7691CA3
#define BFBDBBFB_47D5_4AA1_BE85_BAA7A7691CA3
#ifndef MUTABLE_ARRAY_SEQUENCE_HPP
#define MUTABLE_ARRAY_SEQUENCE_HPP

#include "ArraySequence.hpp"
#include <initializer_list>

template<typename T>
class MutableArraySequence : public ArraySequence<T> {
protected:
    ArraySequence<T>* CreateFromArray(const DynamicArray<T>& other) const override {
        return new MutableArraySequence<T>(other);
    }

public:
    MutableArraySequence() : ArraySequence<T>() {}
    MutableArraySequence(T* items, int count) : ArraySequence<T>(items, count) {}
    MutableArraySequence(const DynamicArray<T>& other) : ArraySequence<T>(other) {}
    MutableArraySequence(const MutableArraySequence<T>& other) : ArraySequence<T>(other) {}
    MutableArraySequence(MutableArraySequence<T>&& other) : ArraySequence<T>(std::move(other)) {}
    MutableArraySequence(std::initializer_list<T> items) : ArraySequence<T>() {
        for (const T &item : items) {
            this->AppendInternal(item);
        }
    }

    MutableArraySequence<T>& operator=(const MutableArraySequence<T>& other) {
        if (this == &other)
            return *this;

        ArraySequence<T>::operator=(other);
        return *this;
    }

    T& operator[](size_t index) {
        return this->array[index];
    }

    const T& operator[](size_t index) const {
        return this->Get(index);
    }
    
    MutableArraySequence<T>* Append(const T& value) {
        this->AppendInternal(value);
        return this;
    }

    MutableArraySequence<T>* Prepend(const T& value) {
        this->PrependInternal(value);
        return this;
    }

    MutableArraySequence<T>* InsertAt(size_t index, const T& value) {
        this->InsertAtInternal(index, value);
        return this;
    }

    MutableArraySequence<T>* Remove(size_t index) {
        this->RemoveAtInternal(index);
        return this;
    }

    Sequence<T>* Clone() const override {
        return new MutableArraySequence<T>(*this);
    }

    T* begin() {
        if (this->GetLength() == 0)
            return nullptr;

        return std::addressof(this->array[0]);
    }

    T* end() {
        if (this->GetLength() == 0)
            return nullptr;

        return begin() + this->GetLength();
    }

    const T* begin() const {
        if (this->GetLength() == 0)
            return nullptr;
        return std::addressof(this->array[0]);
    }

    const T* end() const {
        if (this->GetLength() == 0)
            return nullptr;
        return begin() + this->GetLength();
    }
};


#endif /* MUTABLE_ARRAY_SEQUENCE_HPP */


#endif /* BFBDBBFB_47D5_4AA1_BE85_BAA7A7691CA3 */


#endif /* AC051431_6C05_4647_9B12_412BED760284 */
