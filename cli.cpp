#include "cli.h"
#include "file_loader.h"

#include <iostream>

// Функция для получения папки с файлами от пользователя
std::string getPathUser() {
    std::string path;
    bool valid = false;

    // Пока поользователь не введёт коорректный путь к директории программа кажый раз будет выкидывать ошибку
    // и заново просить ввести корркетный путь
    while (!valid) {
        // Если папка прямо в проекте то просто написпать ее название в терминале : test_data
        // Если папка в другом месте то нужно указать полный путь к ней, например: C:/Users/User/Documents/test_data
        std::cout << "Введите путь к папке с .txt файлами: ";
        // Передаём введенный путь в переменную "path"
        if (!std::getline(std::cin, path)) {
            return "/exit";
        }

        // Проверка на существование папки
        if (path == "/exit" || isDirectoryValid(path)) {
            valid = true;
        } else {
            std::cout << "Ошибка: Директория не существует или не может быть открыта." << std::endl;
        }
    }
    return path;
}

// Функция для получения строки от пользлвателя
std::string searchAskUser() {
    std::string ask = "";

    while (ask.empty()) {
        std::cout << "Введите слово(словосочетание) для поиска: ";
        // Если введена пустая строка
        if (!std::getline(std::cin, ask)) {
            return "/exit";
        }

        if (ask.empty()) {
            std::cout << "Ошибка: Строка поиска не может быть пустой." << std::endl;
        }
    }
    return ask;
}

// Функция вывода результата поиска строки по файлам
void printRes(const std::vector<SearchResult>& results, const std::string& ask) {
    std::cout << "Результаты поиска для: \"" << ask << "\"" << std::endl;

    if (results.empty()) {
        std::cout << "Совпадений не найдено." << std::endl;
    } 

    int totalMatches = 0;

    for (int i = 0; i < results.size(); i++) {
        totalMatches += results[i].matches;

        std::cout << "Файл: " << results[i].filename << std::endl;
        std::cout << "Общее количество совпадений: " << results[i].matches << std::endl; 
        std::cout << "Номера строк с совпадениями: ";

        for (int j = 0; j < results[i].lineNumbers.size(); j++) {
            std::cout << results[i].lineNumbers[j];

            if (j+1 < results[i].lineNumbers.size()) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
    }

    std::cout << "Всего совпадений во всех файлах : " << totalMatches << std::endl;
}