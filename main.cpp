#include <iostream>
#include "Hostel.h"
#include "MyException.h" 

int main() {
    // Включаємо українську мову в консолі (для Windows)
    setlocale(LC_ALL, ""); 

    Hostel hostel("hostel.txt");
    hostel.loadFromFile();

    int choice;
    while (true) {
        std::cout << "\n=== СИСТЕМА ОБЛІКУ ГУРТОЖИТКУ ===\n";
        std::cout << "1. Додати мешканця\n";
        std::cout << "2. Переглянути всіх\n";
        std::cout << "3. Пошук\n";
        std::cout << "4. Видалення\n";
        std::cout << "5. Зберегти у файл\n";
        std::cout << "6. Вийти\n";
        std::cout << "8. [ТЕСТ] Додати 1000 записів\n";
        std::cout << "Ваш вибір: ";
        
        // Захист від введення букв замість цифр
        if (!(std::cin >> choice)) {
            std::cin.clear(); 
            while (std::cin.get() != '\n'); 
            std::cout << "Будь ласка, введіть число!\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: hostel.addResident(); break;
                case 2: hostel.showResidents(); break;
                case 3: hostel.searchResident(); break;
                case 4: hostel.deleteResident(); break;
                case 5: 
                    hostel.saveToFile(); 
                    std::cout << "Дані збережено.\n";
                    break;
                case 6:
                    hostel.saveToFile();
                    std::cout << "Збереження та вихід...\n";
                    return 0;
                case 8: hostel.runStressTest(); break;
                default: std::cout << "Невірний пункт меню.\n";
            }
        }
        catch (const FileException& ex) {
            std::cerr << "!!! КРИТИЧНА ПОМИЛКА ФАЙЛУ: " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            std::cerr << "!!! Помилка: " << ex.what() << "\n";
        }
    }
}