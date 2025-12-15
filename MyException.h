#pragma once
#include <exception>
#include <string>

// Наслідування №2: Свій клас помилки успадковує стандартний exception
class FileException : public std::exception {
private:
    std::string message;
public:
    FileException(const std::string& msg) : message(msg) {}
    
    // Ця функція повертає текст помилки
    const char* what() const noexcept override {
        return message.c_str();
    }
};