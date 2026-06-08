#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX

#include "Clinic.h"
#include "CatDog.h"
#include <iostream>
#include <memory>
#include <windows.h>
#include <limits>

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

// Очистка экрана консоли
void clearScreen() {
    system("cls");
}

// Вывод главного меню
void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "       ВЕТЕРИНАРНАЯ КЛИНИКА - МЕНЮ      \n";
    std::cout << "========================================\n";
    std::cout << "1. Добавить нового питомца\n";
    std::cout << "2. Посмотреть всех питомцев\n";
    std::cout << "3. Создать медицинскую карту\n";
    std::cout << "4. Добавить запись в медкарту\n";
    std::cout << "5. Просмотреть медицинскую карту\n";
    std::cout << "6. Записаться к врачу\n";
    std::cout << "7. Посмотреть все записи\n";
    std::cout << "8. Отправить напоминание хозяевам\n";
    std::cout << "9. Лечить всех питомцев (демо полиморфизма)\n";
    std::cout << "0. Выход\n";
    std::cout << "========================================\n";
    std::cout << "Выберите пункт: ";
}

// ==================== МЕНЮ ДОБАВЛЕНИЯ ПИТОМЦА ====================
void addPetMenu(Clinic& clinic) {
    clearScreen();
    std::cout << "\n--- ДОБАВЛЕНИЕ ПИТОМЦА ---\n";

    int type = 0;
    std::string name, owner;

    std::cout << "Тип питомца (1 - Кошка, 2 - Собака): ";
    std::cin >> type;
    std::cin.ignore();  // Очищаем буфер после cin

    std::cout << "Кличка питомца: ";
    std::getline(std::cin, name);

    std::cout << "Имя хозяина: ";
    std::getline(std::cin, owner);

    // Полиморфизм - создаём нужный тип животного
    if (type == 1) {
        clinic.addPet(std::make_shared<Cat>(name, owner));
    }
    else if (type == 2) {
        clinic.addPet(std::make_shared<Dog>(name, owner));
    }
    else {
        std::cout << "[Ошибка] Неверный тип питомца!\n";
    }

    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.get();
}

// ==================== МЕНЮ СОЗДАНИЯ МЕДКАРТЫ ====================
void createMedicalCardMenu(Clinic& clinic) {
    clearScreen();
    std::cout << "\n--- СОЗДАНИЕ МЕДИЦИНСКОЙ КАРТЫ ---\n";

    clinic.listAllPets();  // Показываем список питомцев

    if (clinic.getAllPetNames().empty()) {
        std::cout << "Нет питомцев. Сначала добавьте питомца.\n";
        std::cout << "\nНажмите Enter...";
        std::cin.get();
        return;
    }

    std::string petName;
    std::cout << "\nВведите кличку: ";
    std::cin.ignore();
    std::getline(std::cin, petName);

    auto pet = clinic.findPet(petName);
    if (pet) {
        clinic.createMedicalCard(pet);
    }
    else {
        std::cout << "[Ошибка] Питомец не найден!\n";
    }

    std::cout << "\nНажмите Enter...";
    std::cin.get();
}

// ==================== МЕНЮ ДОБАВЛЕНИЯ ЗАПИСИ В МЕДКАРТУ ====================
void addMedicalRecordMenu(Clinic& clinic) {
    clearScreen();
    std::cout << "\n--- ДОБАВЛЕНИЕ ЗАПИСИ В МЕДКАРТУ ---\n";

    std::string petName, diagnosis, treatment, doctor;

    std::cout << "Кличка: ";
    std::cin.ignore();
    std::getline(std::cin, petName);

    std::cout << "Диагноз: ";
    std::getline(std::cin, diagnosis);

    std::cout << "Лечение: ";
    std::getline(std::cin, treatment);

    std::cout << "Врач: ";
    std::getline(std::cin, doctor);

    clinic.addMedicalRecord(petName, diagnosis, treatment, doctor);

    std::cout << "\nНажмите Enter...";
    std::cin.get();
}

