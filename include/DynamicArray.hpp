#pragma once
#include <memory_resource>
#include <cstddef>
#include <iterator>

template <typename T>
class DynamicArray {
public:
    explicit DynamicArray(std::pmr::memory_resource* mr);

    void push_back(const T& value);
    size_t size() const;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = T;
        using reference         = T&;
        using pointer           = T*;

        Iterator(pointer ptr) : ptr_(ptr) {}
        reference operator*() const { return *ptr_; }
        pointer operator->() const { return ptr_; }

        Iterator& operator++() { ptr_++; return *this; }
        Iterator operator++(int) { Iterator tmp(*this); ++(*this); return tmp; }

        bool operator==(const Iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }

    private:
        pointer ptr_;
    };

    Iterator begin();
    Iterator end();

private:
    std::pmr::polymorphic_allocator<T> alloc_;
    T* data_;
    size_t size_;
    size_t capacity_;
};

#include "DynamicArray.tpp"
