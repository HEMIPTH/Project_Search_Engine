#include "file_loader.h"

#include <filesystem> // Работа с папками 
#include <fstream>
#include <iostream>
#include <vector>

// Функция проверки корректно ли введен путь к папке и существует ли сама папка
bool isDirectoryValid(const std::string& dirPath) {
    bool pathExists = std::filesystem::exists(dirPath); // Идёт ли путь к папке, а не к файлу
    bool isFolder = std::filesystem::is_directory(dirPath); // Существует ли сама папка

    if (pathExists && isFolder) {
        return true;
    } else {
        return false;
    }
}

// Функция для извлечения ссылок на файлы из папки
std::vector<std::string> getTextFilePaths(const std::string& dirPath) {
    std::vector<std::string> filePaths;

    // Проверка папки на существование
    if (!isDirectoryValid(dirPath)) {
        return filePaths;
    }

    std::filesystem::directory_iterator it(dirPath); // Итератор, который указывает на первый элемент в папке
    std::filesystem::directory_iterator end; // Итератор для обозначения конца папки

    // Проходимся по всей папке и берем только файлы с ".txt"
    while (it != end) {
        if (it -> is_regular_file()) { // Проверка через указатель что это именно файл, а не папка
            std::string extension = it -> path().extension().string(); // Запись расширения файла в отдельную переменную
            
            if (extension == ".txt") {
                std::string fullPath = it -> path().string(); // Если расширение подходит то берем полный путь к файлу
                filePaths.push_back(fullPath); // Добавляем его в вектор
            }
        }
        it++; // Переходим к следующему файлу
    }

    return filePaths; // Возвращаем вектор с полными путями к текстовым файлам
}

// Функция для чтения содержимого файла 
Document loadSingleDocument(const std::string& filePath) {
    Document doc;
    doc.filepath = filePath;
    doc.filename = std::filesystem::path(filePath).filename().string(); // Записываем имя файла в переменную

    std::ifstream file(filePath); // Открываем файл для чтения
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл: " << filePath << std::endl;
        return doc; // Возвращаем пустой документ, если файл не открылся
    }

    std::string line;
    while (std::getline(file, line)) {
        doc.lines.push_back(line); // Читаем файл построчно и добавляем строки в вектор
    }

    file.close(); // Закрываем файл после чтения
    return doc; // Возвращаем заполненную структуру Document
}

// Функция, которая прогоняет все файлы из папки через getTextFilePaths и загружает их в общий вектор
std::vector<Document> loadAllDocuments(const std::string& dirPath) {
    std::vector<Document> documents;
    std::vector<std::string> paths = getTextFilePaths(dirPath); // Получаем список путей к текстовым файлам в директории

    for (int i = 0; i < paths.size(); i++) {
        Document doc = loadSingleDocument(paths[i]); // Загружаем содержимое каждого файла
        documents.push_back(doc); // Добавляем структуру Document в вектор
    }
    return documents; // Возвращаем вектор структур Document с содержимым всех файлов
}