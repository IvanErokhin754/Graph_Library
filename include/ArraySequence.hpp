#ifndef B3B3E3A2_226C_4883_9B7E_73B98A563760
#define B3B3E3A2_226C_4883_9B7E_73B98A563760
#ifndef C1F8ECA3_F027_4363_B0A4_5F7AF695EAAC
#define C1F8ECA3_F027_4363_B0A4_5F7AF695EAAC
#ifndef ARRAY_SEQUENCE_HPP
#define ARRAY_SEQUENCE_HPP

#include "Sequence.hpp"
#include "DynamicArray.hpp"
#include <iterator>
#include <stdexcept>

template <typename T>
class ArraySequence : public Sequence<T> {
protected:
    DynamicArray<T> array;

    virtual ArraySequence<T>* CreateFromArray(const DynamicArray<T>& other) const = 0;
    
    void AppendInternal(const T& value) {
        array.PushBack(value);
    }

    void PrependInternal(const T& value) {
        array.Resize(array.GetSize() + 1);

        for (size_t i = array.GetSize() - 1; i > 0; --i)
            array[i] = array[i - 1];

        array[0] = value;
    }

    void InsertAtInternal(size_t index, const T& value) {
        if (index > array.GetSize())
            throw std::out_of_range("Index out of range");

        array.Resize(array.GetSize() + 1);
        for (size_t i = array.GetSize() - 1; i > index; --i) {
            array[i] = array[i - 1];
        }
        array[index] = value;
    }

    void RemoveAtInternal(size_t index) {
        if (index >= array.GetSize())
            throw std::out_of_range("Index out of range");
        
        for (size_t i = index; i < array.GetSize() - 1; i++) {
            array[i] = array[i + 1];
        }
        array.Resize(array.GetSize() - 1);
    }

public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    class Iterator {
        private:
            const ArraySequence<T>* seq;
            size_t index;
        public:
            Iterator() : seq(nullptr), index(0) {}
            Iterator(const ArraySequence<T>* seq, size_t index) : seq(seq), index(index) {}

            const T& operator*() const {
                return seq->Get(index);
            }

            Iterator& operator++() {
                ++index;
                return *this;
            }

            bool operator!=(const Iterator& other) const {
                return index != other.index || seq != other.seq;
            }

            bool operator==(const Iterator& other) const {
                return index == other.index && seq == other.seq;
            }

            Iterator& operator--() {
                --index;
                return *this;
            }

            Iterator operator++(int) {
                Iterator temp = *this;
                ++index;
                return temp;
            }

            Iterator operator--(int) {
                Iterator temp = *this;
                --index;
                return temp;
            }

            Iterator operator+(std::ptrdiff_t n) const {
                Iterator temp = *this;
                temp.index = static_cast<std::ptrdiff_t>(index) + n;
                return temp;
            }

            Iterator operator-(std::ptrdiff_t n) const {
                Iterator temp = *this;
                temp.index = static_cast<std::ptrdiff_t>(index) - n;
                return temp;
            }

            Iterator& operator+=(std::ptrdiff_t n) {
                index = static_cast<std::ptrdiff_t>(index) + n;
                return *this;
            }

            Iterator& operator-=(std::ptrdiff_t n) {
                index = static_cast<std::ptrdiff_t>(index) - n;
                return *this;
            }

            std::ptrdiff_t operator-(const Iterator &other) const {
                if (seq != other.seq)
                    throw std::logic_error("Different Sequences");
                return static_cast<std::ptrdiff_t>(index) - static_cast<std::ptrdiff_t>(other.index);    
            }

            bool operator<(const Iterator &other) const {
                if (seq != other.seq)
                    throw std::logic_error("Iterator_operator<() : Different Sequences");
                return index < other.index;
            }

            bool operator>(const Iterator &other) const {
                return other < *this;
            }

            bool operator<=(const Iterator &other) const {
                return !(*this > other);
            }

            bool operator>=(const Iterator &other) const {
                return !(*this < other);
            }

            const T& operator[](std::ptrdiff_t n) const {
                return *(*(this) + n);
            }

            friend Iterator operator+(std::ptrdiff_t n, const Iterator &it) {
                return it + n;
            }
            
            const T* operator->() const {
                return &(**this);
            }
    };

