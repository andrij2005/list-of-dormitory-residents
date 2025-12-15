#include "Hostel.h"
#include "MyException.h" // Підключаємо наш клас помилок
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

Hostel::Hostel(const std::string& filename) : dataFile(filename) {}

// Робить текст маленькими літерами (щоб знайти "Petrenko" якщо ввели "petrenko")
std::string Hostel::toLower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return out;
}

void Hostel::loadFromFile() {
    residents.clear();
    std::ifstream fin(dataFile);
    if (!fin.is_open()) return; // Якщо файлу немає - не страшно, просто почнемо з нуля

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        Resident r;
        if (Resident::fromLine(line, r)) {
            residents.push_back(r);
        }
    }
    fin.close();
}

void Hostel::saveToFile() const {
    std::ofstream fout(dataFile);
    if (!fout.is_open()) {
        // Викидаємо нашу "кастомну" помилку
        throw FileException("Помилка: Неможливо відкрити файл для запису!");
    }
    for (const auto &r : residents) {
        fout << r.toLine() << "\n";
    }
    fout.close();
}

void Hostel::addResident() {
    std::cin.sync(); // Чистимо буфер клавіатури
    Resident r;
    r.input();
    residents.push_back(r);
    std::cout << "Мешканця успішно додано.\n";
}

void Hostel::showResidents() const {
    if (residents.empty()) {
        std::cout << "Список порожній.\n";
        return;
    }
    std::cout << "\n--- Список мешканців (" << residents.size() << ") ---\n";
    for (size_t i = 0; i < residents.size(); ++i) {
        std::cout << "[" << i + 1 << "]\n";
        residents[i].print();
    }
}

void Hostel::searchResident() const {
    std::cin.ignore(); 
    std::cout << "Введіть ПІБ або кімнату для пошуку: ";
    std::string key;
    std::getline(std::cin, key);
    
    if (key.empty()) return;
    
    std::string keyLow = toLower(key);
    bool found = false;

    for (const auto& r : residents) {
        if (toLower(r.getName()).find(keyLow) != std::string::npos ||
            toLower(r.getRoom()).find(keyLow) != std::string::npos) {
            r.print();
            found = true;
        }
    }
    if (!found) std::cout << "Нічого не знайдено.\n";
}

void Hostel::deleteResident() {
    std::cin.ignore();
    std::cout << "Введіть ПІБ або кімнату для видалення: ";
    std::string key;
    std::getline(std::cin, key);
    
    std::string keyLow = toLower(key);
    std::vector<int> indices;

    // Шукаємо всіх, хто підходить
    for (size_t i = 0; i < residents.size(); ++i) {
        if (toLower(residents[i].getName()).find(keyLow) != std::string::npos ||
            toLower(residents[i].getRoom()).find(keyLow) != std::string::npos) {
            indices.push_back(i);
        }
    }

    if (indices.empty()) {
        std::cout << "Записів не знайдено.\n";
        return;
    }

    int indexToDelete = -1;
    if (indices.size() == 1) {
        indexToDelete = indices[0];
    } else {
        std::cout << "Знайдено декілька записів:\n";
        for (size_t k = 0; k < indices.size(); ++k) {
            std::cout << k + 1 << ") " << residents[indices[k]].getName() 
                      << " (Кімната: " << residents[indices[k]].getRoom() << ")\n";
        }
        std::cout << "Введіть номер зі списку вище для видалення (0 - скасувати): ";
        int choice;
        std::cin >> choice;
        if (choice > 0 && choice <= (int)indices.size()) {
            indexToDelete = indices[choice - 1];
        }
    }

    if (indexToDelete != -1) {
        residents.erase(residents.begin() + indexToDelete);
        std::cout << "Запис видалено.\n";
    }
}

// Ця функція миттєво створює 1000 записів для перевірки навантаження
void Hostel::runStressTest() {
    std::cout << "Генерація 1000 тестових записів...\n";
    for (int i = 0; i < 1000; ++i) {
        residents.push_back(Resident(
            "Test Student " + std::to_string(i), 
            std::to_string(100 + i % 500), 
            "KI-21"
        ));
    }
    std::cout << "Успішно додано 1000 записів. Поточна кількість: " << residents.size() << "\n";
}