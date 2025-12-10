#include "mapmemoryresource.h"
#include "queue.h"
#include <iostream>
#include <string>

struct person {
    std::string name;
    int age;

    person( std::string n = "", int a = 0) 
        :  name(n), age(a) {}

    friend std::ostream& operator<<(std::ostream& os, const person& p) {
        os << p.name;
        return os;
    }
};

int main() {
    mapmemoryresource resource;

    std::cout << "Тест для int:" << std::endl;
    
    queue<int, std::pmr::polymorphic_allocator<int>> intqueue(
        std::pmr::polymorphic_allocator<int>{&resource});

    intqueue.push(10);
    intqueue.push(20);
    intqueue.push(30);
    
    intqueue.print();
    std::cout << "Размер: " << intqueue.size() << std::endl;
    std::cout << "Первый элемент: " << intqueue.front() << std::endl;

    intqueue.pop();
    std::cout << "После удаления первого элемента:" << std::endl;
    intqueue.print();

    std::cout << "\nИспользование итераторов: ";
    for (const auto& elem : intqueue) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;


    std::cout << "\nТест для struct:" << std::endl;

    queue<person, std::pmr::polymorphic_allocator<person>> personqueue(
        std::pmr::polymorphic_allocator<person>{&resource});

    personqueue.push(person("Леха", 25));
    personqueue.push(person("Жора", 88));
    
    personqueue.print();

    for (const auto& p : personqueue) {
        std::cout << "Имя: " << p.name << ", Возраст: " << p.age << std::endl;
    }

    
    return 0;
}