    ArraySequence() : array() {}
    ArraySequence(T *items, int count) : array(items, count) {}
    ArraySequence(const DynamicArray<T> &other) : array(other) {}
    ArraySequence(const ArraySequence<T> &other) : array(other.array) {} 
    ArraySequence(ArraySequence<T> &&other) : array(std::move(other.array)) {}
    
    ArraySequence<T>& operator=(const ArraySequence<T>& other) {
        if (this == &other)
            return *this;
        
        array = other.array;
        return *this;
    }

    Iterator begin() const {
        return Iterator(this, 0);
    }

    Iterator end() const {
        return Iterator(this, GetLength());
    }

    const T& operator[](size_t index) const {
        return Get(index);
    }

    const T& Get(size_t index) const override {
        if (index >= array.GetSize()) 
            throw std::out_of_range("Index out of range");
        return array[index];
    }

    void Set(size_t index, const T& value) override {
        if (index >= array.GetSize())
            throw std::out_of_range("Index out of range");
        
        array[index] = value;
    }

    const T& GetFirst() const override {
        if (array.GetSize() == 0)
            throw std::out_of_range("Sequence is empty");
        return array[0];
    }
    
    const T& GetLast() const override {
        if (array.GetSize() == 0)
            throw std::out_of_range("Sequence is empty");
        return array[array.GetSize() - 1];
    }

    size_t GetLength() const override {
        return array.GetSize();
    }

    Sequence<T>* GetSubsequence(size_t start_index, size_t end_index) const override {
        if (start_index > end_index || end_index >= array.GetSize())
            throw std::out_of_range("Index out of range");
        
        size_t length= end_index - start_index + 1;
        DynamicArray<T> temp(length);
        
        for (size_t i = 0; i < length; i++) {
            temp[i] = array[start_index + i];
        }

        return CreateFromArray(temp);
    }

    bool IsEmpty() const {
        return array.GetSize() == 0;
    }

    Sequence<T>* Map(T (*func)(const T&)) const {
        DynamicArray<T> temp(this->GetLength());
        
        for (size_t i = 0; i < this->GetLength(); i++) {
            temp[i] = func(this->Get(i));
        }

        return CreateFromArray(temp);
    }

    Sequence<T>* Where(bool (*pred)(const T&)) const {
        DynamicArray<T> temp;
        
        for (size_t i = 0; i < this->GetLength(); i++) {
            if (pred(this->Get(i))) {
                temp.PushBack(this->Get(i));
            }
        }

        return CreateFromArray(temp);
    }

    Sequence<T>* Concat(const Sequence<T>& other) const override {
        DynamicArray<T> temp(this->GetLength() + other.GetLength());
        for (size_t i = 0; i < this->GetLength(); i++) {
            temp[i] = this->Get(i);
        }

        for (size_t i = 0; i < other.GetLength(); i++) {
            temp[this->GetLength() + i] = other.Get(i);
        }

        return CreateFromArray(temp);
    }

    bool operator==(const ArraySequence<T> &other) const {
        if (GetLength() != other.GetLength())
            return false;
        
        for (size_t i = 0; i < GetLength(); i++) {
            if (Get(i) != other.Get(i))
                return false;
        }

        return true;
    }

    void Resize(size_t new_size) {
        array.Resize(new_size);
    }
};
#endif /* ARRAY_SEQUENCE_HPP */


#endif /* C1F8ECA3_F027_4363_B0A4_5F7AF695EAAC */


#endif /* B3B3E3A2_226C_4883_9B7E_73B98A563760 */
