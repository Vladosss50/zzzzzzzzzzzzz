#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX

#include "Clinic.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

// ==================== APPOINTMENT ====================
// Конструктор записи - запоминает все данные и устанавливает текущее время
Appointment::Appointment(const std::string& petName, const std::string& ownerName,
    const std::string& doctorName, const std::string& reason)
    : petName(petName), ownerName(ownerName), doctorName(doctorName), reason(reason) {
    std::time(&dateTime);  // Получаем текущее системное время
}

// Вывод информации о записи
void Appointment::display() const {
    std::stringstream ss;
    // Форматируем дату и время в читаемый вид
    ss << std::put_time(std::localtime(&dateTime), "%Y-%m-%d %H:%M:%S");

    std::cout << "[Запись к врачу]\n";
    std::cout << "   Питомец: " << petName << "\n";
    std::cout << "   Хозяин: " << ownerName << "\n";
    std::cout << "   Врач: " << doctorName << "\n";
    std::cout << "   Дата/время: " << ss.str() << "\n";
    std::cout << "   Причина: " << reason << "\n";
}

// ==================== MEDICAL CARD ====================
MedicalCard::MedicalCard(std::shared_ptr<Pet> pet) : pet(pet) {}

// Добавление новой записи в медицинскую карту
void MedicalCard::addRecord(const std::string& diagnosis, const std::string& treatment,
    const std::string& doctorName) {
    MedicalRecord record;

    // Получаем текущую дату
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d");
    record.date = ss.str();

    // Заполняем запись
    record.diagnosis = diagnosis;
    record.treatment = treatment;
    record.doctorName = doctorName;

    // Добавляем в историю
    records.push_back(record);

    // Обновляем текущий диагноз питомца
    pet->setDiagnosis(diagnosis);

    std::cout << "[OK] Запись добавлена в медицинскую карту\n";
}

// Показать всю медицинскую карту
void MedicalCard::display() const {
    std::cout << "\n[===== МЕДИЦИНСКАЯ КАРТА =====]\n";
    std::cout << "[Питомец] " << pet->getName() << " (" << pet->getType() << ")\n";
    std::cout << "[Хозяин] " << pet->getOwnerName() << "\n";
    std::cout << "[Текущий диагноз] " << pet->getDiagnosis() << "\n";
    std::cout << "[История болезни]\n";

    if (records.empty()) {
        std::cout << "   (нет записей)\n";
    }
    else {
        for (size_t i = 0; i < records.size(); ++i) {
            std::cout << "   " << (i + 1) << ". " << records[i].date << "\n";
            std::cout << "      Диагноз: " << records[i].diagnosis << "\n";
            std::cout << "      Лечение: " << records[i].treatment << "\n";
            std::cout << "      Врач: " << records[i].doctorName << "\n";
        }
    }
    std::cout << "[===============================]\n";
}

std::shared_ptr<Pet> MedicalCard::getPet() const { return pet; }

// ==================== CLINIC ====================
// Конструктор - сохраняет название клиники (приветствие убрано)
Clinic::Clinic(const std::string& name) : name(name) {}

// Деструктор - прощается с пользователем
Clinic::~Clinic() {
    std::cout << "\n[Клиника] Спасибо, что выбрали нашу клинику! Приходите ещё.\n";
}

// Добавление нового питомца в базу клиники
void Clinic::addPet(std::shared_ptr<Pet> pet) {
    pets.push_back(pet);  // Добавляем в вектор
    std::cout << "[OK] Питомец " << pet->getName() << " (" << pet->getType()
        << ") добавлен в базу клиники\n";
    pet->makeSound();  // Полиморфизм - разный звук для кошки и собаки
}

// Поиск питомца по имени
std::shared_ptr<Pet> Clinic::findPet(const std::string& name) {
    // Алгоритм find_if ищет элемент, удовлетворяющий условию
    auto it = std::find_if(pets.begin(), pets.end(), [&name](const std::shared_ptr<Pet>& p) {
        return p->getName() == name;  // Лямбда-функция для сравнения имён
        });
    return (it != pets.end()) ? *it : nullptr;  // Тернарный оператор: если нашли - вернуть, иначе nullptr
}

