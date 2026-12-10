#include <cstddef>
#include <stdexcept>       
#include <utility>  

template <typename T>
class Slist {
private:
    struct Node {
        T value;
        Node* next;
    };
    
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
    
public:
    Slist() = default;
    
    ~Slist() {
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

    Slist(const Slist& other) {
        Node* current = other.head_;
        while (current) {
            push_back(current->value);
            current = current->next;
        }
    }

    Slist& operator=(const Slist& other) {
        if (this != &other) {
            Slist tmp(other);
            swap(tmp);
        }
        return *this;
    }

    void swap(Slist& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

    Slist(Slist&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_)
    {
        other.head_ = other.tail_ = nullptr;
        other.size_ = 0;
    }

    Slist& operator=(Slist&& other) noexcept {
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
        Node* node = new Node{value, nullptr};
        if (!head_) head_ = tail_ = node;
        else { tail_->next = node; tail_ = node; }
        ++size_;
    }

    void push_back(T&& value) {
        Node* node = new Node{std::move(value), nullptr};
        if (!head_) head_ = tail_ = node;
        else { tail_->next = node; tail_ = node; }
        ++size_;
    }
    
    void push_front(const T& value) {
        Node* node = new Node{value, head_};
        head_ = node;
        if (!tail_) tail_ = node;
        ++size_;
    }

    void push_front(T&& value) {
        Node* node = new Node{std::move(value), head_};
        head_ = node;
        if (!tail_) tail_ = node;
        ++size_;
    }
    
    void insert(std::size_t pos, const T& value) {
        if (pos > size_)
            throw std::out_of_range("Slist::insert");

        if (pos == 0) {
            Node* node = new Node{value, head_};
            head_ = node;
            if (!tail_) tail_ = node;   // список был пуст
            ++size_;
            return;
        }
        
        Node* prev = head_;
        for (std::size_t i = 0; i + 1 < pos; ++i)
            prev = prev->next;

        Node* node = new Node{value, prev->next};
        prev->next = node;
        
        if (node->next == nullptr)
            tail_ = node;
        
        ++size_;
    }

    void insert(std::size_t pos, T&& value) {
        if (pos > size_) throw std::out_of_range("Slist::insert");
        
        if (pos == 0) {
            Node* node = new Node{std::move(value), head_};
            head_ = node;
            if (!tail_) tail_ = node;
            ++size_;
            return;
        }
        
        Node* prev = head_;
        for (std::size_t i = 0; i + 1 < pos; ++i)
            prev = prev->next;
        
        Node* node = new Node{std::move(value), prev->next};
        prev->next = node;
        if (node->next == nullptr) tail_ = node;
        ++size_;
    }

    void erase(std::size_t pos) {
        if (pos >= size_)
            throw std::out_of_range("Slist::erase");
        
        if (pos == 0) {
            Node* to_delete = head_;
            head_ = head_->next;
            if (!head_) tail_ = nullptr;    
            delete to_delete;
            --size_;
            return;
        }
        
        Node* prev = head_;
        for (std::size_t i = 0; i + 1 < pos; ++i)
            prev = prev->next;
        
        Node* to_delete = prev->next;
        prev->next = to_delete->next;
        
        if (to_delete == tail_)
            tail_ = prev;
        
        delete to_delete;
        --size_;
    }

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    
    class Iterator {
        Node* node_;
    public:
        Iterator(Node* n = nullptr) : node_(n) {}
        
        T& operator*()  { return node_->value; }
        T* operator->() { return &node_->value; }
        
        Iterator& operator++() { node_ = node_->next; return *this; }
        
        bool operator==(const Iterator& o) const { return node_ == o.node_; }
        bool operator!=(const Iterator& o) const { return node_ != o.node_; }
    };
    
    Iterator begin() { return Iterator(head_); }
    Iterator end()   { return Iterator(nullptr); }
};
