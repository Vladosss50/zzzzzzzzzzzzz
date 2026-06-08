#define _CRT_SECURE_NO_WARNINGS  // Отключает предупреждения о безопасности в Visual Studio

#include "Pet.h"
#include <iostream>

// Конструктор - инициализирует поля объекта
Pet::Pet(const std::string& name, const std::string& ownerName)
    : name(name), ownerName(ownerName), diagnosis("Не установлен") // Список инициализации
{
}

// Деструктор - вызывается при уничтожении объекта
Pet::~Pet() {}

// Геттеры - возвращают значения приватных полей
std::string Pet::getName() const { return name; }
std::string Pet::getOwnerName() const { return ownerName; }
std::string Pet::getDiagnosis() const { return diagnosis; }

// Сеттер - изменяет значение диагноза
void Pet::setDiagnosis(const std::string& diagnosis) {
    this->diagnosis = diagnosis;  // this -> указатель на текущий объект
}

// Реализация метода лечения
void Pet::treat() const {
    std::cout << "[Лечение] Питомец " << name << " (хозяин: " << ownerName << ")\n";
    std::cout << "[Диагноз] " << diagnosis << "\n";
}