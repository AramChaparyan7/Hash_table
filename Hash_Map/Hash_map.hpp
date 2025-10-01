#ifndef HASH_MAP
#define HASH_MAP
#include <iostream>
#include <list>
#include <vector>

template <typename Key, typename T, typename Hash = std::hash<Key>>
class Hash_map {
private:
    size_t bucket_count{7};
    std::vector<std::list<std::pair<const Key, T>>> buckets{bucket_count};
    size_t elem_count{0};
    double load_factor{0};
    double const_load_factor{1};
public:
    Hash_map() = default;
    Hash_map(const Hash_map& other);
    Hash_map(Hash_map&& other);
    Hash_map(size_t size);
    void rehash();
    void uptade();
    T& operator[] (const Key& key);
    void insert(const Key& key, const T& val);
    void insert(const std::pair<const Key, T>& p);
    bool search(const Key& key);
    void erase(const Key& key);
};

#include "Hash_map.cpp"
#endif