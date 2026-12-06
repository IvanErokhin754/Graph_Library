#ifndef IDICTIONARY_HPP
#define IDICTIONARY_HPP

#include "MutableArraySequence.hpp"

template<typename Key, typename Value>
class IDictionary {
public:
    virtual ~IDictionary() = default;

    virtual void Add(const Key &key, const Value &value) = 0;
    virtual bool ContainsKey(const Key &key) const = 0;
    virtual const Value& Get(const Key& key) const = 0;
    virtual Value& Get(const Key& key) = 0;
    virtual void Set(const Key &key, const Value &value) = 0;
    virtual void Remove(const Key &key) = 0;
    virtual size_t GetSize() const = 0;
    virtual size_t GetCapacity() const = 0;
    virtual MutableArraySequence<Key> GetKeys() const = 0;
};

#endif /* IDICTIONARY_HPP */
