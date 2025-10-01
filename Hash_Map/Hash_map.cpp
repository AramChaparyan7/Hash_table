#ifndef HASH_MAP_CPP
#define HASH_MAP_CPP

#include <iostream>
#include <list>
#include <vector>
#include <algorithm>
#include "Hash_map.hpp"


template <typename Key, typename T, typename Hash>    
Hash_map<Key, T, Hash>::Hash_map(const Hash_map& other) {
    buckets = other.buckets;
    bucket_count = other.bucket_count;
    elem_count = other.elem_count;
    load_factor = other.load_factor;
    const_load_factor = other.const_load_factor;
}

template <typename Key, typename T, typename Hash>    
Hash_map<Key, T, Hash>::Hash_map(Hash_map&& other) {
    buckets = std::move(other.buckets);
    bucket_count = other.bucket_count;
    elem_count = other.elem_count;
    load_factor = other.load_factor;
    const_load_factor = other.const_load_factor;
}

template <typename Key, typename T, typename Hash>
Hash_map<Key, T, Hash>::Hash_map(size_t size) {
    buckets.resize(size);
    bucket_count = size;
}

template <typename Key, typename T, typename Hash>
void Hash_map<Key, T, Hash>::rehash() {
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
    std::vector<std::list<std::pair<const Key, T>>> new_buckets;
    for(int i = 0; i < bucket_count; ++i) {
        for(const auto& p : buckets[i]) {
            int index = Hash()(p.first) % bucket_count;
            new_buckets[index].push_front(p);
            ++elem_count;
        }
    }
    buckets = std::move(new_buckets);
}

template <typename Key, typename T, typename Hash>
void Hash_map<Key, T, Hash>::uptade() {
    load_factor = static_cast<double>(elem_count) / bucket_count;
    if(load_factor > const_load_factor) {
        rehash();
    }
}

template <typename Key, typename T, typename Hash>
T& Hash_map<Key, T, Hash>::operator[](const Key& key) {
    if(search(key)) {
        int index = Hash()(key) % bucket_count;
        for(auto& cur : buckets[index]) {
            if(cur.first == key) {
                return cur.second;
            }
        }
    }
    int index = Hash()(key) % bucket_count;
    buckets[index].push_front(std::make_pair(key, 0));
    ++elem_count;
    uptade();
    return buckets[index].back().second;
}


template <typename Key, typename T, typename Hash>
void Hash_map<Key, T, Hash>::insert(const std::pair<const Key, T>& p) {
    if(search(p.first)) {
        return;
    }
    int index = Hash()(p.first) % bucket_count;
    buckets[index].push_front(p);
    ++elem_count;
    uptade();
}

template <typename Key, typename T, typename Hash>
void Hash_map<Key, T, Hash>::insert(const Key& key, const T& val) {
    if(search(key)) {
        return;
    }
    int index = Hash()(key) % bucket_count;
    buckets[index].push_front(std::make_pair(key, val));
    ++elem_count;
    uptade();
}

template <typename Key, typename T, typename Hash>
bool Hash_map<Key, T, Hash>::search(const Key& key) {
    int index = Hash()(key) % bucket_count;
    for(const auto& cur : buckets[index]) {
        if(cur.first == key) {
            return true;
        }
    }
    return false;
}

template <typename Key, typename T, typename Hash>
void Hash_map<Key, T, Hash>::erase(const Key& key) {
    if(!search(key)) {
        return;
    }
    int index = Hash()(key) % bucket_count;
    auto it = buckets[index].begin();
    for(; it != buckets[index].end(); ++it) {
        if(it->first == key){ 
            break;
        }
    }
    buckets[index].erase(it);
    --elem_count;
    uptade();
}

#endif