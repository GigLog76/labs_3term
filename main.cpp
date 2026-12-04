#include <iostream>
#include "SequentialContainer.h"
#include "Slist.h"
#include "Dlist.h"

template <typename Container>
void demo(const char* name) {
    std::cout << "=== " << name << " ===\n";

    // 1. Создание контейнера для int
    Container c;

    // 2. Добавление 0..9
    for (int i = 0; i < 10; ++i)
        c.push_back(i);

    // 3. Вывод: 0 1 2 3 4 5 6 7 8 9
    std::cout << "3.  ";
    for (auto it = c.begin(); it != c.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // 4. Размер: 10
    std::cout << "4.  size = " << c.size() << '\n';

    // 5. Удаление 3-го, 5-го, 7-го (индексы 2, 4, 6).
    c.erase(6);
    c.erase(4);
    c.erase(2);

    // 6. Вывод: 0 1 3 5 7 8 9
    std::cout << "6.  ";
    for (auto it = c.begin(); it != c.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // 7. Вставка 10 в начало
    c.insert(0, 10);

    // 8. Вывод: 10 0 1 3 5 7 8 9
    std::cout << "8.  ";
    for (auto it = c.begin(); it != c.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // 9. Вставка 20 в середину (size/2)
    c.insert(c.size() / 2, 20);

    // 10. Вывод: 10 0 1 3 20 5 7 8 9
    std::cout << "10. ";
    for (auto it = c.begin(); it != c.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // 11. Вставка 30 в конец
    c.push_back(30);

    // 12. Вывод: 10 0 1 3 20 5 7 8 9 30
    std::cout << "12. ";
    for (auto it = c.begin(); it != c.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    std::cout << '\n';
}

int main() {
    demo<Scontainer<int>>("Scontainer (динамический массив)");
    demo<Slist<int>>      ("Slist       (односвязный список)");
    demo<Dlist<int>>      ("Dlist       (двусвязный список)");
    return 0;
}