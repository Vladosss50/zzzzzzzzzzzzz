#include "CatDog.h"
#include <iostream>

// ==================== КОШКА ====================
// Конструктор вызывает конструктор родительского класса Pet
Cat::Cat(const std::string& name, const std::string& ownerName)
    : Pet(name, ownerName) {
}

Cat::~Cat() {}

// Полиморфизм - одна и та же команда "makeSound" для кошки работает по-своему
void Cat::makeSound() const {
    std::cout << "[Кошка] " << getName() << " говорит: Мяу-мяу!\n";
}

std::string Cat::getType() const {
    return "Кошка";
}

// ==================== СОБАКА ====================
Dog::Dog(const std::string& name, const std::string& ownerName)
    : Pet(name, ownerName) {
}

Dog::~Dog() {}

// А для собаки эта же команда выдаёт "Гав-гав" - это и есть полиморфизм
void Dog::makeSound() const {
    std::cout << "[Собака] " << getName() << " говорит: Гав-гав!\n";
}

std::string Dog::getType() const {
    return "Собака";
}