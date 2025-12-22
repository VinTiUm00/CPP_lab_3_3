#ifndef LINKED_LISTS_CPP
#define LINKED_LISTS_CPP

#include "../headers/LinList.hpp"

// ==================== ДВУНАПРАВЛЕННЫЙ СПИСОК ====================
template<typename T>
DLinList<T>::DLinList() : head_(nullptr), tail_(nullptr), size_(0) {}

template<typename T>
DLinList<T>::DLinList(std::initializer_list<T> init) : head_(nullptr), tail_(nullptr), size_(0) {
    for (const auto& item : init) {
        push_back(item);
    }
}

template<typename T>
DLinList<T>::~DLinList() {
    clear();
}

template<typename T>
void DLinList<T>::clear() {
    Node* current = head_;
    while (current) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

template<typename T>
void DLinList<T>::push_back(const T& value) {
    Node* new_node = new Node(value);
    if (size_ == 0) {
        head_ = new_node;
        tail_ = new_node;
    }
    else {
        new_node->prev = tail_;
        tail_->next = new_node;
        tail_ = new_node;
    }
    size_++;
}

template<typename T>
void DLinList<T>::push_front(const T& value) {
    Node* new_node = new Node(value);
    if (size_ == 0) {
        head_ = new_node;
        tail_ = new_node;
    }
    else {
        new_node->next = head_;
        head_->prev = new_node;
        head_ = new_node;
    }
    size_++;
}

template<typename T>
void DLinList<T>::insert(size_t index, const T& value) {
    if (index > size_) {
        throw std::out_of_range("Index out of range");
    }

    if (index == 0) {
        push_front(value);
        return;
    }

    if (index == size_) {
        push_back(value);
        return;
    }

    Node* current = get_node(index);
    Node* new_node = new Node(value);
    new_node->prev = current->prev;
    new_node->next = current;
    current->prev->next = new_node;
    current->prev = new_node;
    size_++;
}

template<typename T>
void DLinList<T>::erase(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    Node* current = get_node(index);
    if (current->prev) {
        current->prev->next = current->next;
    }
    else {
        head_ = current->next;
    }

    if (current->next) {
        current->next->prev = current->prev;
    }
    else {
        tail_ = current->prev;
    }

    delete current;
    size_--;
}

template<typename T>
T& DLinList<T>::operator[](size_t index) {
    return get_node(index)->data;
}

template<typename T>
const T& DLinList<T>::operator[](size_t index) const {
    return get_node(index)->data;
}

template<typename T>
typename DLinList<T>::Node* DLinList<T>::get_node(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    if (index < size_ / 2) {
        Node* current = head_;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current;
    }
    else {
        Node* current = tail_;
        for (size_t i = size_ - 1; i > index; --i) {
            current = current->prev;
        }
        return current;
    }
}

template<typename T>
void DLinList<T>::print() const {
    Node* current = head_;
    while (current) {
        std::cout << current->data;
        if (current->next) std::cout << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

// ==================== ОДНОНАПРАВЛЕННЫЙ СПИСОК ====================
template<typename T>
SLinList<T>::SLinList() : head_(nullptr), tail_(nullptr), size_(0) {}

template<typename T>
SLinList<T>::SLinList(std::initializer_list<T> init) : head_(nullptr), tail_(nullptr), size_(0) {
    for (const auto& item : init) {
        push_back(item);
    }
}

template<typename T>
SLinList<T>::SLinList(SLinList&& other) noexcept 
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

template<typename T>
SLinList<T>& SLinList<T>::operator=(SLinList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

template<typename T>
SLinList<T>::~SLinList() {
    clear();
}

template<typename T>
void SLinList<T>::push_back(const T& value) {
    Node* new_node = new Node(value);
    if (empty()) {
        head_ = tail_ = new_node;
    }
    else {
        tail_->next = new_node;
        tail_ = new_node;
    }
    size_++;
}

template<typename T>
void SLinList<T>::push_back(T&& value) {
    Node* new_node = new Node(std::move(value));
    if (empty()) {
        head_ = tail_ = new_node;
    }
    else {
        tail_->next = new_node;
        tail_ = new_node;
    }
    size_++;
}

template<typename T>
void SLinList<T>::push_front(const T& value) {
    Node* new_node = new Node(value);
    if (empty()) {
        head_ = tail_ = new_node;
    }
    else {
        new_node->next = head_;
        head_ = new_node;
    }
    size_++;
}

template<typename T>
void SLinList<T>::push_front(T&& value) {
    Node* new_node = new Node(std::move(value));
    if (empty()) {
        head_ = tail_ = new_node;
    }
    else {
        new_node->next = head_;
        head_ = new_node;
    }
    size_++;
}

template<typename T>
void SLinList<T>::insert(size_t index, const T& value) {
    if (index > size_) {
        throw std::out_of_range("Index out of range");
    }

    if (index == 0) {
        push_front(value);
        return;
    }

    if (index == size_) {
        push_back(value);
        return;
    }

    Node* prev = get_node(index - 1);
    Node* new_node = new Node(value);
    new_node->next = prev->next;
    prev->next = new_node;
    size_++;
}

template<typename T>
void SLinList<T>::insert(size_t index, T&& value) {
    if (index > size_) {
        throw std::out_of_range("Index out of range");
    }

    if (index == 0) {
        push_front(std::move(value));
        return;
    }

    if (index == size_) {
        push_back(std::move(value));
        return;
    }

    Node* prev = get_node(index - 1);
    Node* new_node = new Node(std::move(value));
    new_node->next = prev->next;
    prev->next = new_node;
    size_++;
}

template<typename T>
void SLinList<T>::erase(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    if (index == 0) {
        Node* temp = head_;
        head_ = head_->next;
        if (!head_) tail_ = nullptr;
        delete temp;
    }
    else {
        Node* prev = get_node(index - 1);
        Node* to_delete = prev->next;
        prev->next = to_delete->next;
        if (to_delete == tail_) tail_ = prev;
        delete to_delete;
    }
    size_--;
}

template<typename T>
T& SLinList<T>::operator[](size_t index) {
    return get_node(index)->data;
}

template<typename T>
const T& SLinList<T>::operator[](size_t index) const {
    return get_node(index)->data;
}

template<typename T>
void SLinList<T>::clear() {
    while (head_) {
        Node* temp = head_;
        head_ = head_->next;
        delete temp;
    }
    tail_ = nullptr;
    size_ = 0;
}

template<typename T>
void SLinList<T>::print() const {
    Node* current = head_;
    while (current) {
        std::cout << current->data;
        if (current->next) std::cout << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

template<typename T>
typename SLinList<T>::Node* SLinList<T>::get_node(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }

    Node* current = head_;
    for (size_t i = 0; i < index; ++i) {
        current = current->next;
    }
    return current;
}

#endif