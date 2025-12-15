#pragma once
#include "Person.h" // Підключаємо батька

// Ось тут двокрапка ":" означає, що Resident УСПАДКОВУЄ Person
class Resident : public Person {
private:
    std::string room;
    std::string faculty;

public:
    Resident() = default;
    
    // Конструктор: ми передаємо Ім'я (n) батькові (Person(n)), 
    // а кімнату і факультет записуємо собі.
    Resident(const std::string& n, const std::string& r, const std::string& f)
        : Person(n), room(r), faculty(f) {}

    void setRoom(const std::string& r) { room = r; }
    void setFaculty(const std::string& f) { faculty = f; }

    std::string getRoom() const { return room; }
    std::string getFaculty() const { return faculty; }

    void input(); // Функція для введення з клавіатури

    // Слово "override" означає, що ми переписуємо батьківський метод по-своєму.
    void print() const override;

    // Штуки для запису у файл (щоб перетворити дані в один рядок тексту)
    std::string toLine() const;
    static bool fromLine(const std::string& line, Resident& out);
};