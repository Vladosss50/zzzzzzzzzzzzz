#ifndef PET_H
#define PET_H

#include <string>

// ==================== ИНТЕРФЕЙС ====================
// Интерфейс - это "контракт", который обязывает классы реализовать определённые методы
// Он не содержит данных и готовой логики, только объявления методов
class IMedicalCare {
public:
    virtual ~IMedicalCare() = default;          // Виртуальный деструктор для правильного удаления
    virtual void treat() const = 0;             // Метод лечения (чисто виртуальный)
    virtual std::string getDiagnosis() const = 0; // Получить диагноз
};

// ==================== АБСТРАКТНЫЙ КЛАСС ====================
// Абстрактный класс - частичная заготовка. Он может содержать и данные, и готовые методы,
// а что-то оставляет пустым для наследников
class Pet : public IMedicalCare {
private:
    // Инкапсуляция: данные спрятаны от прямого доступа
    std::string name;      // Кличка питомца
    std::string ownerName; // Имя хозяина
protected:
    // Protected - доступно наследникам, но скрыто от всех остальных
    std::string diagnosis; // Диагноз питомца

public:
    // Конструктор - вызывается при создании объекта
    Pet(const std::string& name, const std::string& ownerName);
    // Виртуальный деструктор - нужен для правильного удаления через указатель на базовый класс
    virtual ~Pet();

    // Геттеры - методы для получения доступа к скрытым данным (инкапсуляция)
    std::string getName() const;
    std::string getOwnerName() const;
    std::string getDiagnosis() const override;  // override - переопределяем метод из интерфейса

    // Сеттер - метод для изменения данных
    void setDiagnosis(const std::string& diagnosis);

    // Чисто виртуальные методы (абстракция) - наследники обязаны их реализовать
    virtual void makeSound() const = 0;   // Издать звук
    virtual std::string getType() const = 0; // Тип животного

    // Метод лечения - переопределяем из интерфейса
    void treat() const override;
};

#endif