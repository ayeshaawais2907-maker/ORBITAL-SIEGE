// ObjectPool.h - template that recycles objects instead of allocating them repeatedly.
// Projectiles are created and destroyed constantly, so they come from a pool. T must be
// default constructible.
#pragma once
#include <cstddef>
#include <memory>
#include <vector>

template <typename T>
class ObjectPool {
public:
    explicit ObjectPool(std::size_t initial = 0) {
        for (std::size_t i = 0; i < initial; ++i) grow();
    }
    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;

    T* acquire() {
        if (free_.empty()) grow();
        T* obj = free_.back();
        free_.pop_back();
        ++inUse_;
        return obj;
    }
    void release(T* obj) {
        free_.push_back(obj);
        --inUse_;
    }
    std::size_t inUse() const { return inUse_; }
    std::size_t capacity() const { return storage_.size(); }

private:
    void grow() {
        storage_.push_back(std::make_unique<T>());
        free_.push_back(storage_.back().get());
    }
    std::vector<std::unique_ptr<T>> storage_;
    std::vector<T*> free_;
    std::size_t inUse_{0};
};
