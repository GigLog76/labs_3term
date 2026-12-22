#include "memory_pool.hpp"
#include "my_list.hpp"

#include <functional>
#include <iostream>
#include <map>

int factorial(int n) {
    int r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

template <class Map>
void printMap(const Map& m) {
    for (const auto& kv : m) {
        std::cout << kv.first << ' ' << kv.second << '\n';
    }
    std::cout << "---\n";
}

template <class List>
void printList(const List& l) {
    for (const auto& v : l) {
        std::cout << v << ' ';
    }
    std::cout << '\n';
}

int main() {
    // 1) std::map<int, int>
    std::cout << "std::map<int, int>:\n";
    std::map<int, int> m1;
    for (int i = 0; i < 10; ++i) {
        m1[i] = factorial(i);
    }
    printMap(m1);

    // 2) std::map с новым аллокатором, ограниченным 10 элементами
    using MapAlloc = PoolAllocator<std::pair<const int, int>, 10>;
    MapAlloc mapAlloc;
    {
        std::map<int, int, std::less<int>, MapAlloc> m2(
            std::less<int>(), mapAlloc
        );

        for (int i = 0; i < 10; ++i) {
            m2[i] = factorial(i);
        }

        std::cout << "std::map with PoolAllocator:\n";
        printMap(m2);

        // Освобождаем узлы поэлементно, затем всю память пула.
        m2.clear();
    }
    mapAlloc.release();

    // 3) свой контейнер с std::allocator
    std::cout << "MyList<int, std::allocator<int>>:\n";
    MyList<int> l1;
    for (int i = 0; i < 10; ++i) {
        l1.push_back(i);
    }
    printList(l1);

    // 4) свой контейнер с PoolAllocator
    using ListAlloc = PoolAllocator<int, 10>;
    ListAlloc listAlloc;
    {
        MyList<int, ListAlloc> l2(listAlloc);
        for (int i = 0; i < 10; ++i) {
            l2.push_back(i);
        }

        std::cout << "MyList<int, PoolAllocator>:\n";
        printList(l2);

        l2.clear();
    }
    listAlloc.release();

    return 0;
}