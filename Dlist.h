#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class Dlist {
private:
    struct Node {
        T value;
        Node* next;
        Node* prev;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

public:
    Dlist() = default;

    ~Dlist() {
        Node* current = head_;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    T& operator[](std::size_t index) {
        Node* current = head_;
        for (std::size_t i = 0; i < index; ++i)
            current = current->next;
        return current->value;
    }

    const T& operator[](std::size_t index) const {
        const Node* current = head_;
        for (std::size_t i = 0; i < index; ++i)
            current = current->next;
        return current->value;
    }

    Dlist(const Dlist& other) {
        Node* current = other.head_;
        while (current) {
            push_back(current->value);
            current = current->next;
        }
    }

    Dlist& operator=(const Dlist& other) {
        if (this != &other) {
            Dlist tmp(other);
            swap(tmp);
        }
        return *this;
    }

    void swap(Dlist& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

    Dlist(Dlist&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_)
    {
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
    }

    Dlist& operator=(Dlist&& other) noexcept {
        if (this != &other) {
            Node* current = head_;
            while (current) {
                Node* next = current->next;
                delete current;
                current = next;
            }
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            other.head_ = other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    void push_back(const T& value) {
        Node* node = new Node{value, nullptr, tail_};
        if (!head_) head_ = tail_ = node;
        else { tail_->next = node; tail_ = node; }
        ++size_;
    }

    void push_back(T&& value) {
        Node* node = new Node{std::move(value), nullptr, tail_};
        if (!head_) head_ = tail_ = node;
        else { tail_->next = node; tail_ = node; }
        ++size_;
    }

    void push_front(const T& value) {
        Node* node = new Node{value, head_, nullptr};
        if (head_) head_->prev = node;
        else tail_ = node;
        head_ = node;
        ++size_;
    }

    void push_front(T&& value) {
        Node* node = new Node{std::move(value), head_, nullptr};
        if (head_) head_->prev = node;
        else tail_ = node;
        head_ = node;
        ++size_;
    }

    void insert(std::size_t pos, const T& value) {
        if (pos > size_) throw std::out_of_range("Dlist::insert");
        if (pos == 0) { push_front(value); return; }
        if (pos == size_) { push_back(value); return; }

        Node* prev = head_;
        for (std::size_t i = 0; i + 1 < pos; ++i)
            prev = prev->next;

        Node* node = new Node{value, prev->next, prev};
        prev->next->prev = node;
        prev->next = node;
        ++size_;
    }

    void insert(std::size_t pos, T&& value) {
        if (pos > size_) throw std::out_of_range("Dlist::insert");
        if (pos == 0) { push_front(std::move(value)); return; }
        if (pos == size_) { push_back(std::move(value)); return; }

        Node* prev = head_;
        for (std::size_t i = 0; i + 1 < pos; ++i)
            prev = prev->next;

        Node* node = new Node{std::move(value), prev->next, prev};
        prev->next->prev = node;
        prev->next = node;
        ++size_;
    }

    void erase(std::size_t pos) {
        if (pos >= size_) throw std::out_of_range("Dlist::erase");

        Node* to_delete = head_;
        for (std::size_t i = 0; i < pos; ++i)
            to_delete = to_delete->next;

        if (to_delete->prev) to_delete->prev->next = to_delete->next;
        else head_ = to_delete->next;

        if (to_delete->next) to_delete->next->prev = to_delete->prev;
        else tail_ = to_delete->prev;

        delete to_delete;
        --size_;
    }

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    class Iterator {
        Node* node_;
    public:
        Iterator(Node* n = nullptr) : node_(n) {}

        T& operator*()  const { return node_->value; }
        T* operator->() const { return &node_->value; }
        T& get()        const { return node_->value; }

        Iterator& operator++() { node_ = node_->next; return *this; }
        Iterator& operator--() { node_ = node_->prev; return *this; }

        bool operator==(const Iterator& o) const { return node_ == o.node_; }
        bool operator!=(const Iterator& o) const { return node_ != o.node_; }
    };

    Iterator begin() { return Iterator(head_); }
    Iterator end()   { return Iterator(nullptr); }
};