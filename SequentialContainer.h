#include <cstddef>
#include <utility>
#include <stdexcept>

template <typename T>
class Scontainer {
public:
    class Iterator {
        T* ptr_;
    public:
        Iterator(T* p = nullptr) : ptr_(p) {}

        T& operator*() const { return *ptr_; }
        T* operator->() const { return ptr_; }
        T& get() const { return *ptr_; }

        Iterator& operator++() { ++ptr_; return *this; }
        Iterator operator++(int) { Iterator tmp(*this); ++ptr_; return tmp; }
        Iterator& operator--() { --ptr_; return *this; }
        Iterator operator--(int) { Iterator tmp(*this); --ptr_; return tmp; }

        Iterator& operator+=(std::ptrdiff_t n) { ptr_ += n; return *this; }
        Iterator& operator-=(std::ptrdiff_t n) { ptr_ -= n; return *this; }
        Iterator operator+(std::ptrdiff_t n) const { return Iterator(ptr_ + n); }
        Iterator operator-(std::ptrdiff_t n) const { return Iterator(ptr_ - n); }
        std::ptrdiff_t operator-(const Iterator& o) const { return ptr_ - o.ptr_; }

        T& operator[](std::ptrdiff_t n) const { return ptr_[n]; }

        bool operator==(const Iterator& o) const { return ptr_ == o.ptr_; }
        bool operator!=(const Iterator& o) const { return ptr_ != o.ptr_; }
        bool operator< (const Iterator& o) const { return ptr_ <  o.ptr_; }
        bool operator> (const Iterator& o) const { return ptr_ >  o.ptr_; }
        bool operator<=(const Iterator& o) const { return ptr_ <= o.ptr_; }
        bool operator>=(const Iterator& o) const { return ptr_ >= o.ptr_; }
    };

    Scontainer() = default;
    ~Scontainer() { delete[] data_; }

    Scontainer(const Scontainer& other)
        : data_(other.size_ ? new T[other.size_] : nullptr),
          size_(other.size_),
          capacity_(other.size_)
    {
        for (std::size_t i = 0; i < size_; ++i)
            data_[i] = other.data_[i];
    }

    Scontainer& operator=(const Scontainer& other) {
        if (this != &other) {
            Scontainer tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Scontainer(Scontainer&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
    {
        other.data_     = nullptr;
        other.size_     = 0;
        other.capacity_ = 0;
    }

    Scontainer& operator=(Scontainer&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_     = other.data_;
            size_     = other.size_;
            capacity_ = other.capacity_;
            other.data_     = nullptr;
            other.size_     = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    void swap(Scontainer& other) noexcept {
        std::swap(data_,     other.data_);
        std::swap(size_,     other.size_);
        std::swap(capacity_, other.capacity_);
    }

    Iterator begin() noexcept { return Iterator(data_); }
    Iterator end()   noexcept { return Iterator(data_ + size_); }

    void push_back(const T& value) {
        if (size_ == capacity_) grow();
        data_[size_++] = value;
    }

    void push_back(T&& value) {
        if (size_ == capacity_) grow();
        data_[size_++] = std::move(value);
    }

    void insert(std::size_t pos, const T& value) {
        if (pos > size_) throw std::out_of_range("Scontainer::insert");
        T tmp(value);
        if (size_ == capacity_) grow();
        for (std::size_t i = size_; i > pos; --i)
            data_[i] = std::move(data_[i - 1]);
        data_[pos] = std::move(tmp);
        ++size_;
    }

    void insert(std::size_t pos, T&& value) {
        if (pos > size_) throw std::out_of_range("Scontainer::insert");
        T tmp(std::move(value));
        if (size_ == capacity_) grow();
        for (std::size_t i = size_; i > pos; --i)
            data_[i] = std::move(data_[i - 1]);
        data_[pos] = std::move(tmp);
        ++size_;
    }

    void erase(std::size_t pos) {
        if (pos >= size_) throw std::out_of_range("Scontainer::erase");
        for (std::size_t i = pos; i + 1 < size_; ++i)
            data_[i] = std::move(data_[i + 1]);
        --size_;
    }

    std::size_t size()     const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool        empty()    const noexcept { return size_ == 0; }

    T&       operator[](std::size_t i)       { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }

private:
    void grow() {
        std::size_t new_cap = capacity_ ? capacity_ * 2 : 1;
        T* new_data = new T[new_cap];
        for (std::size_t i = 0; i < size_; ++i)
            new_data[i] = std::move(data_[i]);
        delete[] data_;
        data_     = new_data;
        capacity_ = new_cap;
    }

    T*          data_     = nullptr;
    std::size_t size_     = 0;
    std::size_t capacity_ = 0;
};