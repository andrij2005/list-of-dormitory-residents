#include "Resident.h"
#include <iostream>
#include <string>

// Допоміжна функція: видаляє пробіли з початку і кінця тексту
static inline std::string trim(const std::string& s) {
    if (s.empty()) return s;
    size_t first = s.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    size_t last = s.find_last_not_of(' ');
    return s.substr(first, (last - first + 1));
}

void Resident::input() {
    std::string tmp;
    
    std::cout << "Введіть ПІБ: ";
    std::getline(std::cin, tmp);
    name = trim(tmp); // name - це змінна з батьківського класу!

    std::cout << "Введіть номер кімнати: ";
    std::getline(std::cin, tmp);
    room = trim(tmp);

    std::cout << "Введіть факультет/групу: ";
    std::getline(std::cin, tmp);
    faculty = trim(tmp);
}

void Resident::print() const {
    std::cout << "ПІБ: " << name << "\n";
    std::cout << "Кімната: " << room << "\n";
    std::cout << "Факультет: " << faculty << "\n";
    std::cout << "-----------------------------\n";
}

// Перетворює дані в рядок "Ім'я;Кімната;Факультет" для файлу
std::string Resident::toLine() const {
    auto safe = [](std::string s) {
        for (char& c : s) if (c == ';') c = ' '; // Заміняємо ; на пробіл, щоб не ламати файл
        return s;
    };
    return safe(name) + ";" + safe(room) + ";" + safe(faculty);
}

// Розбирає рядок з файлу назад у змінні
bool Resident::fromLine(const std::string& line, Resident& out) {
    size_t p1 = line.find(';');
    if (p1 == std::string::npos) return false;
    size_t p2 = line.find(';', p1 + 1);
    if (p2 == std::string::npos) return false;

    std::string n = line.substr(0, p1);
    std::string r = line.substr(p1 + 1, p2 - p1 - 1);
    std::string f = line.substr(p2 + 1);

    out.setName(trim(n));
    out.setRoom(trim(r));
    out.setFaculty(trim(f));
    return true;
}