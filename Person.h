#pragma once
#include <string>
#include <iostream>

// Це наш БАЗОВИЙ КЛАС (Батько)
class Person {
protected:
    // "protected" означає, що цю змінну бачать тільки свої (діти цього класу),
    // а чужі ззовні доступу не мають. Це частина "Інкапсуляції".
    std::string name; 

public:
    Person() {}
    Person(const std::string& n) : name(n) {}
    
    // "virtual" деструктор потрібен, щоб правильно чистити пам'ять, 
    // коли ми видаляємо об'єкт.
    virtual ~Person() {} 

    void setName(const std::string& n) { name = n; }
    std::string getName() const { return name; }

    // Це та сама віртуальна функція. "= 0" означає, що вона порожня тут.
    // Клас, який це має, називається Абстрактним.
    virtual void print() const = 0; 
};