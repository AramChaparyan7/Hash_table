#ifndef HASH_CPP
#define HASH_CPP

#include <iostream>
#include <list>
#include <vector>
#include <algorithm>
#include "Hash_Set.hpp"


template <typename Key, typename Hash>    
Hash_set<Key, Hash>::Hash_set(const Hash_set& other) {
    buckets = other.buckets;
    bucket_count = other.bucket_count;
    elem_count = other.elem_count;
    load_factor = other.load_factor;
    const_load_factor = other.const_load_factor;
}

template <typename Key, typename Hash>    
Hash_set<Key, Hash>::Hash_set(Hash_set&& other) {
    buckets = std::move(other.buckets);
    bucket_count = other.bucket_count;
    elem_count = other.elem_count;
    load_factor = other.load_factor;
    const_load_factor = other.const_load_factor;
}

template <typename Key, typename Hash>
Hash_set<Key, Hash>::Hash_set(size_t size) {
    buckets.resize(size);
    bucket_count = size;
}

template <typename Key, typename Hash>
void Hash_set<Key, Hash>::rehash() {
    int new_size = 0;
    for(int i = bucket_count + 1; ; ++i) {
        bool flag = true;
        for(int j = 2; j*j <= i; ++j) {
            if(i % j == 0) {
                flag = false;
                break;
            }
        }
        if(flag) {
            new_size = i;
            break;
        }
    }
    bucket_count = new_size;
    std::vector<std::list<Key>> new_buckets;
    for(int i = 0; i < bucket_count; ++i) {
        for(const auto& i : new_buckets[i]) {
            int index = Hash()(i) % bucket_count;
            new_buckets[index].push_front(i);
            ++elem_count;
        }
    }
    buckets = std::move(new_buckets);
}

template <typename Key, typename Hash>
void Hash_set<Key, Hash>::uptade() {
    load_factor = static_cast<double>(elem_count) / bucket_count;
    if(load_factor > const_load_factor) {
        rehash();
    }
}

template <typename Key, typename Hash>
void Hash_set<Key, Hash>::insert(const Key& key) {
    if(search(key)) {
        return;
    }
    int index = Hash()(key) % bucket_count;
    buckets[index].push_front(key);
    ++elem_count;
    uptade();
}

template <typename Key, typename Hash>
bool Hash_set<Key, Hash>::search(const Key& key) {
    int index = Hash()(key) % bucket_count;
    for(const auto& cur : buckets[index]) {
        if(cur == key) {
            return true;
        }
    }return false;
}

template <typename Key, typename Hash>
void Hash_set<Key, Hash>::erase(const Key& key) {
    if(!search(key)) {
        return;
    }
    int index = Hash()(key) % bucket_count;
    auto it = std::find(buckets[index].begin(), buckets[index].end(), key);
    buckets[index].erase(it);
    --elem_count;
    uptade();
}

#endif