// Вывод списка всех питомцев
void Clinic::listAllPets() const {
    std::cout << "\n[Список питомцев]\n";
    if (pets.empty()) {
        std::cout << "   Пока нет питомцев\n";
    }
    else {
        for (const auto& pet : pets) {  // C++11: range-based for loop
            std::cout << "   [Питомец] " << pet->getName() << " (" << pet->getType()
                << ") - хозяин: " << pet->getOwnerName() << "\n";
        }
    }
}

// Создание записи к врачу
void Clinic::createAppointment(const std::string& petName, const std::string& ownerName,
    const std::string& doctorName, const std::string& reason) {
    auto pet = findPet(petName);

    // Проверка: существует ли питомец
    if (!pet) {
        std::cout << "[Ошибка] Питомец с именем " << petName << " не найден\n";
        return;
    }

    // Проверка: совпадает ли хозяин (клиентоориентированность)
    if (pet->getOwnerName() != ownerName) {
        std::cout << "[Ошибка] Хозяин не совпадает! Настоящий: " << pet->getOwnerName()
            << ", вы указали: " << ownerName << "\n";
        return;
    }

    // Создаём запись и добавляем в вектор
    appointments.emplace_back(petName, ownerName, doctorName, reason);
    std::cout << "\n[УСПЕХ] ЗАПИСЬ СОЗДАНА!\n";
    appointments.back().display();  // Показываем только что созданную запись
    std::cout << "[Инфо] Ждём вас с питомцем!\n\n";
}

// Показать все записи
void Clinic::listAppointments() const {
    std::cout << "\n[Текущие записи к врачу]\n";
    if (appointments.empty()) {
        std::cout << "   Нет активных записей\n";
    }
    else {
        for (const auto& app : appointments) {
            app.display();
            std::cout << "   ---\n";
        }
    }
}

// Создание медицинской карты
void Clinic::createMedicalCard(std::shared_ptr<Pet> pet) {
    // Проверяем, нет ли уже карты у этого питомца
    for (const auto& card : medicalCards) {
        if (card.getPet()->getName() == pet->getName()) {
            std::cout << "[Предупреждение] Карта уже существует\n";
            return;
        }
    }

    medicalCards.emplace_back(pet);  // Создаём новую карту
    std::cout << "[OK] Медицинская карта создана\n";
}

// Добавление записи в медкарту
void Clinic::addMedicalRecord(const std::string& petName, const std::string& diagnosis,
    const std::string& treatment, const std::string& doctorName) {
    for (auto& card : medicalCards) {
        if (card.getPet()->getName() == petName) {
            card.addRecord(diagnosis, treatment, doctorName);
            return;
        }
    }
    std::cout << "[Ошибка] Карта не найдена\n";
}

// Показать медкарту
void Clinic::showMedicalCard(const std::string& petName) const {
    for (const auto& card : medicalCards) {
        if (card.getPet()->getName() == petName) {
            card.display();
            return;
        }
    }
    std::cout << "[Ошибка] Карта не найдена\n";
}

// Напоминание хозяевам о записях
void Clinic::remindOwners() const {
    std::cout << "\n[НАПОМИНАНИЕ ДЛЯ ХОЗЯЕВ]\n";
    if (appointments.empty()) {
        std::cout << "   Нет активных записей\n";
    }
    else {
        std::cout << "   Уважаемые хозяева, не забывайте о записях:\n";
        for (const auto& app : appointments) {
            std::cout << "   * " << app.ownerName << ", ждём вас с "
                << app.petName << " у врача " << app.doctorName << "\n";
        }
    }
}

// Проверка существования питомца
bool Clinic::isPetExists(const std::string& name) const {
    for (const auto& pet : pets) {
        if (pet->getName() == name) return true;
    }
    return false;
}

// Получить список всех имён питомцев
std::vector<std::string> Clinic::getAllPetNames() const {
    std::vector<std::string> names;
    for (const auto& pet : pets) {
        names.push_back(pet->getName());
    }
    return names;
}