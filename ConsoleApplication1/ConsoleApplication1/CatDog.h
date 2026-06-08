#ifndef CATDOG_H
#define CATDOG_H

#include "Pet.h"

// ==================== КЛАСС КОШКА ====================
// Наследование - класс Cat получает всё, что есть в Pet
class Cat : public Pet {
public:
    // Конструктор передаёт параметры родительскому классу
    Cat(const std::string& name, const std::string& ownerName);
    ~Cat();

    // Переопределение виртуальных методов (полиморфизм)
    void makeSound() const override;
    std::string getType() const override;
};

// ==================== КЛАСС СОБАКА ====================
class Dog : public Pet {
public:
    Dog(const std::string& name, const std::string& ownerName);
    ~Dog();

    void makeSound() const override;
    std::string getType() const override;
};

#endif