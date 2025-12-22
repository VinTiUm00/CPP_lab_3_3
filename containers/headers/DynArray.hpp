#ifndef DynArray_HPP
#define DynArray_HPP

#include <iostream>
#include <stdexcept>
#include <initializer_list>

template <typename T>
class DynArray {
private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void reserve(size_t new_capacity);

public:
    class Iterator {
    private:
        T* ptr_;
    public:
        explicit Iterator(T* ptr) : ptr_(ptr) {}
        T& operator*() { return *ptr_; }
        T* operator->() { return ptr_; }
        Iterator& operator++() {
            ++ptr_;
            return *this;
        }
        Iterator operator++(int) {
            Iterator temp = *this;
            ++ptr_;
            return temp;
        }
        bool operator==(const Iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const Iterator& other) const { return ptr_ != other.ptr_; }
    };

    DynArray();
    explicit DynArray(size_t size);
    DynArray(std::initializer_list<T> init);
    DynArray(DynArray&& other) noexcept;
    DynArray& operator=(DynArray&& other) noexcept;
    ~DynArray();

    DynArray(const DynArray&) = delete;
    DynArray& operator=(const DynArray&) = delete;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    T& at(size_t index);
    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void push_back(const T& value);
    void push_back(T&& value);
    void insert(size_t index, const T& value);
    void insert(size_t index, T&& value);
    void pop_back();
    void erase(size_t index);
    void shrink_to_fit();
    void clear();

    Iterator begin() { return Iterator(data_); }
    Iterator end() { return Iterator(data_ + size_); }

    void print() const;
};

#include "../res/DynArray.cpp"

#endif