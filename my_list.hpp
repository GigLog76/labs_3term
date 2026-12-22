#pragma once

#include <cstddef>
#include <memory>
#include <utility>

template <class T, class Alloc = std::allocator<T>>
class MyList {
    struct Node {
        T value;
        Node* next;

        explicit Node(const T& v) : value(v), next(nullptr) {}
    };

    using NodeAlloc =
        typename std::allocator_traits<Alloc>::template rebind_alloc<Node>;

public:
    class iterator {
        Node* ptr = nullptr;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        iterator() = default;
        explicit iterator(Node* p) : ptr(p) {}

        reference operator*() const { return ptr->value; }
        pointer operator->() const { return &ptr->value; }

        iterator& operator++() {
            ptr = ptr->next;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        friend bool operator==(const iterator& a, const iterator& b) {
            return a.ptr == b.ptr;
        }

        friend bool operator!=(const iterator& a, const iterator& b) {
            return !(a == b);
        }
    };

    class const_iterator {
        const Node* ptr = nullptr;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        const_iterator() = default;
        explicit const_iterator(const Node* p) : ptr(p) {}

        reference operator*() const { return ptr->value; }
        pointer operator->() const { return &ptr->value; }

        const_iterator& operator++() {
            ptr = ptr->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp(*this);
            ++(*this);
            return tmp;
        }

        friend bool operator==(const const_iterator& a,
                               const const_iterator& b) {
            return a.ptr == b.ptr;
        }

        friend bool operator!=(const const_iterator& a,
                               const const_iterator& b) {
            return !(a == b);
        }
    };

private:
    NodeAlloc nodeAlloc;
    Node* head = nullptr;
    Node* tail = nullptr;
    size_t sz = 0;

public:
    explicit MyList(const Alloc& a = Alloc())
        : nodeAlloc(a) {}

    MyList(const MyList&) = delete;
    MyList& operator=(const MyList&) = delete;

    ~MyList() {
        clear();
    }

    Alloc get_allocator() const {
        return Alloc(nodeAlloc);
    }

    void push_back(const T& value) {
        Node* node = nodeAlloc.allocate(1);
        try {
            std::allocator_traits<NodeAlloc>::construct(
                nodeAlloc, node, value
            );
        } catch (...) {
            nodeAlloc.deallocate(node, 1);
            throw;
        }

        if (tail) {
            tail->next = node;
        } else {
            head = node;
        }
        tail = node;
        ++sz;
    }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            std::allocator_traits<NodeAlloc>::destroy(nodeAlloc, cur);
            nodeAlloc.deallocate(cur, 1);
            cur = next;
        }
        head = tail = nullptr;
        sz = 0;
    }

    size_t size() const { return sz; }
    bool empty() const { return sz == 0; }

    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }

    const_iterator begin() const { return const_iterator(head); }
    const_iterator end() const { return const_iterator(nullptr); }

    const_iterator cbegin() const { return const_iterator(head); }
    const_iterator cend() const { return const_iterator(nullptr); }
};