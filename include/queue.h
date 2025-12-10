#pragma once

#include <iostream>
#include <memory_resource>
#include <memory>
#include <exception>

template <class T, class AllocatorType>
class queue {
private:
    struct node {
        T value;
        node* next;
        node() : value(), next(nullptr) {}
        node(const T& val) : value(val), next(nullptr) {}
        node(T&& val) : value(std::move(val)), next(nullptr) {}
        ~node() = default;
    };
    
    using nodeallocator = typename std::allocator_traits<AllocatorType>::template rebind_alloc<node>;
    nodeallocator alloc;
    node* first = nullptr;
    node* last = nullptr;
    size_t count = 0;

public:
    explicit queue(const AllocatorType& allocator = {}) : alloc(allocator) {}
    void push(const T& val) {
        node* newnode = alloc.allocate(1);
        alloc.construct(newnode, val);

        if (!last) {
            first = newnode;
            last = newnode;
        } else {
            last->next = newnode;
            last = newnode;
        }
        count++;
    }

    void push(T&& val) {
        node* newnode = alloc.allocate(1);
        alloc.construct(newnode, std::move(val));

        if (!last) {
            first = newnode;
            last = newnode;
        } else {
            last->next = newnode;
            last = newnode;
        }
        count++;
    }

    void pop() {
        if (!first) {
            throw std::runtime_error("queue is empty");
        }

        node* temp = first;
        first = first->next;

        alloc.destroy(temp);
        alloc.deallocate(temp, 1);
        count--;

        if (!first) {
            last = nullptr;
        }
    }

    T& front() {
        if (!first) {
            throw std::runtime_error("queue is empty");
        }
        return first->value;
    }

    const T& front() const {
        if (!first) {
            throw std::runtime_error("queue is empty");
        }
        return first->value;
    }

    T& back() {
        if (!last) {
            throw std::runtime_error("queue is empty");
        }
        return last->value;
    }

    const T& back() const {
        if (!last) {
            throw std::runtime_error("queue is empty");
        }
        return last->value;
    }

    bool empty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }

    void clear() {
        while (!empty()) {
            pop();
        }
    }

    void print() const {
        node* current = first;
        std::cout << "Очередь: ";
        while (current) {
            std::cout << current->value;
            if (current->next) {
                std::cout << " <- ";
            }
            current = current->next;
        }
        std::cout << std::endl;
    }

    ~queue() {
        clear();
    }

    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator() : current(nullptr) {}
        explicit iterator(node* node) : current(node) {}

        reference operator*() const {
            return current->value;
        }

        pointer operator->() const {
            return &current->value;
        }

        iterator& operator++() {
            if (current) {
                current = current->next;
            }
            return *this;
        }

        iterator operator++(int) {
            iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        
    private:
        node* current;
    };

    iterator begin() { 
        return iterator(first); 
    }

    iterator end() { 
        return iterator(nullptr); 
    }

};