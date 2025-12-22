#include "containers/headers/DynArray.hpp"
#include "containers/headers/LinList.hpp"

void DynArray_check() {
    std::cout << "=== ПОСЛЕДОВАТЕЛЬНЫЙ КОНТЕЙНЕР ===" << std::endl;
    DynArray<int> seq;

    for (int i = 0; i < 10; i++) {
        seq.push_back(i);
    }
    std::cout << "После добавления 0-9: ";
    seq.print();

    std::cout << "Размер: " << seq.size() << std::endl;

    seq.erase(2);
    seq.erase(3);
    seq.erase(4);
    std::cout << "После удаления 3го, 5го и 7го: ";
    seq.print();

    seq.insert(0, 10);
    std::cout << "После добавления 10 в начало: ";
    seq.print();

    seq.insert(4, 20);
    std::cout << "После добавления 20 в середину: ";
    seq.print();

    seq.push_back(30);
    std::cout << "После добавления 30 в конец: ";
    seq.print();

    std::cout << "Итерация с помощью итераторов: ";
    for (auto it = seq.begin(); it != seq.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "\n=== СЕМАНТИКА ПЕРЕМЕЩЕНИЯ ===" << std::endl;
    DynArray<int> original;
    for (int i = 0; i < 5; i++) {
        original.push_back(i * 10);
    }

    DynArray<int> moved = std::move(original);
    std::cout << "Перемещенный контейнер: ";
    moved.print();
    std::cout << "Исходный контейнер размер: " << original.size() << std::endl;

    int value = 100;
    moved.push_back(std::move(value));
    std::cout << "После добавления r-value: ";
    moved.print();
    std::cout << "Переменная value после перемещения: " << value << std::endl;
}

void DLinList_check() {
    std::cout << "\n=== ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << std::endl;
    DLinList<int> dll;

    for (int i = 0; i < 10; i++) {
        dll.push_back(i);
    }
    std::cout << "После добавления 0-9: ";
    dll.print();

    std::cout << "Размер: " << dll.size() << std::endl;

    dll.erase(2); dll.erase(3); dll.erase(4);
    std::cout << "После удаления: ";
    dll.print();

    dll.push_front(10);
    std::cout << "После добавления 10 в начало: ";
    dll.print();

    dll.insert(4, 20);
    std::cout << "После добавления 20 в середину: ";
    dll.print();

    dll.push_back(30);
    std::cout << "После добавления 30 в конец: ";
    dll.print();

    std::cout << std::endl;
}

void SLinList_check() {
    std::cout << "=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << std::endl;
    SLinList<int> sll;

    for (int i = 0; i < 10; i++) {
        sll.push_back(i);
    }
    std::cout << "После добавления 0-9: ";
    sll.print();

    std::cout << "Размер: " << sll.size() << std::endl;

    sll.erase(2); sll.erase(3); sll.erase(4);
    std::cout << "После удаления: ";
    sll.print();

    sll.push_front(10);
    std::cout << "После добавления 10 в начало: ";
    sll.print();

    sll.insert(4, 20);
    std::cout << "После добавления 20 в середину: ";
    sll.print();

    sll.push_back(30);
    std::cout << "После добавления 30 в конец: ";
    sll.print();
}

int main() {
    DynArray_check();
    DLinList_check();
    SLinList_check();
    return 0;
}