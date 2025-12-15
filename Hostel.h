#pragma once
#include "Resident.h"
#include <vector>
#include <string>

class Hostel {
private:
    // Вектор - це динамічний масив (список, який може розширюватися)
    std::vector<Resident> residents;
    std::string dataFile;

    static std::string toLower(const std::string& s);

public:
    explicit Hostel(const std::string& filename = "hostel.txt");
    
    void loadFromFile();
    void saveToFile() const;
    
    void addResident();
    void showResidents() const;
    void searchResident() const;
    void deleteResident();
    
    // Оця штука для звіту (генерація 1000 записів)
    void runStressTest(); 
};