#ifndef HASH_SET
#define HASH_SET
#include <iostream>
#include <list>
#include <vector>

template <typename Key, typename Hash = std::hash<Key>>
class Hash_set {
private:
    size_t bucket_count{7};
    std::vector<std::list<Key>> buckets{bucket_count};
    size_t elem_count{0};
    double load_factor{0};
    double const_load_factor{1};
public:
    Hash_set() = default;
    Hash_set(const Hash_set& other);
    Hash_set(Hash_set&& other);
    Hash_set(size_t size);
    void rehash();
    void uptade();
    void insert(const Key& key);
    bool search(const Key& key);
    void erase(const Key& key);
};

#include "Hash_Set.cpp"
#endif