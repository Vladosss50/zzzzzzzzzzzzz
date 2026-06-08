#ifndef CLINIC_H
#define CLINIC_H

#define NOMINMAX  // Отключаем макросы min/max из Windows, чтобы не конфликтовали

#include <vector>
#include <memory>
#include <string>
#include <ctime>
#include "Pet.h"

// ==================== СТРУКТУРА ЗАПИСИ К ВРАЧУ ====================
// Структура - проще чем класс, все поля публичные по умолчанию
struct Appointment {
    // Данные о записи
    std::string petName;     // Кто приходит
    std::string ownerName;   // Хозяин
    std::string doctorName;  // К какому врачу
    std::time_t dateTime;    // Дата и время записи
    std::string reason;      // С чем приходят

    // Конструктор
    Appointment(const std::string& petName, const std::string& ownerName,
        const std::string& doctorName, const std::string& reason);

    void display() const;    // Показать информацию о записи
};

// ==================== СТРУКТУРА ЗАПИСИ В МЕДКАРТУ ====================
struct MedicalRecord {
    std::string date;        // Дата приёма
    std::string diagnosis;   // Диагноз
    std::string treatment;   // Назначенное лечение
    std::string doctorName;  // Кто лечил
};

// ==================== КЛАСС МЕДИЦИНСКОЙ КАРТЫ ====================
class MedicalCard {
private:
    // Инкапсуляция: данные карты спрятаны
    std::shared_ptr<Pet> pet;           // Умный указатель на питомца
    std::vector<MedicalRecord> records; // История болезни (динамический массив)

public:
    MedicalCard(std::shared_ptr<Pet> pet);

    void addRecord(const std::string& diagnosis, const std::string& treatment,
        const std::string& doctorName);
    void display() const;
    std::shared_ptr<Pet> getPet() const;
};

// ==================== ГЛАВНЫЙ КЛАСС КЛИНИКИ ====================
class Clinic {
private:
    // Хранилища данных клиники
    std::string name;                                     // Название клиники
    std::vector<std::shared_ptr<Pet>> pets;               // Список всех питомцев
    std::vector<Appointment> appointments;                // Список записей к врачу
    std::vector<MedicalCard> medicalCards;                // Список медкарт

public:
    Clinic(const std::string& name);
    ~Clinic();

    // === Работа с питомцами ===
    void addPet(std::shared_ptr<Pet> pet);                // Добавить питомца
    std::shared_ptr<Pet> findPet(const std::string& name); // Найти питомца по имени
    void listAllPets() const;                             // Показать всех питомцев

    // === Запись к врачу ===
    void createAppointment(const std::string& petName, const std::string& ownerName,
        const std::string& doctorName, const std::string& reason);
    void listAppointments() const;                         // Показать все записи

    // === Медицинские карты ===
    void createMedicalCard(std::shared_ptr<Pet> pet);     // Создать новую карту
    void addMedicalRecord(const std::string& petName, const std::string& diagnosis,
        const std::string& treatment, const std::string& doctorName);
    void showMedicalCard(const std::string& petName) const; // Показать карту питомца

    // === Дополнительно ===
    void remindOwners() const;                             // Напомнить хозяевам
    bool isPetExists(const std::string& name) const;       // Проверить существование питомца
    std::vector<std::string> getAllPetNames() const;       // Получить список имён
};

#endif