#pragma once

template <typename T>
DynamicArray<T>::DynamicArray(std::pmr::memory_resource* mr)
    : alloc_(mr), size_(0), capacity_(8) {
    data_ = alloc_.allocate(capacity_);
}

template <typename T>
void DynamicArray<T>::push_back(const T& value) {
    if (size_ == capacity_) {
        size_t new_cap = capacity_ * 2;
        T* new_data = alloc_.allocate(new_cap);

        for (size_t i = 0; i < size_; ++i)
            new (new_data + i) T(data_[i]);

        alloc_.deallocate(data_, capacity_);
        data_ = new_data;
        capacity_ = new_cap;
    }

    new (data_ + size_) T(value);
    size_++;
}

template <typename T>
size_t DynamicArray<T>::size() const {
    return size_;
}

template <typename T>
T& DynamicArray<T>::operator[](size_t index) {
    return data_[index];
}

template <typename T>
const T& DynamicArray<T>::operator[](size_t index) const {
    return data_[index];
}

template <typename T>
typename DynamicArray<T>::Iterator DynamicArray<T>::begin() {
    return Iterator(data_);
}

template <typename T>
typename DynamicArray<T>::Iterator DynamicArray<T>::end() {
    return Iterator(data_ + size_);
}
