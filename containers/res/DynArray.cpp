#ifndef DynArray_CPP
#define DynArray_CPP

#include "../headers/DynArray.hpp"

template <typename T>
void DynArray<T>::reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) return;

    T* new_data = new T[new_capacity];
    try {
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
    }
    catch (...) {
        delete[] new_data;
        throw;
    }

    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

template <typename T>
DynArray<T>::DynArray() : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
DynArray<T>::DynArray(size_t size) : size_(size), capacity_(size) {
    data_ = new T[capacity_];
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = T();
    }
}

template <typename T>
DynArray<T>::DynArray(std::initializer_list<T> init) : size_(init.size()), capacity_(init.size()) {
    data_ = new T[capacity_];
    size_t i = 0;
    for (const auto& item : init) {
        data_[i++] = item;
    }
}

template <typename T>
DynArray<T>::DynArray(DynArray&& other) noexcept 
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template <typename T>
DynArray<T>& DynArray<T>::operator=(DynArray&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

template <typename T>
DynArray<T>::~DynArray() {
    delete[] data_;
}

template <typename T>
T& DynArray<T>::operator[](size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

template <typename T>
const T& DynArray<T>::operator[](size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

template <typename T>
T& DynArray<T>::at(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

template <typename T>
void DynArray<T>::push_back(const T& value) {
    if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = value;
}

template <typename T>
void DynArray<T>::push_back(T&& value) {
    if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : (capacity_ * 2));
    }
    data_[size_++] = std::move(value);
}

template <typename T>
void DynArray<T>::insert(size_t index, const T& value) {
    if (index > size_) {
        throw std::out_of_range("Index out of range");
    }

    if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : (capacity_ * 2));
    }

    for (size_t i = size_; i > index; --i) {
        data_[i] = std::move(data_[i - 1]);
    }
    data_[index] = value;
    size_++;
}

template <typename T>
void DynArray<T>::insert(size_t index, T&& value) {
    if (index > size_) {
        throw std::out_of_range("Index out of range");
    }

    if (size_ >= capacity_) {
        reserve(capacity_ == 0 ? 1 : (capacity_ * 2));
    }

    for (size_t i = size_; i > index; --i) {
        data_[i] = std::move(data_[i - 1]);
    }
    data_[index] = std::move(value);
    size_++;
}

template <typename T>
void DynArray<T>::pop_back() {
    if (size_ == 0) {
        throw std::length_error("Container is empty");
    }
    size_--;
}

template <typename T>
void DynArray<T>::erase(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    for (size_t i = index; i < size_ - 1; ++i) {
        data_[i] = std::move(data_[i + 1]);
    }
    size_--;
}

template <typename T>
void DynArray<T>::shrink_to_fit() {
    if (size_ == 0) {
        delete[] data_;
        data_ = nullptr;
        capacity_ = 0;
        return;
    }

    if (size_ < capacity_) {
        T* new_data = new T[size_];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = size_;
    }
}

template <typename T>
void DynArray<T>::clear() {
    size_ = 0;
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
}

template <typename T>
void DynArray<T>::print() const {
    for (size_t i = 0; i < size_; ++i) {
        std::cout << data_[i];
        if (i < size_ - 1) std::cout << " ";
    }
    std::cout << std::endl;
}

#endif // DynArray_CPP