// ==================== МЕНЮ ПРОСМОТРА МЕДКАРТЫ ====================
void viewMedicalCardMenu(Clinic& clinic) {
    clearScreen();
    std::cout << "\n--- ПРОСМОТР МЕДИЦИНСКОЙ КАРТЫ ---\n";

    clinic.listAllPets();

    if (clinic.getAllPetNames().empty()) {
        std::cout << "\nНажмите Enter...";
        std::cin.get();
        return;
    }

    std::string petName;
    std::cout << "\nВведите кличку: ";
    std::cin.ignore();
    std::getline(std::cin, petName);

    clinic.showMedicalCard(petName);

    std::cout << "\nНажмите Enter...";
    std::cin.get();
}

// ==================== МЕНЮ ЗАПИСИ К ВРАЧУ ====================
void makeAppointmentMenu(Clinic& clinic) {
    clearScreen();
    std::cout << "\n--- ЗАПИСЬ К ВРАЧУ ---\n";

    clinic.listAllPets();

    if (clinic.getAllPetNames().empty()) {
        std::cout << "\nНажмите Enter...";
        std::cin.get();
        return;
    }

    std::string petName, ownerName, doctorName, reason;

    std::cout << "\nКличка: ";
    std::cin.ignore();
    std::getline(std::cin, petName);

    std::cout << "Хозяин: ";
    std::getline(std::cin, ownerName);

    std::cout << "Врач: ";
    std::getline(std::cin, doctorName);

    std::cout << "Причина: ";
    std::getline(std::cin, reason);

    clinic.createAppointment(petName, ownerName, doctorName, reason);

    std::cout << "\nНажмите Enter...";
    std::cin.get();
}

// ==================== ДЕМОНСТРАЦИЯ ПОЛИМОРФИЗМА ====================
void treatAllPetsDemo(Clinic& clinic) {
    clearScreen();
    std::cout << "\n--- ДЕМОНСТРАЦИЯ ПОЛИМОРФИЗМА ---\n";

    auto petNames = clinic.getAllPetNames();
    if (petNames.empty()) {
        std::cout << "Нет питомцев.\n";
    }
    else {
        for (const auto& name : petNames) {
            auto pet = clinic.findPet(name);
            if (pet) {
                pet->treat();       // Полиморфизм - лечение
                std::cout << "   Результат: ";
                pet->makeSound();   // Полиморфизм - разные звуки
                std::cout << "\n";
            }
        }
    }

    std::cout << "\nНажмите Enter...";
    std::cin.get();
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    // Настройка кодировки для русского языка в консоли Windows
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    system("chcp 1251 > nul");

    // Создаём клинику
    Clinic clinic("ЗООДОКТОР");

    int choice = -1;
    do {
        printMenu();           // Показываем меню
        std::cin >> choice;    // Читаем выбор пользователя

        // Обработка ошибки ввода (если ввели не число)
        if (std::cin.fail()) {
            std::cin.clear();  // Сбрасываем флаг ошибки
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "[Ошибка] Введите число!\n";
            std::cout << "\nНажмите Enter...";
            std::cin.get();
            clearScreen();
            continue;
        }

        // Выполняем выбранное действие
        switch (choice) {
        case 1: addPetMenu(clinic); break;
        case 2:
            clearScreen();
            clinic.listAllPets();
            std::cout << "\nНажмите Enter...";
            std::cin.ignore();
            std::cin.get();
            break;
        case 3: createMedicalCardMenu(clinic); break;
        case 4: addMedicalRecordMenu(clinic); break;
        case 5: viewMedicalCardMenu(clinic); break;
        case 6: makeAppointmentMenu(clinic); break;
        case 7:
            clearScreen();
            clinic.listAppointments();
            std::cout << "\nНажмите Enter...";
            std::cin.ignore();
            std::cin.get();
            break;
        case 8:
            clearScreen();
            clinic.remindOwners();
            std::cout << "\nНажмите Enter...";
            std::cin.ignore();
            std::cin.get();
            break;
        case 9: treatAllPetsDemo(clinic); break;
        case 0:
            clearScreen();
            std::cout << "\nДо свидания!\n";
            break;
        default:
            std::cout << "[Ошибка] Неверный выбор!\n";
            std::cout << "\nНажмите Enter...";
            std::cin.ignore();
            std::cin.get();
            break;
        }

        if (choice != 0) {
            clearScreen();  // Очищаем экран перед следующим действием
        }

    } while (choice != 0);  // Повторяем, пока не выберут 0

    return 0;
}