#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include <utility>
#include <vector>

class MemoryPool {
    struct Slab {
        unsigned char* data = nullptr;
        size_t elem_size = 0;
        size_t capacity = 0;
        std::vector<unsigned char> used;
        Slab(size_t elem, size_t cap)
            : elem_size(elem), capacity(cap), used(cap, 0) {
            data = static_cast<unsigned char*>(::operator new(elem_size * capacity));
        }
        ~Slab() {
            ::operator delete(data);
        }
        bool has_contiguous(size_t n) const {
            size_t run = 0;
            for (size_t i = 0; i < capacity; ++i) {
                if (!used[i]) {
                    ++run;
                    if (run >= n) return true;
                } else {
                    run = 0;
                }
            }
            return false;
        }
        size_t take(size_t n) {
            size_t run = 0;
            for (size_t i = 0; i < capacity; ++i) {
                if (!used[i]) {
                    ++run;
                    if (run == n) {
                        size_t start = i + 1 - n;
                        for (size_t j = start; j < start + n; ++j) {
                            used[j] = 1;
                        }
                        return start;
                    }
                } else {
                    run = 0;
                }
            }
            throw std::bad_alloc();
        }
        bool contains(void* p) const {
            auto* b = static_cast<unsigned char*>(p);
            return b >= data && b < data + capacity * elem_size;
        }
        size_t index(void* p) const {
            return static_cast<size_t>(
                static_cast<unsigned char*>(p) - data
            ) / elem_size;
        }
    };
    std::vector<std::unique_ptr<Slab>> slabs;
public:
    void* allocate(size_t n, size_t elem_size, size_t block_size) {
        if (n == 0) return nullptr;
        for (auto& s : slabs) {
            if (s->elem_size == elem_size && s->has_contiguous(n)) {
                size_t idx = s->take(n);
                return s->data + idx * elem_size;
            }
        }
        size_t cap = std::max(n, block_size);
        slabs.push_back(std::make_unique<Slab>(elem_size, cap));
        Slab& s = *slabs.back();
        size_t idx = s.take(n);
        return s.data + idx * elem_size;
    }
    void deallocate(void* p, size_t n, size_t elem_size) {
        if (!p) return;
        for (auto& s : slabs) {
            if (s->elem_size == elem_size && s->contains(p)) {
                size_t idx = s->index(p);
                if (idx + n <= s->capacity) {
                    for (size_t i = 0; i < n; ++i) {
                        s->used[idx + i] = 0;
                    }
                }
                return;
            }
        }
    }
    void release() {
        slabs.clear();
    }
};
template <class T, size_t BlockSize = 10>
class PoolAllocator {
public:
    using value_type = T;
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;
    using is_always_equal = std::false_type;
    PoolAllocator()
        : pool(std::make_shared<MemoryPool>()) {}

    explicit PoolAllocator(std::shared_ptr<MemoryPool> p)
        : pool(std::move(p)) {}
    template <class U>
    PoolAllocator(const PoolAllocator<U, BlockSize>& other) noexcept
        : pool(other.pool) {}
    T* allocate(std::size_t n) {
        return static_cast<T*>(
            pool->allocate(n, sizeof(T), BlockSize)
        );
    }
    void deallocate(T* p, std::size_t n) noexcept {
        pool->deallocate(p, n, sizeof(T));
    }
    void release() {
        pool->release();
    }
    template <class U, class... Args>
    void construct(U* p, Args&&... args) {
        ::new (static_cast<void*>(p)) U(std::forward<Args>(args)...);
    }
    template <class U>
    void destroy(U* p) {
        p->~U();
    }
    template <class U>
    struct rebind {
        using other = PoolAllocator<U, BlockSize>;
    };
    std::shared_ptr<MemoryPool> pool;
};
template <class T, size_t N, class U, size_t M>
bool operator==(const PoolAllocator<T, N>& a,
                const PoolAllocator<U, M>& b) noexcept {
    return a.pool == b.pool;
}

template <class T, size_t N, class U, size_t M>
bool operator!=(const PoolAllocator<T, N>& a,
                const PoolAllocator<U, M>& b) noexcept {
    return !(a == b);
}