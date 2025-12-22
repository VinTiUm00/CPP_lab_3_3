#ifndef LINKED_LISTS_HPP
#define LINKED_LISTS_HPP

#include <iostream>
#include <stdexcept>
#include <initializer_list>

// Двунаправленный список
template<typename T>
class DLinList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
        explicit Node(T&& value) : data(std::move(value)), prev(nullptr), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

public:
    class Iterator {
    private:
        Node* current_;
    public:
        explicit Iterator(Node* node) : current_(node) {}
        T& operator*() { return current_->data; }
        T* operator->() { return &current_->data; }
        Iterator& operator++() {
            if (current_) current_ = current_->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator temp = *this;
            if (current_) current_ = current_->next;
            return temp;
        }
        Iterator& operator--() {
            if (current_) current_ = current_->prev;
            return *this;
        }
        Iterator operator--(int) {
            Iterator temp = *this;
            if (current_) current_ = current_->prev;
            return temp;
        }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };

    DLinList();
    DLinList(std::initializer_list<T> init);
    ~DLinList();

    void clear();
    void push_back(const T& value);
    void push_front(const T& value);
    void insert(size_t index, const T& value);
    void erase(size_t index);
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
    void print() const;

private:
    Node* get_node(size_t index) const;
};

// Однонаправленный список
template<typename T>
class SLinList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
        Node(T&& value) : data(std::move(value)), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

public:
    class Iterator {
    private:
        Node* current_;
    public:
        explicit Iterator(Node* node) : current_(node) {}
        T& operator*() { return current_->data; }
        T* operator->() { return &current_->data; }
        Iterator& operator++() {
            if (current_) current_ = current_->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator temp = *this;
            if (current_) current_ = current_->next;
            return temp;
        }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };

    SLinList();
    SLinList(std::initializer_list<T> init);
    SLinList(SLinList&& other) noexcept;
    SLinList& operator=(SLinList&& other) noexcept;
    ~SLinList();

    SLinList(const SLinList&) = delete;
    SLinList& operator=(const SLinList&) = delete;

    void push_back(const T& value);
    void push_back(T&& value);
    void push_front(const T& value);
    void push_front(T&& value);
    void insert(size_t index, const T& value);
    void insert(size_t index, T&& value);
    void erase(size_t index);
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    void clear();

    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }
    void print() const;

private:
    Node* get_node(size_t index) const;
};

#include "../res/LinList.cpp"

#endif // LINKED_LISTS_HPP